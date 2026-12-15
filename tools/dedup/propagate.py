#!/usr/bin/env python3
"""Copy matched C onto byte-identical copies of a function in effect overlays.

Once one copy of a function has C, every other copy in an effect overlay can
take the same C, with nothing changed but the symbol names. This tool finds,
from build/dedup/groups.json, each effect function that is still INCLUDE_ASM
while another member of its group has C in an effect overlay's own file or in
the core game, and writes that C in place of the INCLUDE_ASM:

  - the function's text is copied word for word, comments dropped;
  - every symbol whose name differs between the two .s files is renamed to the
    target's own name;
  - #include lines the source file has and the target lacks are added, apart
    from headers that belong to one effect overlay.

A function none of whose copies has C can take the C of a near copy instead:
a matched function in another group whose code differs only in immediate
values. The number literals of that C that stand for those values are
replaced; when one of the values isn't a literal there, the copy isn't tried.

Functions from src/effect/lib are left to tools/dedup/share_lib.py, which
links the library file itself.

A copy that calls a function the target has no prototype for brings one
along. When a header the overlay may include declares the function, that
header is included. When the function is the overlay's own, the prototype the
source file has for its own copy is used, with the symbols renamed: at the top
of the target file when the function lives there, otherwise in the header of
the file it lives in. An empty function takes the target's own prototype, or
`void f(void)` when it has none.

Each overlay is then built with `make verify-effect_NNN`. A copy that doesn't
build, doesn't match or adds a compiler warning is undone, and so are an
overlay's copies when tools/portability/run.py fails with them. An overlay that
gained a copy is added to EFFECTS in the Makefile. Every candidate's result
goes to build/dedup/propagate.json: "matched", "failed", or "not tried" with
the reason; tools/agent/pick.py passes the reason on with the function. A
copy that failed is not built again while its C is the same (--retry builds
it anyway).
--new-since REF limits the run to copies of functions matched since REF, so
a run of the agent loop only tries what it matched itself. --dry-run lists
the copies without writing anything.

Usage:
    python3 tools/dedup/propagate.py [--asm-root DIR] [--new-since REF] [--retry] [--dry-run] [effect_NNN ...]
"""
import argparse
import hashlib
import json
import os
import re
import subprocess
import sys
from collections import defaultdict

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import fingerprint as F  # noqa: E402

GROUPS = os.path.join(ROOT, "build", "dedup", "groups.json")
RESULTS = os.path.join(ROOT, "build", "dedup", "propagate.json")
INS_RE = re.compile(r"^\s*/\*\s*[0-9A-F]+\s+([0-9A-F]{8})\s+[0-9A-F]{8}\s*\*/\s*(.*)$")
SYM_RE = re.compile(r"(?<![\w.$%])([A-Za-z_][A-Za-z0-9_]*)")
INCLUDE_ASM_RE = r'INCLUDE_ASM\("[^"]+",\s*%s\);[^\n]*\n'
EFFECT_HEADER_RE = re.compile(r'#include "effect/effect_\d+')
FAILED_BEFORE = "doesn't build or match as a copy (not tried again: the C hasn't changed)"

ASM_ROOT = ROOT


def asm_names(path):
    out = []
    section = ".text"
    with open(os.path.join(ASM_ROOT, path)) as f:
        for line in f:
            s = line.strip()
            if s.startswith(".section"):
                section = s.split()[1]
                continue
            if not section.startswith(".text"):
                continue
            m = INS_RE.match(line)
            if not m:
                continue
            parts = m.group(2).split("#")[0].split(None, 1)
            if len(parts) < 2:
                continue
            for tok in re.split(r"(\$\w+)", parts[1]):
                if tok.startswith("$"):
                    continue
                out += [n for n in SYM_RE.findall(tok) if n not in ("hi", "lo")]
    return out


def rename_map(src_asm, dst_asm):
    a = asm_names(src_asm)
    b = asm_names(dst_asm)
    if len(a) != len(b):
        return None
    out = {}
    for x, y in zip(a, b):
        if x == y:
            continue
        if out.get(x, y) != y:
            return None
        out[x] = y
    return out


def find_definition(member):
    """(path, text, includes) of a member's C definition.

    The same placeholder name can exist in several binaries, so only the source
    file of the member's own unit (the folder under matchings/, or under
    nonmatchings/ when the C was written after the last split) is searched.
    """
    name = member["name"]
    unit = re.split(r"/(?:non)?matchings/", member["asm"], maxsplit=1)[1].rsplit("/", 1)[0]
    pat = re.compile(r"^(static\s+)?[A-Za-z_][\w\s\*]*\b%s\s*\([^;]*\)\s*\{\s*$" % re.escape(name), re.M)
    for dirpath, _, files in os.walk(os.path.join(ROOT, "src")):
        if "psxsdk" in dirpath:
            continue
        for fn in files:
            path = os.path.join(dirpath, fn)
            if not path.endswith("/" + unit + ".c"):
                continue
            with open(path, errors="replace") as f:
                text = f.read()
            m = pat.search(text)
            if not m:
                continue
            lines = text[m.start():].split("\n")
            body = []
            depth = 0
            for line in lines:
                body.append(line)
                depth += line.count("{") - line.count("}")
                if depth == 0 and "{" in "".join(body):
                    break
            includes = re.findall(r"^#include [<\"][^>\"]+[>\"][ \t]*$", text, re.M)
            return path, "\n".join(body), includes
    return None


def strip_comments(text):
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    text = re.sub(r"[ \t]*//[^\n]*", "", text)
    return re.sub(r"[ \t]+\n", "\n", text)

KEYWORDS = set("""auto break case char const continue default do double else enum extern
float for goto if int long register return short signed sizeof static struct switch
typedef union unsigned void volatile while NULL""".split())
DECL_RES = [
    re.compile(r"#\s*define\s+(\w+)"),
    re.compile(r"\}\s*(\w+)\s*;"),
    re.compile(r"typedef\s+[^;{]*?\b(\w+)\s*;"),
    re.compile(r"typedef\s+[^;]*\(\s*\*\s*(\w+)\s*\)"),
    re.compile(r"\b(\w+)\s*\([^;{]*\)\s*;"),
    re.compile(r"extern\s+[^;(]*?\b(\w+)\s*(?:\[[^\]]*\])?\s*;"),
    re.compile(r"\b(\w+)\s*(?:=[^,}]*)?[,}]"),
]


def header_path(include):
    name = re.match(r'#include [<"]([^>"]+)[>"]', include).group(1)
    return os.path.join(ROOT, "include", name)


def provides(include, cache={}):
    """Identifiers a header declares, counting the headers it includes."""
    if include in cache:
        return cache[include]
    cache[include] = set()
    path = header_path(include)
    if not os.path.exists(path):
        return cache[include]
    with open(path, errors="replace") as f:
        text = strip_comments(f.read())
    out = set()
    for r in DECL_RES:
        out |= set(r.findall(text))
    for inc in re.findall(r"^#include [<\"][^>\"]+[>\"]", text, re.M):
        out |= provides(inc)
    cache[include] = out
    return out


def needed_includes(body, candidates, existing):
    """The fewest of candidates, in order, that declare what body uses."""
    words = set(re.findall(r"(?<!->)(?<!\.)\b([A-Za-z_]\w*)", body)) - KEYWORDS
    have = set()
    for inc in existing:
        have |= provides(inc)
    want = words - have
    chosen = []
    for inc in candidates:
        got = provides(inc) & want
        if got:
            chosen.append(inc)
            want -= got
    return chosen


def target_file(effect, name):
    pat = re.compile(r'INCLUDE_ASM\("asm/ovl/%s/[^"]+",\s*%s\);' % (effect, re.escape(name)))
    for dirpath, _, files in os.walk(os.path.join(ROOT, "src", "effect")):
        for fn in files:
            if fn.endswith(".c"):
                path = os.path.join(dirpath, fn)
                with open(path) as f:
                    if pat.search(f.read()):
                        return path
    return None


def current_name(effect, addr, asm_name):
    """The name the overlay uses now: share_lib.py may have given it one."""
    path = os.path.join(ROOT, "config", "symbols.%s.txt" % effect)
    if os.path.exists(path):
        with open(path) as f:
            for line in f:
                m = re.match(r"\s*(\w+)\s*=\s*(0x[0-9A-Fa-f]+)", line)
                if m and int(m.group(2), 16) == addr:
                    return m.group(1)
    return asm_name


def asm_at(ref):
    """Keys ("<asm folder>/<function>") that were INCLUDE_ASM at a git ref."""
    r = subprocess.run(["git", "grep", "-h", "INCLUDE_ASM", ref, "--", "src"],
                       cwd=ROOT, capture_output=True, text=True, check=True)
    return {"%s/%s" % m for m in re.findall(r'INCLUDE_ASM\("([^"]+)",\s*(\w+)\)', r.stdout)}


def candidates(groups, only, new_since=None):
    """Copies to try per effect. With new_since (a set of keys that were asm
    then), only groups whose C was written since are tried."""
    out = defaultdict(list)
    near = {}
    for grp in groups:
        done = [m for m in grp["members"] if m["state"] == "c"]
        if done and grp.get("near") is not None:
            near.setdefault(grp["near"], done)
    for grp in groups:
        srcs = [m for m in grp["members"] if m["state"] == "c"]
        if not srcs and grp["size"] > 8:
            # No copy has C: one that differs only in immediate values may.
            srcs = near.get(grp.get("near"), [])
        if not srcs or any(re.search(r"/(?:non)?matchings/lib/", m["asm"]) for m in srcs):
            continue
        # A function matched since may already have been split again, which
        # moves its asm from nonmatchings/ to matchings/.
        if new_since is not None and not any(
                os.path.splitext(m["asm"])[0].replace("/matchings/", "/nonmatchings/") in new_since
                for m in srcs):
            continue
        src = srcs[0]
        for m in grp["members"]:
            if m["tier"] != "effects" or m["state"] != "asm":
                continue
            if only and m["binary"] not in only:
                continue
            out[m["binary"]].append((src, m, grp["size"] <= 8 and grp["instructions"] == 2))
    return out


def immediates(src_asm, dst_asm):
    """The immediate values that differ between two functions with the same
    code otherwise: {value in src: value in dst}, or None when one value would
    have to become two."""
    a = F.parse_function(os.path.join(ASM_ROOT, src_asm))[2]
    b = F.parse_function(os.path.join(ASM_ROOT, dst_asm))[2]
    out = {}
    for x, y in zip(a, b):
        if x == y or x.startswith("JTBL[") or y.startswith("JTBL["):
            continue
        for p, q in zip(F.IMM_RE.findall(x), F.IMM_RE.findall(y)):
            p, q = int(p, 0), int(q, 0)
            if p != q and out.setdefault(p, q) != q:
                return None
    return out


def substitute(body, values):
    """Replace the number literals of a function's C that stand for values.
    None when a value isn't written as a literal, so the C gets it from
    somewhere this tool can't follow (a sizeof, a field offset, a macro)."""
    head, rest = body.split("{", 1)
    for old, new in values.items():
        hit = [0]

        def repl(m):
            if int(m.group(0), 0) != abs(old) or (old < 0) != (new < 0):
                return m.group(0)
            hit[0] += 1
            return ("0x%X" if m.group(0).lower().startswith("0x") else "%d") % abs(new)
        rest = re.sub(r"(?<![\w.])(0x[0-9A-Fa-f]+|\d+)\b", repl, rest)
        if not hit[0]:
            return None
    return head + "{" + rest


def plan_copy(src, dst, empty=False):
    found = find_definition(src)
    if found is None and empty:
        # However its source writes it, the empty function is this.
        found = None, "void %s(void) {\n}" % src["name"], []
    if found is None:
        return None, "no C definition of %s" % src["name"]
    src_path, body, includes = found
    names = rename_map(src["asm"], dst["asm"])
    if names is None:
        return None, "symbols don't line up"
    dst_name = current_name(dst["binary"], int(dst["addr"], 16), dst["name"])
    names[src["name"]] = dst_name
    body = strip_comments(body)
    values = immediates(src["asm"], dst["asm"])
    if values is None:
        return None, "an immediate of the near copy maps to two values"
    if values:
        body = substitute(body, values)
        if body is None:
            return None, "the values that differ from the near copy aren't literals in its C"
    for old, new in sorted(names.items(), key=lambda kv: -len(kv[0])):
        body = re.sub(r"\b%s\b" % re.escape(old), new, body)
    path = target_file(dst["binary"], dst_name)
    if path is None:
        return None, "no INCLUDE_ASM for %s" % dst_name
    includes = [i for i in includes if not EFFECT_HEADER_RE.match(i)]
    with open(path) as f:
        target_text = f.read()
    existing = re.findall(r"^#include [<\"][^>\"]+[>\"]", target_text, re.M)
    if re.match(r"[^{]*\{\s*\}\s*$", body):
        # An empty function compiles the same whatever its parameters are, so
        # it takes the target's own prototype when there is one, not the
        # source's.
        decl = re.compile(r"^((?:static\s+)?[A-Za-z_][^\n;{(]*\b%s\s*\([^;{]*\))\s*;" % re.escape(dst_name), re.M)
        texts = [target_text] + [open(header_path(i), errors="replace").read()
                                 for i in existing if os.path.exists(header_path(i))]
        found = [m.group(1) for m in map(decl.search, map(strip_comments, texts)) if m]
        body = (found[0] if found else "void %s(void)" % dst_name) + " {\n}"
        includes = []
    chosen = needed_includes(body, includes, existing)
    # A target that already declares the function without static keeps it public.
    if body.startswith("static "):
        public = re.compile(r"^(?!static\b)[A-Za-z_][^\n;{]*\b%s\s*\([^;{]*\)\s*;" % re.escape(dst_name), re.M)
        headers = [header_path(i) for i in existing]
        texts = [target_text] + [open(h, errors="replace").read() for h in headers if os.path.exists(h)]
        if any(public.search(t) for t in texts):
            body = body[len("static "):]
    # Every function the copy calls needs a prototype in scope.
    protos = []
    declared = set()
    for inc in existing + chosen:
        declared |= provides(inc)
    calls = set(re.findall(r"\b([A-Za-z_]\w*)\s*\(", body.split("{", 1)[1])) - KEYWORDS
    for callee in sorted(calls):
        if callee in declared:
            continue
        if re.search(r"^[^\n]*\b%s\s*\([^;{]*\)\s*;" % re.escape(callee), target_text, re.M):
            continue
        if re.search(r"#\s*define\s+%s\b" % re.escape(callee), target_text):
            continue
        found = bring_prototype(callee, names, src_path, path, dst["binary"])
        if found is None:
            return None, "no prototype for %s in the target" % callee
        if found[0] == "include":
            chosen.append(found[1])
            declared |= provides(found[1])
        else:
            protos.append(found)
    return {"path": path, "name": dst_name, "body": body, "protos": protos,
            "includes": chosen, "all_includes": includes}, None


def shared_headers(cache=[]):
    """Headers any effect overlay may include: everything but the SDK's and
    the ones that belong to one overlay."""
    if not cache:
        base = os.path.join(ROOT, "include")
        for dirpath, _, files in os.walk(base):
            rel = os.path.relpath(dirpath, base)
            if rel.split(os.sep)[0] in ("psxsdk", "menu", "field", "world", "tripletriad", "movie", "debug", "intro"):
                continue
            for fn in sorted(files):
                name = fn if rel == "." else rel.replace(os.sep, "/") + "/" + fn
                if fn.endswith(".h") and not EFFECT_HEADER_RE.match('#include "%s' % name) \
                        and "/params/" not in name:
                    cache.append('#include "%s"' % name)
    return cache


def own_definition(effect, name):
    """The overlay's source file that holds a function, as C or INCLUDE_ASM."""
    path = target_file(effect, name)
    if path:
        return path
    pat = re.compile(r"^[A-Za-z_][\w\s\*]*\b%s\s*\([^;]*\)\s*\{" % re.escape(name), re.M)
    d = os.path.join(ROOT, "src", "effect")
    for fn in sorted(os.listdir(d)):
        if re.match(r"%s(_\w+)?\.c$" % effect, fn):
            with open(os.path.join(d, fn)) as f:
                if pat.search(f.read()):
                    return os.path.join(d, fn)
    return None


def bring_prototype(callee, names, src_path, dst_path, effect):
    """How the target gets a prototype for a function the copy calls.

    ("include", line) when a header the overlay may include declares it.
    ("proto", path, line) when the function is the overlay's own: the
    prototype the source file uses for its own copy, renamed, to go at the top
    of the target file when the function lives there, and in its file's header
    otherwise. None when neither works.
    """
    decl = re.compile(r"^[A-Za-z_][^\n;{(]*\b%s\s*\([^;{]*\)\s*;" % re.escape(callee), re.M)
    for inc in shared_headers():
        with open(header_path(inc), errors="replace") as f:
            if decl.search(strip_comments(f.read())):
                return "include", inc
    home = own_definition(effect, callee)
    if home is None:
        return None
    old = [k for k, v in names.items() if v == callee] or [callee]
    with open(src_path, errors="replace") as f:
        texts = [f.read()]
    for inc in re.findall(r"^#include [<\"][^>\"]+[>\"]", texts[0], re.M):
        if os.path.exists(header_path(inc)):
            with open(header_path(inc), errors="replace") as f:
                texts.append(f.read())
    for text in texts:
        m = re.search(r"^((?:static\s+)?[A-Za-z_][^\n;{(]*\b%s\s*\([^;{]*\))\s*[;{]" % re.escape(old[0]),
                      strip_comments(text), re.M)
        if m:
            line = re.sub(r"\s+", " ", m.group(1))
            line = re.sub(r"^static ", "", line)
            for a, b in sorted(names.items(), key=lambda kv: -len(kv[0])):
                line = re.sub(r"\b%s\b" % re.escape(a), b, line)
            if home == dst_path:
                return "proto", dst_path, line + ";"
            unit = os.path.basename(home)[:-2]
            return "proto", os.path.join(ROOT, "include", "effect", unit + ".h"), line + ";"
    return None


def add_prototype(path, line, user):
    """Write a brought-along prototype: after the includes of the .c file that
    holds the function, or in that file's header, which user then includes."""
    if path.endswith(".c"):
        with open(path) as f:
            lines = f.read().split("\n")
        last = max(i for i, l in enumerate(lines) if l.startswith("#include"))
        lines[last + 1:last + 1] = ["", line]
        with open(path, "w") as f:
            f.write("\n".join(lines))
        return
    unit = os.path.basename(path)[:-2]
    include = '#include "effect/%s.h"' % unit
    if os.path.exists(path):
        with open(path) as f:
            lines = f.read().rstrip("\n").split("\n")
        at = max(i for i, l in enumerate(lines) if l.startswith("#endif"))
        lines[at:at] = [line, ""]
        text = "\n".join(lines) + "\n"
    else:
        guard = "EFFECT_%s_H" % unit.upper()
        text = ("#ifndef %s\n#define %s\n\n#include \"common.h\"\n#include \"effect.h\"\n\n%s\n\n#endif /* %s */\n"
                % (guard, guard, line, guard))
    with open(path, "w") as f:
        f.write(text)
    for c in (os.path.join(ROOT, "src", "effect", unit + ".c"), user):
        with open(c) as f:
            text = f.read()
        if include not in text:
            lines = text.split("\n")
            last = max(i for i, l in enumerate(lines) if l.startswith("#include"))
            lines.insert(last + 1, include)
            with open(c, "w") as f:
                f.write("\n".join(lines))


def copy_paths(c):
    """Every file applying a copy may write."""
    out = {c["path"]}
    for _, path, _ in c.get("protos", []):
        out.add(path)
        if path.endswith(".h"):
            out.add(os.path.join(ROOT, "src", "effect", os.path.basename(path)[:-2] + ".c"))
    return out


def apply_copy(c, all_includes=False):
    with open(c["path"]) as f:
        text = f.read()
    text, n = re.subn(INCLUDE_ASM_RE % re.escape(c["name"]), lambda m: c["body"] + "\n", text, count=1)
    if n != 1:
        return False
    wanted = c["all_includes"] if all_includes else c["includes"]
    missing = [i for i in wanted if i not in text]
    if missing:
        lines = text.split("\n")
        last = max(i for i, l in enumerate(lines) if l.startswith("#include"))
        lines[last + 1:last + 1] = missing
        text = "\n".join(lines)
    with open(c["path"], "w") as f:
        f.write(text)
    for _, path, line in c.get("protos", []):
        with open(path if os.path.exists(path) else c["path"]) as f:
            if line not in f.read():
                add_prototype(path, line, c["path"])
    return True


def build(effect, paths):
    """Rebuild the overlay: (matches, warning count per source file)."""
    for p in paths:
        os.utime(p)
    r = subprocess.run(["make", "verify-" + effect], cwd=ROOT, capture_output=True, text=True)
    out = r.stdout + r.stderr
    warnings = {}
    for p in paths:
        rel = os.path.relpath(p, ROOT)
        warnings[p] = len(re.findall(r"^%s:\d+: warning" % re.escape(rel), out, re.M))
    return r.returncode == 0 and "MATCH!" in r.stdout, warnings


def verify(effect, paths, baseline):
    """The overlay matches and no source file has more warnings than before."""
    ok, warnings = build(effect, paths)
    return ok and all(warnings[p] <= baseline.get(p, 0) for p in paths)


def portable(effect):
    """The portability checks pass for the overlay as it is now built."""
    r = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "portability", "run.py"), "--bin", effect],
                       cwd=ROOT, capture_output=True, text=True)
    return r.returncode == 0


def snapshot(paths):
    out = {}
    for p in paths:
        out[p] = None
        if os.path.exists(p):
            with open(p) as f:
                out[p] = f.read()
    return out


def restore(snap):
    for p, text in snap.items():
        if text is None:
            if os.path.exists(p):
                os.remove(p)
            continue
        with open(p, "w") as f:
            f.write(text)


def key_of(member):
    """The key tools/agent/pick.py and agent/state.json use for a function."""
    return os.path.splitext(member["asm"])[0]


def add_to_effects(effects):
    """List effect overlays in the Makefile's EFFECTS, so make verify builds them."""
    path = os.path.join(ROOT, "Makefile")
    with open(path) as f:
        text = f.read()
    m = re.search(r"^EFFECTS \?= (.*)$", text, re.M)
    listed = m.group(1).split()
    extra = [e for e in sorted(effects) if e not in listed]
    if extra:
        text = text[:m.start(1)] + " ".join(listed + extra) + text[m.end(1):]
        with open(path, "w") as f:
            f.write(text)
    return extra


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("effects", nargs="*")
    ap.add_argument("--asm-root", default=ROOT,
                    help="directory holding the asm/ tree groups.json was made from")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--new-since", metavar="REF",
                    help="only copy C written since this git ref (functions matched since)")
    ap.add_argument("--retry", action="store_true",
                    help="also try the copies that failed before with the same C")
    args = ap.parse_args()
    global ASM_ROOT
    ASM_ROOT = os.path.abspath(args.asm_root)
    with open(GROUPS) as f:
        groups = json.load(f)
    work = candidates(groups, set(args.effects),
                      asm_at(args.new_since) if args.new_since else None)
    results = []
    touched = set()
    before = {}
    if os.path.exists(RESULTS):
        with open(RESULTS) as f:
            before = {r["key"]: r for r in json.load(f)}

    def report(effect, dst, src, status, reason=None, text=None):
        row = {"effect": effect, "addr": dst["addr"], "key": key_of(dst),
               "from": "%s:%s" % (src["binary"], src["addr"]), "from_name": src["name"],
               "status": status}
        if reason:
            row["reason"] = reason
        if text:
            row["hash"] = text
        results.append(row)
        print(json.dumps(row))
        sys.stdout.flush()

    for effect in sorted(work):
        copies = []
        for src, dst, empty in work[effect]:
            c, err = plan_copy(src, dst, empty)
            if err:
                report(effect, dst, src, "not tried", err)
                continue
            c["src"] = src
            c["dst"] = dst
            c["hash"] = hashlib.sha1("\n".join(
                [c["body"]] + c["all_includes"] + [p[2] for p in c["protos"]]).encode()).hexdigest()
            old = before.get(key_of(dst), {})
            if old.get("status") == "failed" and old.get("hash") == c["hash"] and not args.retry:
                report(effect, dst, src, "failed", FAILED_BEFORE, c["hash"])
            else:
                copies.append(c)
        if args.dry_run or not copies:
            for c in copies:
                report(effect, c["dst"], c["src"], "planned")
            continue
        paths = sorted(set().union(*[copy_paths(c) for c in copies]))
        snap = snapshot(paths)
        paths = [p for p in paths if p.endswith(".c")]
        _, baseline = build(effect, paths)
        for c in copies:
            apply_copy(c)
        if verify(effect, paths, baseline):
            kept = copies
        else:
            # Try them one at a time and keep the ones that match.
            restore(snap)
            kept = []
            for c in copies:
                one = snapshot(copy_paths(c))
                apply_copy(c)
                if verify(effect, paths, baseline):
                    kept.append(c)
                    continue
                restore(one)
                if c["all_includes"] != c["includes"]:
                    apply_copy(c, all_includes=True)
                    if verify(effect, paths, baseline):
                        kept.append(c)
                        continue
                    restore(one)
        why = "doesn't build or match as a copy"
        if kept and not portable(effect):
            # A copy can match and still repeat a declaration the checks reject.
            restore(snap)
            build(effect, paths)
            kept = []
            why = "the overlay fails tools/portability/run.py with its copies"
        for c in copies:
            if c in kept:
                touched.add(effect)
                report(effect, c["dst"], c["src"], "matched")
            else:
                report(effect, c["dst"], c["src"], "failed", why, c["hash"])
    if not args.dry_run:
        extra = add_to_effects(touched)
        if extra:
            print(json.dumps({"added_to_EFFECTS": extra}))
        # A run over some overlays or some groups keeps the other rows.
        seen = {r["key"] for r in results}
        partial = bool(args.effects or args.new_since)
        kept = [r for k, r in before.items() if partial and k not in seen]
        with open(RESULTS, "w") as f:
            json.dump(kept + results, f, indent=1)


if __name__ == "__main__":
    main()
