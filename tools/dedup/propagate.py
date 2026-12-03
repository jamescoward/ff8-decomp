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

Functions from src/effect/lib are left to tools/dedup/share_lib.py, which
links the library file itself.

Each overlay is then built with `make verify-effect_NNN`. A copy that doesn't
build, doesn't match or adds a compiler warning is undone. An overlay that
gained a copy is added to EFFECTS in the Makefile. Every candidate's result
goes to build/dedup/propagate.json: "matched", "failed", or "not tried" with
the reason; tools/agent/pick.py passes the reason on with the function.
--new-since REF limits the run to copies of functions matched since REF, so
a run of the agent loop only tries what it matched itself. --dry-run lists
the copies without writing anything.

Usage:
    python3 tools/dedup/propagate.py [--asm-root DIR] [--new-since REF] [--dry-run] [effect_NNN ...]
"""
import argparse
import json
import os
import re
import subprocess
import sys
from collections import defaultdict

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
GROUPS = os.path.join(ROOT, "build", "dedup", "groups.json")
RESULTS = os.path.join(ROOT, "build", "dedup", "propagate.json")
INS_RE = re.compile(r"^\s*/\*\s*[0-9A-F]+\s+([0-9A-F]{8})\s+[0-9A-F]{8}\s*\*/\s*(.*)$")
SYM_RE = re.compile(r"(?<![\w.$%])([A-Za-z_][A-Za-z0-9_]*)")
INCLUDE_ASM_RE = r'INCLUDE_ASM\("[^"]+",\s*%s\);[^\n]*\n'
EFFECT_HEADER_RE = re.compile(r'#include "effect/effect_\d+')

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
    for grp in groups:
        # A function matched since may already have been split again, which
        # moves its asm from nonmatchings/ to matchings/.
        if new_since is not None and not any(
                m["state"] == "c"
                and os.path.splitext(m["asm"])[0].replace("/matchings/", "/nonmatchings/") in new_since
                for m in grp["members"]):
            continue
        if grp["size"] <= 8:
            continue
        srcs = [m for m in grp["members"] if m["state"] == "c"]
        if not srcs or any(re.search(r"/(?:non)?matchings/lib/", m["asm"]) for m in srcs):
            continue
        src = srcs[0]
        for m in grp["members"]:
            if m["tier"] != "effects" or m["state"] != "asm":
                continue
            if only and m["binary"] not in only:
                continue
            out[m["binary"]].append((src, m))
    return out


def plan_copy(src, dst):
    found = find_definition(src)
    if found is None:
        return None, "no C definition of %s" % src["name"]
    src_path, body, includes = found
    names = rename_map(src["asm"], dst["asm"])
    if names is None:
        return None, "symbols don't line up"
    dst_name = current_name(dst["binary"], int(dst["addr"], 16), dst["name"])
    names[src["name"]] = dst_name
    body = strip_comments(body)
    for old, new in sorted(names.items(), key=lambda kv: -len(kv[0])):
        body = re.sub(r"\b%s\b" % re.escape(old), new, body)
    path = target_file(dst["binary"], dst_name)
    if path is None:
        return None, "no INCLUDE_ASM for %s" % dst_name
    includes = [i for i in includes if not EFFECT_HEADER_RE.match(i)]
    with open(path) as f:
        target_text = f.read()
    existing = re.findall(r"^#include [<\"][^>\"]+[>\"]", target_text, re.M)
    chosen = needed_includes(body, includes, existing)
    # A target that already declares the function without static keeps it public.
    if body.startswith("static "):
        public = re.compile(r"^(?!static\b)[A-Za-z_][^\n;{]*\b%s\s*\([^;{]*\)\s*;" % re.escape(dst_name), re.M)
        headers = [header_path(i) for i in existing]
        texts = [target_text] + [open(h, errors="replace").read() for h in headers if os.path.exists(h)]
        if any(public.search(t) for t in texts):
            body = body[len("static "):]
    # Every function the copy calls needs a prototype in scope.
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
        return None, "no prototype for %s in the target" % callee
    return {"path": path, "name": dst_name, "body": body,
            "includes": chosen, "all_includes": includes}, None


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


def snapshot(paths):
    out = {}
    for p in paths:
        with open(p) as f:
            out[p] = f.read()
    return out


def restore(snap):
    for p, text in snap.items():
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
    args = ap.parse_args()
    global ASM_ROOT
    ASM_ROOT = os.path.abspath(args.asm_root)
    with open(GROUPS) as f:
        groups = json.load(f)
    work = candidates(groups, set(args.effects),
                      asm_at(args.new_since) if args.new_since else None)
    results = []
    touched = set()

    def report(effect, dst, src, status, reason=None):
        row = {"effect": effect, "addr": dst["addr"], "key": key_of(dst),
               "from": "%s:%s" % (src["binary"], src["addr"]), "from_name": src["name"],
               "status": status}
        if reason:
            row["reason"] = reason
        results.append(row)
        print(json.dumps(row))
        sys.stdout.flush()

    for effect in sorted(work):
        copies = []
        for src, dst in work[effect]:
            c, err = plan_copy(src, dst)
            if err:
                report(effect, dst, src, "not tried", err)
            else:
                c["src"] = src
                c["dst"] = dst
                copies.append(c)
        if args.dry_run or not copies:
            for c in copies:
                report(effect, c["dst"], c["src"], "planned")
            continue
        paths = sorted({c["path"] for c in copies})
        snap = snapshot(paths)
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
                one = snapshot([c["path"]])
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
        for c in copies:
            if c in kept:
                touched.add(effect)
                report(effect, c["dst"], c["src"], "matched")
            else:
                report(effect, c["dst"], c["src"], "failed", "doesn't build or match as a copy")
    if not args.dry_run:
        extra = add_to_effects(touched)
        if extra:
            print(json.dumps({"added_to_EFFECTS": extra}))
        with open(RESULTS, "w") as f:
            json.dump(results, f, indent=1)


if __name__ == "__main__":
    main()
