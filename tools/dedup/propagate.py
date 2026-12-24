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

A copy that reads a global the target overlay has under its own address
brings the declaration along: the extern the source has for its own global,
renamed, and the struct type it needs, renamed after the target's global (a
type named D_801CCF78_Struct becomes D_801A75A0_Struct), so each global keeps
its own type. When a header of the target overlay already declares the global,
the target file includes that header, and the types an earlier copy brought
for it are brought up to date: each takes the source's current form, renamed,
when the source has all the fields it names. Otherwise the declaration goes where
the source has it: in the header of the target file, or at the top of the
target file when the source declares it in its .c. A header the tool writes
includes what its declarations need (common.h, the SDK's or the effect
library's headers), preferring the headers the source's own header includes.
An overlay at the source's own addresses keeps the source's names, and its
globals are declared the same way. A view type named after a symbol
(func_801A2EC4_scratch) and flags named after one (FUNC_801A5100_ARG0_FLAG_10)
come along renamed after the target's symbol, and so do the defines that a
brought declaration uses (an array's D_801AE294_COUNT), each ahead of the line
that uses it. A function that copies a table
of handlers from its own .rodata (a script dispatcher) has the handlers'
names paired from the two tables too; a copy that points at the source's own
functions through data the asm doesn't name isn't tried. A handler the target
overlay defines as an empty function with another signature (void f(void)
where the table wants f(EffectEntity *)) takes the source's: an empty function
compiles the same whatever its parameters are, and its prototypes in its file
and header change with it. A prototype the target already has for the copied
function itself takes the types of the copied definition. A prototype brought for a
function the target already has C for is that definition's, static included.

A copy that another file of the overlay calls or takes the address of (its
asm or C, the effect library's C included) is public even when the source's
is static, and gets its prototype in the target file's own header, as the
source has it, with the symbols renamed.

Each overlay is then built with `make verify-effect_NNN`, --jobs of them at
once. A copy that doesn't build, doesn't match or adds a compiler warning is
undone. Then tools/portability/run.py runs once over the whole tree; an
overlay whose copies a new finding names is checked again by itself, and its
copies the finding names are undone, in halves (every overlay's, when a
finding names no copy). Some checks read every source file, so an overlay's
check counts only the findings that name its own copies. An overlay that
gained a copy is added to EFFECTS in the Makefile. Every candidate's result
goes to build/dedup/propagate.json: "matched", "failed", or "not tried" with
the reason; tools/agent/pick.py passes the reason on with the function. A
copy that failed is not built again while its C is the same (--retry builds
it anyway).
--new-since REF limits the run to copies of functions matched since REF, so
a run of the agent loop only tries what it matched itself. --dry-run lists
the copies without writing anything. --only effect_006,effect_228-250 copies
only into those overlays, whatever overlay the C comes from.

Usage:
    python3 tools/dedup/propagate.py [--asm-root DIR] [--new-since REF] [--retry] [--dry-run] [-j N] [--only SET] [effect_NNN ...]
"""
import argparse
import concurrent.futures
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
sys.path.insert(0, os.path.join(ROOT, "tools", "agent"))
import pick  # noqa: E402

GROUPS = os.path.join(ROOT, "build", "dedup", "groups.json")
RESULTS = os.path.join(ROOT, "build", "dedup", "propagate.json")
INS_RE = re.compile(r"^\s*/\*\s*[0-9A-F]+\s+([0-9A-F]{8})\s+[0-9A-F]{8}\s*\*/\s*(.*)$")
SYM_RE = re.compile(r"(?<![\w.$%])([A-Za-z_][A-Za-z0-9_]*)")
INCLUDE_ASM_RE = r'INCLUDE_ASM\("[^"]+",\s*%s\);[^\n]*\n'
EFFECT_HEADER_RE = re.compile(r'#include "effect/effect_\d+')
PLACEHOLDER_NAME_RE = re.compile(r"(?:func|D|jtbl)_[0-9A-F]{8}$")
# How many matched copies of one function to choose the C from.
SOURCES_TRIED = 200
FAILED_BEFORE = "doesn't build or match as a copy (not tried again: the C hasn't changed)"

# The two globals that hold the next free primitive: battle.bin's is a word, the effects' own a pointer.
WORD_CURSOR = "D_800FA5F0"
POINTER_CURSOR = "g_effectPrimCursor"

ASM_ROOT = ROOT


WORD_RE = re.compile(r"^\s*/\*[^*]*\*/\s*\.word\s+([A-Za-z_]\w*)")


def asm_names(path, rodata=False):
    """The symbols a function's instructions name, in order; with rodata, the symbols its
    own .rodata holds instead (a table of handlers the function copies, say)."""
    out = []
    section = ".text"
    with open(os.path.join(ASM_ROOT, path)) as f:
        for line in f:
            s = line.strip()
            if s.startswith(".section"):
                section = s.split()[1]
                continue
            if rodata:
                m = WORD_RE.match(line)
                if section.startswith(".rodata") and m:
                    out.append(m.group(1))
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
    # A handler table in the function's own .rodata names functions the instructions don't.
    ra, rb = asm_names(src_asm, True), asm_names(dst_asm, True)
    if len(ra) == len(rb):
        a, b = a + ra, b + rb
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
    re.compile(r"^struct\s+(\w+)\s*\{", re.M),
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


def shared_includes(includes):
    """The headers of includes that any overlay may include, with those that the overlay's own
    headers bring along in place of the own ones."""
    out = []
    for inc in includes:
        found = [inc]
        if EFFECT_HEADER_RE.match(inc):
            with open(header_path(inc), errors="replace") as f:
                found = shared_includes(re.findall(r"^#include [<\"][^>\"]+[>\"]", f.read(), re.M))
        out += [i for i in found if i not in out]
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
            near.setdefault(grp["near"], []).extend(done)
    for grp in groups:
        srcs = [m for m in grp["members"] if m["state"] == "c"]
        if not srcs and grp["size"] > 8:
            # No copy has C: one that differs only in immediate values may.
            srcs = near.get(grp.get("near"), [])
        # A library function has to be linked, unless another overlay has it as C of its own: that
        # one stands apart from the rest of the library file, as the copies left here do.
        srcs = [m for m in srcs if not re.search(r"/(?:non)?matchings/lib/", m["asm"])]
        if not srcs:
            continue
        # A function matched since may already have been split again, which
        # moves its asm from nonmatchings/ to matchings/.
        if new_since is not None and not any(
                os.path.splitext(m["asm"])[0].replace("/matchings/", "/nonmatchings/") in new_since
                for m in srcs):
            continue
        for m in grp["members"]:
            if m["tier"] != "effects" or m["state"] != "asm":
                continue
            if only and m["binary"] not in only:
                continue
            src = srcs[0] if grp["size"] <= 8 else min(srcs[:SOURCES_TRIED], key=lambda c: named_changes(c, m))
            out[m["binary"]].append((src, m, grp["size"] <= 8 and grp["instructions"] == 2))
    return out


def named_changes(src, dst):
    """How many symbols the copy has to swap where one side has a name (a library function).
    The code can be the same around calls of functions that take different types, so the C
    to copy is the one that calls the same function."""
    names = rename_map(src["asm"], dst["asm"])
    if names is None:
        return len(asm_names(dst["asm"])) + 1
    return sum(not (PLACEHOLDER_NAME_RE.match(a) and PLACEHOLDER_NAME_RE.match(b)) for a, b in names.items())


def overlay_names(src_binary, dst_binary, cache={}):
    """What dst_binary calls the functions of src_binary that have the same code in both, and the
    symbols those refer to, for those that all of them agree on."""
    if (src_binary, dst_binary) in cache:
        return cache[src_binary, dst_binary]
    out, clash = {}, set()
    with open(GROUPS) as f:
        for grp in json.load(f):
            if grp["size"] <= 8:
                continue
            a = [m for m in grp["members"] if m["binary"] == src_binary]
            b = [m for m in grp["members"] if m["binary"] == dst_binary]
            if len(a) != 1 or len(b) != 1:
                continue
            pairs = [(a[0]["name"], b[0]["name"])] + list((rename_map(a[0]["asm"], b[0]["asm"]) or {}).items())
            for old, new in pairs:
                if out.setdefault(old, new) != new:
                    clash.add(old)
    cache[src_binary, dst_binary] = {old: new for old, new in out.items() if old not in clash}
    return cache[src_binary, dst_binary]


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


def renamer(names):
    """Rename symbols, and types or views named after them (D_801CCF78_Struct)."""
    order = sorted(names.items(), key=lambda kv: -len(kv[0]))
    # Flags named after a symbol (FUNC_801A5100_ARG0_FLAG_10) follow it.
    order += [(a.upper(), b.upper()) for a, b in order
              if re.match(r"(func|D)_[0-9A-F]{8}$", a) and re.match(r"(func|D)_[0-9A-F]{8}$", b)]

    # In one pass: a copy can have one of the source's names for another symbol.
    new_of = dict(reversed(order))
    pattern = re.compile(r"\b(%s)(?=\b|_[A-Za-z])" % "|".join(re.escape(old) for old, _ in order))

    def run(text):
        return pattern.sub(lambda m: new_of[m.group(1)], text) if order else text
    return run


def source_texts(src_path):
    """(path, text) of a source file and of the effect overlay headers it includes."""
    with open(src_path, errors="replace") as f:
        text = f.read()
    out = [(src_path, text)]
    for inc in re.findall(r"^#include [<\"][^>\"]+[>\"]", text, re.M):
        if EFFECT_HEADER_RE.match(inc) and os.path.exists(header_path(inc)):
            with open(header_path(inc), errors="replace") as f:
                out.append((header_path(inc), f.read()))
    return out


def own_header(path):
    """The header of an effect source file."""
    return os.path.join(ROOT, "include", "effect", os.path.basename(path)[:-2] + ".h")


def include_of(path):
    return '#include "%s"' % os.path.relpath(path, os.path.join(ROOT, "include")).replace(os.sep, "/")


def overlay_headers(effect):
    """The headers of an overlay's own source files."""
    d = os.path.join(ROOT, "include", "effect")
    return [os.path.join(d, fn) for fn in sorted(os.listdir(d))
            if re.match(r"%s(_\w+)?\.h$" % effect, fn)]


def find_typedef(name, texts):
    """The typedef of a struct or union named name in texts, braces matched."""
    for _, text in texts:
        # The fields' offset comments come along.
        text = re.sub(r"[ \t]*//[^\n]*", "", text)
        for m in re.finditer(r"^typedef\s+(?:struct|union)\b[^{;]*\{", text, re.M):
            depth, i = 0, m.end() - 1
            while i < len(text):
                depth += {"{": 1, "}": -1}.get(text[i], 0)
                if depth == 0:
                    break
                i += 1
            tail = re.match(r"\}\s*(\w+)\s*;", text[i:])
            if tail and tail.group(1) == name:
                return text[m.start():i + tail.end()]
    return None


def type_words(text):
    """Identifiers a declaration uses as types: the ones another name follows."""
    # A pointer to a struct named by its tag needs no declaration.
    text = re.sub(r"\b(?:struct|union)\s+\w+\s*\*", "void *", strip_comments(text))
    words = set(re.findall(r"\b([A-Za-z_]\w*)\b\s*\**\s*(?=[A-Za-z_])", text)) - KEYWORDS
    return words - set(re.findall(r"\}\s*(\w+)\s*;", text))


def decl_includes(text, defined, prefer):
    """Headers a block of declarations needs, beyond the names in defined."""
    want = type_words(text) - defined
    for inc in ['#include "common.h"']:
        want -= provides(inc)
    chosen = []
    # The header that declares a name itself first, then one that includes it.
    for find in (direct_provides, provides):
        for inc in prefer + psx_headers() + shared_headers():
            if not want:
                break
            got = find(inc) & want
            if got and inc not in chosen:
                chosen.append(inc)
                want -= provides(inc)
    if any(i.startswith('#include "battle/') and not needs_nothing(i) for i in chosen):
        chosen.insert(0, '#include "effect.h"')
    return list(dict.fromkeys(chosen)), want


def needs_nothing(include):
    """Whether a header includes what its declarations need: one with no #include doesn't."""
    with open(header_path(include), errors="replace") as f:
        return re.search(r"^#include", f.read(), re.M) is not None


def direct_provides(include, cache={}):
    """Identifiers a header declares itself."""
    if include not in cache:
        path = header_path(include)
        text = ""
        if os.path.exists(path):
            with open(path, errors="replace") as f:
                text = strip_comments(f.read())
        cache[include] = set()
        for r in DECL_RES:
            cache[include] |= set(r.findall(text))
    return cache[include]


def psx_headers(cache=[]):
    if not cache:
        d = os.path.join(ROOT, "include", "psxsdk")
        cache.extend('#include "psxsdk/%s"' % fn for fn in sorted(os.listdir(d)) if fn.endswith(".h"))
    return cache


def declared_in(name, text):
    """Whether text declares the global or type name."""
    text = strip_comments(text)
    return bool(re.search(r"^extern\b[^;(]*\b%s\b[^;(]*;" % re.escape(name), text, re.M)
                or re.search(r"\}\s*%s\s*;" % re.escape(name), text)
                or re.search(r"^typedef\b[^;{]*\b%s\s*;" % re.escape(name), text, re.M)
                or re.search(r"^#\s*define\s+%s\b" % re.escape(name), text, re.M))


def bring_globals(body, names, src_path, dst_path, effect, declared, target_text):
    """Declarations the target needs for the globals the copy reads.

    A list of {"path", "name", "text", "includes"}, one per global; or a
    string saying why a global can't be declared."""
    rename = renamer(names)
    texts = source_texts(src_path)
    old_of = {}
    for old, new in names.items():
        old_of.setdefault(new, old)
    # An overlay at the same addresses keeps the source's names.
    for _, text in texts[1:]:
        for name in re.findall(r"^extern\b[^;(]*?\b(\w+)\s*(?:\[[^\]]*\])?\s*;", strip_comments(text), re.M):
            old_of.setdefault(name, name)
    used = set(re.findall(r"(?<!->)(?<!\.)\b([A-Za-z_]\w*)\b(?!\s*\()", body.split("{", 1)[1]))
    out = []
    for new in sorted(used & set(old_of)):
        if own_definition(effect, new):
            continue
        home = [h for h in overlay_headers(effect) if declared_in(new, open(h, errors="replace").read())]
        if home or declared_in(new, target_text):
            # An earlier copy declared it, perhaps with an older form of the source's type.
            out.extend(sync_types(old_of[new], texts, effect, dst_path, rename, declared))
        if new in declared or declared_in(new, target_text):
            continue
        if home:
            out.append({"path": home[0], "name": new, "text": None, "includes": []})
            continue
        shared = [i for i in shared_headers() if re.search(
            r"^extern\b[^;(]*\b%s\s*;" % re.escape(new), strip_comments(open(header_path(i), errors="replace").read()), re.M)]
        if shared:
            out.append({"path": header_path(shared[0]), "name": new, "text": None, "includes": []})
            continue
        old = old_of[new]
        for where, text in texts:
            m = re.search(r"^extern\b[^;(]*\b%s\b[^;(]*;" % re.escape(old), strip_comments(text), re.M)
            if m:
                break
        else:
            return "no declaration of %s to copy" % old
        blocks = []
        pending = [m.group(0)]
        seen = set()
        while pending:
            block = pending.pop()
            blocks.insert(0, block)
            for word in sorted(type_words(block)):
                if word in seen or word in declared or word in KEYWORDS:
                    continue
                seen.add(word)
                body_of = find_typedef(word, texts)
                if body_of and not any(provides(i) & {word} for i in shared_headers()):
                    pending.append(body_of)
        text = rename("\n\n".join(blocks))
        for t in re.findall(r"\}\s*(\w+)\s*;", text):
            if any(declared_in(t, open(h, errors="replace").read()) for h in overlay_headers(effect)) \
                    or declared_in(t, target_text):
                return "the type %s already exists in %s" % (t, effect)
        path = dst_path if where.endswith(".c") else own_header(dst_path)
        prefer = [i for i in re.findall(r"^#include [<\"][^>\"]+[>\"]", texts[[w for w, _ in texts].index(where)][1], re.M)
                  if not EFFECT_HEADER_RE.match(i)]
        # A header includes what it needs itself.
        includes, missing = decl_includes(text, declared if path.endswith(".c") else set(), prefer)
        if missing and where.endswith(".h"):
            return "the declaration of %s needs %s" % (old, ", ".join(sorted(missing)))
        out.append({"path": path, "name": new, "text": text, "includes": includes})
    # A view named after a symbol (func_801A2EC4_scratch) that the body uses.
    body_words = set(re.findall(r"\b([A-Za-z_]\w*)\b", body))
    for where, text in texts:
        for t in re.findall(r"\}\s*(\w+)\s*;", strip_comments(text)):
            new = rename(t)
            # In an overlay at the source's own addresses the type keeps its name.
            base = re.match(r"func_[0-9A-F]{8}(?=_)", t)
            same = new == t and base and own_definition(effect, base.group(0))
            if (new == t and not same) or new not in body_words or new in declared or declared_in(new, target_text) \
                    or any(d["name"] == new or (d["text"] or "").find("} %s;" % new) >= 0 for d in out):
                continue
            if any(declared_in(new, open(h, errors="replace").read()) for h in overlay_headers(effect)):
                return "the type %s already exists in %s" % (new, effect)
            found = find_typedef(t, [(where, text)])
            path = dst_path if where.endswith(".c") else own_header(dst_path)
            # The source's own types that its fields use come along, declared before it.
            blocks, pending, seen = [found], [found], {t}
            while pending:
                for word in sorted(type_words(pending.pop()) - seen):
                    seen.add(word)
                    field = find_typedef(word, [(where, text)]) if rename(word) != word else None
                    if field and not declared_in(rename(word), target_text) and rename(word) not in declared:
                        blocks.insert(0, field)
                        pending.append(field)
                        out = [d for d in out if d["name"] != rename(word)]
            text_new = rename("\n\n".join(blocks))
            includes, missing = decl_includes(text_new, declared if path.endswith(".c") else set(), [])
            if missing:
                return "the type %s needs %s" % (new, ", ".join(sorted(missing)))
            out.insert(0, {"path": path, "name": new, "text": text_new, "includes": includes})
    # Flags and constants the source defines for itself, for the body or for a
    # declaration that comes along (an array's size).
    words = set(re.findall(r"\b([A-Z_][A-Z0-9_]*)\b",
                           "\n".join([body.split("{", 1)[1]] + [d["text"] or "" for d in out])))
    for where, text in texts:
        for m in re.finditer(r"^#\s*define\s+(\w+)(\([^)\n]*\))?[ \t]+([^\n]*)$", strip_comments(text), re.M):
            # Named after a symbol (renamed) or not (EFFECT_TINT_STEP), as long as the
            # target doesn't have it yet.
            new = rename(m.group(1))
            if new not in words or new in declared or any(d["name"] == new for d in out) \
                    or re.search(r"#\s*define\s+%s\b" % re.escape(new), target_text):
                continue
            home = define_home(where, text, names, effect, dst_path)
            if home is None:
                return "no place in %s for %s" % (effect, new)
            out.append({"path": home, "name": new, "text": "#define %s%s %s" % (new, m.group(2) or "", m.group(3).strip()),
                        "includes": [], "define": True})
    return out


def typedef_span(name, text):
    """(start, end) of the typedef of a struct or union named name in text, braces matched."""
    for m in re.finditer(r"^typedef\s+(?:struct|union)\b[^{;]*\{", text, re.M):
        depth, i = 0, m.end() - 1
        while i < len(text):
            depth += {"{": 1, "}": -1}.get(text[i], 0)
            if depth == 0:
                break
            i += 1
        tail = re.match(r"\}\s*(\w+)\s*;", text[i:])
        if tail and tail.group(1) == name:
            return m.start(), i + tail.end()
    return None


def named_fields(typedef):
    """The fields of a typedef, offset comment included, apart from padding."""
    inner = re.sub(r"[ \t]*//[^\n]*", "", typedef.split("{", 1)[1].rsplit("}", 1)[0])
    out = set()
    for line in inner.split("\n"):
        line = re.sub(r"\s+", " ", line).strip()
        if line and not re.search(r"\bpad\w*\s*(\[[^\]]*\])?\s*;$", line):
            out.add(line)
    return out


def field_places(fields):
    """The fields' offsets and names without their types, which the source may have corrected."""
    return {(re.match(r"(/\*\*.*?\*/)?", f).group(0),
             re.search(r"(\w+)\)?\s*(?:\[[^\]]*\]\s*)*;$", f).group(1) if f.endswith(";") else f)
            for f in fields}


def sync_types(old, texts, effect, dst_path, rename, declared):
    """Replacements for the struct types of a global the target already declares,
    where an earlier copy brought an older form of the source's type: each type the
    source's declaration of old needs, renamed, takes the place of the target's when
    the source has all of the target's named fields, whatever their types. Types the target doesn't
    have yet go in front of the first one replaced."""
    for _, text in texts:
        m = re.search(r"^extern\b[^;(]*\b%s\b[^;(]*;" % re.escape(old), strip_comments(text), re.M)
        if m:
            break
    else:
        return []
    chain, pending, seen = [], [m.group(0)], set()
    while pending:
        block = pending.pop()
        for word in sorted(type_words(block)):
            # A type already in scope isn't skipped: in an overlay at the source's own
            # addresses it is the very type to bring up to date.
            if word in seen or word in KEYWORDS:
                continue
            seen.add(word)
            found = find_typedef(word, texts)
            if found and not any(provides(i) & {word} for i in shared_headers()):
                chain.insert(0, (word, found))
                pending.append(found)
    files = overlay_headers(effect) + overlay_sources(effect)
    if dst_path not in files:
        files.append(dst_path)
    out, missing = [], []
    for word, found in chain:
        new_name, new_text = rename(word), rename(found)
        for path in files:
            if not os.path.exists(path):
                continue
            with open(path, errors="replace") as f:
                text = f.read()
            span = typedef_span(new_name, text)
            if span:
                break
        else:
            missing.append(new_text)
            continue
        have = text[span[0]:span[1]]
        mine, theirs = named_fields(have), named_fields(new_text)
        if mine == theirs or not field_places(mine) <= field_places(theirs):
            continue
        out.append({"path": path, "name": new_name, "replace": have,
                    "text": "\n\n".join(missing + [new_text]), "includes": []})
        missing = []
    return out


def define_home(where, text, names, effect, dst_path):
    """Where a define from the source's file `where` goes in the target: the
    file that holds the target's copy of a function `where` declares, or the
    target file itself."""
    if where.endswith(".c"):
        return dst_path
    for f in re.findall(r"\b(\w+)\s*\([^;{]*\)\s*;", strip_comments(text)):
        if f in names:
            home = own_definition(effect, names[f])
            if home:
                return own_header(home)
    return own_header(dst_path)


def overlay_users(effect, name, dst_path):
    """Whether a file of the overlay other than dst_path calls or points at name."""
    unit = os.path.basename(dst_path)[:-2]
    # A call, a table entry, or its address loaded to pass on (a task's callback).
    use = re.compile(r"\b(?:jal|\.word)\s+%s\b|%%(?:hi|lo)\(%s\)" % (re.escape(name), re.escape(name)))
    base = os.path.join(ASM_ROOT, "asm", "ovl", effect)
    for dirpath, _, files in os.walk(base):
        if os.path.basename(dirpath) == unit:
            continue
        for fn in files:
            if fn.endswith(".s"):
                with open(os.path.join(dirpath, fn), errors="replace") as f:
                    if use.search(f.read()):
                        return True
    word = re.compile(r"\b%s\s*\(" % re.escape(name))
    for path in overlay_sources(effect):
        if path == dst_path:
            continue
        with open(path, errors="replace") as f:
            text = f.read()
        if word.search(text) and not re.search(r'INCLUDE_ASM\("[^"]+",\s*%s\)' % re.escape(name), text):
            return True
    return False


def overlay_sources(effect, cache={}):
    """The C files config/ff8.yaml builds into an overlay."""
    if effect not in cache:
        out, inside = [], False
        with open(os.path.join(ROOT, "config", "ff8.yaml")) as f:
            for line in f:
                if line.startswith("- name: "):
                    inside = line.strip() == "- name: %s" % effect
                    continue
                m = inside and re.match(r"^\s+- \[0x[0-9A-Fa-f]+, c, ([\w/]+)\]", line)
                if m:
                    out.append(os.path.join(ROOT, "src", "effect", m.group(1) + ".c"))
        cache[effect] = out
    return cache[effect]


def public_prototype(dst_name, names, src_path, dst_path, body):
    """The prototype a public copy needs in the target file's header: the
    source's prototype (or definition), renamed."""
    old = [k for k, v in names.items() if v == dst_name][0]
    for _, text in source_texts(src_path) if src_path else []:
        m = re.search(r"^((?:static\s+)?[A-Za-z_][^\n;{(]*\b%s\s*\([^;{]*\))\s*;" % re.escape(old),
                      strip_comments(text), re.M)
        if m:
            line = m.group(1)
            break
    else:
        line = body.split("{", 1)[0].strip()
    line = re.sub(r"^static\s+", "", re.sub(r"\s+", " ", renamer(names)(line))) + ";"
    return {"path": own_header(dst_path), "name": dst_name, "text": line, "proto": True,
            "includes": decl_includes(line, set(), [])[0]}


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
    # A comment on a line of its own leaves an empty line behind.
    body = re.sub(r"\n{3,}", "\n\n", strip_comments(body))
    # A constant or type named after a symbol that this function doesn't refer to itself.
    for base in sorted(set(re.findall(r"\b((?:D|func)_[0-9A-F]{8})_\w+", body)) - set(names)):
        if base in overlay_names(src["binary"], dst["binary"]):
            names[base] = overlay_names(src["binary"], dst["binary"])[base]
    values = immediates(src["asm"], dst["asm"])
    if values is None:
        return None, "an immediate of the near copy maps to two values"
    if values:
        body = substitute(body, values)
        if body is None:
            return None, "the values that differ from the near copy aren't literals in its C"
    body = renamer(names)(body)
    if names.get(WORD_CURSOR) == POINTER_CURSOR:
        # The casts that a cursor kept as a word needs go when it is a pointer.
        body = re.sub(r"\b%s = \(s32\)" % POINTER_CURSOR, POINTER_CURSOR + " = ", body)
        body = re.sub(r"\((?:\w+ )+\*\)%s\b" % POINTER_CURSOR, POINTER_CURSOR, body)
    path = target_file(dst["binary"], dst_name)
    if path is None:
        return None, "no INCLUDE_ASM for %s" % dst_name
    # Battle calls an overlay's first function with the animation set and uses the pool it
    # returns. C that drops both compiles to the same bytes, so a match doesn't show it.
    if re.search(r"_80(?:19|1A|1B)0000$", dst_name) and re.match(r"(?:static\s+)?void\s+\w+\s*\(\s*void\s*\)\s*\{\s*\S+\(", body):
        return None, "the overlay's entry has to pass its argument on and return the result"
    includes = shared_includes(includes)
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
    # Its own name can be another overlay's function in a shared header.
    chosen = needed_includes(re.sub(r"\b%s\b" % re.escape(dst_name), "", body), includes, existing)
    # A target that already declares the function without static keeps it public.
    if body.startswith("static "):
        public = re.compile(r"^(?!static\b)[A-Za-z_][^\n;{]*\b%s\s*\([^;{]*\)\s*;" % re.escape(dst_name), re.M)
        headers = [header_path(i) for i in existing]
        texts = [target_text] + [open(h, errors="replace").read() for h in headers if os.path.exists(h)]
        if any(public.search(t) for t in texts):
            body = body[len("static "):]
    # Another file of the overlay calls it or points at it, from asm or C, so it can't be static.
    if body.startswith("static ") and overlay_users(dst["binary"], dst_name, path):
        body = body[len("static "):]
    # Every function the copy calls needs a prototype in scope.
    protos = []
    declared = set()
    for inc in existing + chosen:
        declared |= provides(inc)
    calls = set(re.findall(r"\b([A-Za-z_]\w*)\s*\(", body.split("{", 1)[1])) - KEYWORDS
    # A function the copy points at (a handler table) needs one as well.
    words = set(re.findall(r"(?<!->)(?<!\.)\b([A-Za-z_]\w*)\b", body.split("{", 1)[1]))
    calls |= {n for n in words & set(names.values()) if own_definition(dst["binary"], n)}
    if src["binary"].startswith("effect_"):
        stale = sorted(w for w in words - set(names.values()) if re.match(r"func_[0-9A-F]{8}$", w)
                       and own_definition(src["binary"], w) and not own_definition(dst["binary"], w))
        if stale:
            return None, "points at %s through data, which the copy can't rename" % stale[0]
    retypes = []
    macros = set()
    if src_path is not None:
        with open(src_path, errors="replace") as f:
            macros = {renamer(names)(m) for m in re.findall(r"^#\s*define\s+(\w+)\(", f.read(), re.M)}
    for callee in sorted(calls):
        # Before the declared check: a header of the overlay may declare an empty
        # handler with the signature it has to lose.
        retyped = retype_empty(callee, names, src_path, path, dst["binary"])
        if retyped:
            retypes.append(retyped)
            home, _, new = retyped
            protos.append(("proto", path if home == path else own_header(home), new + ";"))
            continue
        if callee in declared:
            continue
        if re.search(r"^[^\n]*\b%s\s*\([^;{]*\)\s*;" % re.escape(callee), target_text, re.M):
            continue
        if re.search(r"#\s*define\s+%s\b" % re.escape(callee), target_text):
            continue
        # A macro with arguments that the source defines for itself: bring_globals brings it.
        if callee in macros:
            continue
        found = bring_prototype(callee, names, src_path, path, dst["binary"])
        if found is None:
            return None, "no prototype for %s in the target" % callee
        if isinstance(found, str):
            return None, "%s: %s" % (callee, found)
        if found[0] == "include":
            chosen.append(found[1])
            declared |= provides(found[1])
        else:
            protos.append(found)
    # Every global the copy reads needs a declaration in the target.
    decls = []
    if src_path is not None:
        found = bring_globals(body, names, src_path, path, dst["binary"], declared, target_text)
        if isinstance(found, str):
            return None, found
        decls = found
    # Another file of the overlay calls the copy: its header declares it.
    if not body.startswith("static ") and overlay_users(dst["binary"], dst_name, path):
        proto = public_prototype(dst_name, names, src_path, path, body)
        if not has_prototype(proto["path"], dst_name):
            decls.append(proto)
    return {"path": path, "name": dst_name, "body": body, "protos": protos, "decls": decls,
            "retypes": retypes, "resigns": stale_prototypes(dst_name, body, path, dst["binary"]),
            "includes": chosen, "all_includes": includes}, None


def own_prototype_re(name):
    return re.compile(r"^(static\s+)?([A-Za-z_][^\n;{(]*\b%s\s*\([^;{]*\))\s*;" % re.escape(name), re.M)


def signature_of(body):
    """A definition's return type, name and parameters, without static."""
    return re.sub(r"^static\s+", "", body.split("{", 1)[0].strip())


def stale_prototypes(name, body, path, effect):
    """The target's files whose prototype of the copy differs from its definition: an earlier
    copy called the function before its source had C, so its types were a guess."""
    out = []
    for p in [path] + overlay_headers(effect):
        with open(p, errors="replace") as f:
            found = own_prototype_re(name).search(f.read())
        if found and found.group(2) != signature_of(body):
            out.append(p)
    return out


def retype_empty(callee, names, src_path, dst_path, effect):
    """(file, old signature, new signature) when the target overlay defines callee as an
    empty function whose signature differs from the one the source gives its own copy. An
    empty function compiles the same whatever its parameters are, so it takes the source's
    (a handler in a table needs the table's type), keeping its own static. None otherwise."""
    home = own_definition(effect, callee)
    if home is None or src_path is None:
        return None
    with open(home, errors="replace") as f:
        m = re.search(r"^((?:static\s+)?[A-Za-z_][^\n;{(]*\b%s\s*\([^;{]*\))\s*\{\s*\}"
                      % re.escape(callee), strip_comments(f.read()), re.M)
    if not m:
        return None
    old = re.sub(r"\s+", " ", m.group(1))
    static = old.startswith("static ")
    if static and home != dst_path:
        return None
    src_name = [k for k, v in names.items() if v == callee] or [callee]
    for _, text in source_texts(src_path):
        found = re.search(r"^((?:static\s+)?[A-Za-z_][^\n;{(]*\b%s\s*\([^;{]*\))\s*[;{]"
                          % re.escape(src_name[0]), strip_comments(text), re.M)
        if found:
            new = renamer(names)(re.sub(r"^(?:static|extern) ", "", re.sub(r"\s+", " ", found.group(1))))
            if new == re.sub(r"^static ", "", old):
                return None
            return home, old, ("static " if static else "") + new
    return None


def signature_re(sig):
    """A regex for a function's signature however it is spaced."""
    return r"\s*".join(re.escape(t) for t in re.findall(r"\w+|[^\w\s]", sig))


def retype(home, old, new):
    """Give an empty function, and its prototypes in its file and header, a new signature."""
    plain_old, plain_new = re.sub(r"^static ", "", old), re.sub(r"^static ", "", new)
    for path in (home, own_header(home)):
        if not os.path.exists(path):
            continue
        with open(path) as f:
            text = f.read()
        changed = re.sub(r"^(static\s+)?" + signature_re(plain_old) + r"(\s*[;{])",
                         lambda m: (m.group(1) or "") + plain_new + m.group(2), text, flags=re.M)
        if changed != text and path.endswith(".h"):
            # The header now names the new parameter's type, so it includes what declares it.
            changed = "\n".join(insert_includes(changed.split("\n"), decl_includes(plain_new, set(), [])[0]))
        with open(path, "w") as f:
            f.write(changed)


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
        # A function outside the overlays that no header declares, such as the SDK's
        # MatrixNormal: the source declares it itself, and says why on the same line.
        with open(src_path, errors="replace") as f:
            m = re.search(r"^[A-Za-z_][^\n;{(]*\b%s\s*\([^;{\n]*\)\s*;[ \t]*//[^\n]*" % re.escape(callee), f.read(), re.M)
        return ("proto", dst_path, m.group(0)) if m else None
    # When the overlay already has C for it, the prototype is that definition's, static
    # included.
    with open(home, errors="replace") as f:
        m = re.search(r"^((?:static\s+)?[A-Za-z_][^\n;{(]*\b%s\s*\([^;{]*\))\s*\{" % re.escape(callee),
                      strip_comments(f.read()), re.M)
    if m:
        line = re.sub(r"\s+", " ", m.group(1)) + ";"
        if home == dst_path:
            return "proto", dst_path, line
        if line.startswith("static "):
            return None
        return "proto", own_header(home), line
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
            line = re.sub(r"^(?:static|extern) ", "", line)
            rename = renamer(names)
            line = rename(line) + ";"
            dst = dst_path if home == dst_path else own_header(home)
            own = ""
            if os.path.exists(dst):
                with open(dst, errors="replace") as f:
                    own = f.read()
            # A view type named after the function comes along, renamed after
            # the target's function.
            missing = {t for t in decl_includes(line, set(), [])[1] if not declared_in(t, own)}
            pairs = [(rename(t), t) for path, text in source_texts(src_path)
                     for t in re.findall(r"\}\s*(\w+)\s*;", strip_comments(text))]
            types = []
            for t in sorted(missing):
                old_t = [o for n, o in pairs if n == t]
                found = old_t and find_typedef(old_t[0], source_texts(src_path))
                if not found or any(declared_in(t, open(h, errors="replace").read())
                                    for h in overlay_headers(effect)):
                    return "its prototype needs %s" % t
                types.append(rename(found))
            return "proto", dst, "\n\n".join(types + [line])
    return None


def add_prototype(path, line, user):
    """Write a brought-along prototype: after the includes of the .c file that
    holds the function, or in that file's header, which user then includes."""
    if path.endswith(".c"):
        with open(path) as f:
            lines = f.read().split("\n")
        own = "\n".join(lines)
        lines = insert_includes(lines, [i for i in decl_includes(line, set(), [])[0]
                                        if not provides(i) <= set().union(*[provides(e) for e in
                                            re.findall(r'^#include "[^"]+"', own, re.M)] + [set()])])
        last = max(i for i, l in enumerate(lines) if l.startswith("#include"))
        # After the types it names, when the file has them.
        named = re.findall(r"\w+", line)
        last = max([last] + [i for i, l in enumerate(lines)
                             if re.match(r"\}\s*(\w+)\s*;", l) and re.match(r"\}\s*(\w+)", l).group(1) in named])
        lines[last + 1:last + 1] = ["", line]
        with open(path, "w") as f:
            f.write("\n".join(lines))
        return
    unit = os.path.basename(path)[:-2]
    include = '#include "effect/%s.h"' % unit
    if os.path.exists(path):
        with open(path) as f:
            lines = f.read().rstrip("\n").split("\n")
        lines = insert_includes(lines, decl_includes(line, set(), [])[0])
        at = max(i for i, l in enumerate(lines) if l.startswith("#endif"))
        lines[at:at] = [line, ""]
        text = "\n".join(lines) + "\n"
    else:
        guard = "EFFECT_%s_H" % unit.upper()
        includes = ['#include "common.h"'] + decl_includes(line, set(), [])[0]
        text = ("#ifndef %s\n#define %s\n\n%s\n\n%s\n\n#endif /* %s */\n"
                % (guard, guard, "\n".join(includes), line, guard))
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


def has_prototype(path, name):
    if not os.path.exists(path):
        return False
    with open(path, errors="replace") as f:
        return bool(re.search(r"\b%s\s*\([^;{]*\)\s*;" % re.escape(name), strip_comments(f.read())))


def insert_includes(lines, includes):
    """Add the include lines that are missing, after the last one there is."""
    missing = [i for i in includes if i not in lines]
    if missing:
        at = [i for i, l in enumerate(lines) if l.startswith("#include")]
        at = at[-1] + 1 if at else next(i for i, l in enumerate(lines) if l.startswith("#define")) + 2
        lines[at:at] = missing
    return lines


def add_decl(d, user):
    """Write a declaration a copy brought along, and include its header in user."""
    if d.get("replace") is not None:
        # A newer form of a type the target has. Another copy may have written it already.
        with open(d["path"]) as f:
            text = f.read()
        if d["replace"] in text:
            with open(d["path"], "w") as f:
                f.write(text.replace(d["replace"], d["text"], 1))
        return
    if d.get("define") and d["path"].endswith(".h") and os.path.exists(d["path"]):
        # Before the first line that uses it (an array's size), when one does.
        with open(d["path"]) as f:
            lines = f.read().split("\n")
        if not any(re.match(r"#\s*define\s+%s\b" % re.escape(d["name"]), l) for l in lines):
            use = [i for i, l in enumerate(lines) if re.search(r"\b%s\b" % re.escape(d["name"]), l)]
            if use:
                lines[use[0]:use[0]] = [d["text"]]
                with open(d["path"], "w") as f:
                    f.write("\n".join(lines))
                return
    if d["text"] is not None and d["path"].endswith(".c"):
        with open(d["path"]) as f:
            text = f.read()
        # An extern that uses a define (an array's size) doesn't declare it.
        there = re.search(r"^#\s*define\s+%s\b" % re.escape(d["name"]), text, re.M) if d.get("define") \
            else declared_in(d["name"], text)
        if not there:
            # Two globals of one copy can share a type. The new block goes above the old one, so
            # it keeps the type.
            for t in re.findall(r"^\}\s*(\w+)\s*;", d["text"], re.M):
                new, old = typedef_span(t, d["text"]), typedef_span(t, text)
                if new and old and d["text"][slice(*new)] == text[slice(*old)]:
                    text = text[:old[0]] + text[old[1]:].lstrip("\n")
            lines = text.split("\n")
            last = max(i for i, l in enumerate(lines) if l.startswith("#include"))
            lines[last + 1:last + 1] = ["", d["text"]]
            with open(d["path"], "w") as f:
                f.write("\n".join(lines))
        return
    if d["text"] is not None and not d.get("proto"):
        # An earlier copy may have declared the same global in another header.
        effect = re.match(r"effect_\d+", os.path.basename(user)).group(0)
        home = [h for h in overlay_headers(effect)
                if h != d["path"] and declared_in(d["name"], open(h, errors="replace").read())]
        if home:
            d = dict(d, path=home[0], text=None)
    if d["text"] is not None:
        includes = ['#include "common.h"'] + d.get("includes", [])
        if os.path.exists(d["path"]):
            with open(d["path"]) as f:
                text = f.read()
            if d.get("proto") and has_prototype(d["path"], d["name"]) or \
                    not d.get("proto") and declared_in(d["name"], text):
                lines = None
            else:
                lines = insert_includes(text.rstrip("\n").split("\n"), includes)
                at = max(i for i, l in enumerate(lines) if l.startswith("#endif"))
                lines[at:at] = [d["text"], ""]
        else:
            unit = os.path.basename(d["path"])[:-2]
            guard = "EFFECT_%s_H" % unit.upper()
            lines = ["#ifndef " + guard, "#define " + guard, ""] + includes + ["", d["text"], "",
                                                                                "#endif /* %s */" % guard]
        if lines is not None:
            with open(d["path"], "w") as f:
                f.write("\n".join(lines) + "\n")
    with open(user) as f:
        text = f.read()
    if d.get("proto"):
        # The header's prototype replaces one at the top of the file.
        text = re.sub(r"^(?!static\b)[A-Za-z_][^\n;{(]*\b%s\s*\([^;{]*\)\s*;\n\n?" % re.escape(d["name"]),
                      "", text, count=1, flags=re.M)
    lines = insert_includes(text.split("\n"), [include_of(d["path"])])
    with open(user, "w") as f:
        f.write("\n".join(lines))


def copy_paths(c):
    """Every file applying a copy may write."""
    out = {c["path"]} | set(c.get("resigns", []))
    for _, path, _ in c.get("protos", []):
        out.add(path)
        if path.endswith(".h"):
            out.add(os.path.join(ROOT, "src", "effect", os.path.basename(path)[:-2] + ".c"))
    for d in c.get("decls", []):
        out.add(d["path"])
    for home, _, _ in c.get("retypes", []):
        out |= {home, own_header(home)}
    return out


def apply_copy(c, all_includes=False):
    with open(c["path"]) as f:
        text = f.read()
    text, n = re.subn(INCLUDE_ASM_RE % re.escape(c["name"]), lambda m: c["body"] + "\n", text, count=1)
    if n != 1:
        return False
    if c["body"].startswith("static "):
        # Another copy may already have brought a prototype for it, without the static.
        text = re.sub(r"^(?!static\b)([A-Za-z_][^\n;{(]*\b%s\s*\([^;{]*\)\s*;)" % re.escape(c["name"]),
                      r"static \1", text, flags=re.M)
    wanted = c["all_includes"] if all_includes else c["includes"]
    missing = [i for i in wanted if i not in text]
    if missing:
        lines = text.split("\n")
        last = max(i for i, l in enumerate(lines) if l.startswith("#include"))
        lines[last + 1:last + 1] = missing
        text = "\n".join(lines)
    with open(c["path"], "w") as f:
        f.write(text)
    for path in c.get("resigns", []):
        with open(path) as f:
            text = f.read()
        text = own_prototype_re(c["name"]).sub(
            lambda m: (m.group(1) or "") + signature_of(c["body"]) + ";", text)
        with open(path, "w") as f:
            f.write(text)
    for home, old, new in c.get("retypes", []):
        retype(home, old, new)
    for _, path, line in c.get("protos", []):
        with open(path if os.path.exists(path) else c["path"]) as f:
            text = f.read()
        # Another copy may have brought the types that come with the prototype.
        for t in re.findall(r"^\}\s*(\w+)\s*;", line, re.M):
            if path.endswith(".c") and declared_in(t, text):
                line = line.replace(find_typedef(t, [(path, line)]), "").strip()
        name = re.search(r"\b(\w+)\s*\([^()]*\)\s*;\s*$", line)
        if path.endswith(".c") and name and not line.startswith("static ") and re.search(
                r"^static\s[^\n;{(]*\b%s\s*\(" % re.escape(name.group(1)), text, re.M):
            # Another copy already made it a static function of this file.
            line = "static " + line
        if line not in text:
            add_prototype(path, line, c["path"])
    for d in c.get("decls", []):
        add_decl(d, c["path"])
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


def portable(effect=None):
    """Whether the portability checks pass for the overlay as it is now built (every built
    binary without one), and the source files and symbols their new findings name."""
    r = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "portability", "run.py")]
                       + (["--bin", effect] if effect else []),
                       cwd=ROOT, capture_output=True, text=True)
    named = set()
    for line in (r.stdout + r.stderr).split("\n"):
        if line.startswith("new:"):
            paths = re.findall(r"\b(src/[\w/]+\.c)\b", line)
            if "ERROR" in line:
                # A file cc1 rejects names no symbol.
                named |= {os.path.join(ROOT, p) for p in paths}
            for p in paths:
                line = line.replace(p, "")
            named |= set(re.findall(r"\b[A-Za-z_]\w*\b", line)) - KEYWORDS
    return r.returncode == 0, named


def mentions(c, named):
    """Whether a portability finding names a file a copy writes, or a symbol
    the copy defines, calls or declares."""
    text = "\n".join([c["body"]] + [p[2] for p in c["protos"]] + [d["text"] or "" for d in c["decls"]])
    words = set(re.findall(r"\b[A-Za-z_]\w*\b", text)) - KEYWORDS - {"void", "s32", "u32", "s16", "u16", "u8", "s8"}
    return bool(words & named) or bool(copy_paths(c) & named)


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


def row_of(effect, dst, src, status, reason=None, text=None):
    row = {"effect": effect, "addr": dst["addr"], "key": key_of(dst),
           "from": "%s:%s" % (src["binary"], src["addr"]), "from_name": src["name"],
           "status": status}
    if reason:
        row["reason"] = reason
    if text:
        row["hash"] = text
    return row


def one_at_a_time(effect, copies, paths, baseline):
    """Apply the copies one by one and return those that match, and, with a baseline, add no
    warning to it."""
    def good():
        if baseline is None:
            return build(effect, paths)[0]
        return verify(effect, paths, baseline)

    kept = []
    for c in copies:
        one = snapshot(copy_paths(c))
        for all_includes in (False, True):
            if all_includes and c["all_includes"] == c["includes"]:
                break
            apply_copy(c, all_includes)
            if good():
                kept.append(c)
                break
            restore(one)
    return kept


def build_overlay(job):
    """Plan an overlay's copies, write them and keep those that build and match with no new
    warning. Returns (result rows of the copies not kept, the overlay's kept copies and what
    the portability step needs, or None)."""
    effect, items, dry_run, retry, before, asm_root = job
    global ASM_ROOT
    ASM_ROOT = asm_root
    results = []

    def report(dst, src, status, reason=None, text=None):
        results.append(row_of(effect, dst, src, status, reason, text))
        print(json.dumps(results[-1]))
        sys.stdout.flush()

    copies = []
    for src, dst, empty in items:
        c, err = plan_copy(src, dst, empty)
        if err:
            report(dst, src, "not tried", err)
            continue
        c["src"] = src
        c["dst"] = dst
        c["hash"] = hashlib.sha1("\n".join(
            [c["body"]] + c["all_includes"] + [p[2] for p in c["protos"]]
            + [d["text"] or d["path"] for d in c["decls"]]
            + [r[2] for r in c["retypes"]] + c["resigns"]).encode()).hexdigest()
        old = before.get(key_of(dst), {})
        if old.get("status") == "failed" and old.get("hash") == c["hash"] and not retry:
            report(dst, src, "failed", FAILED_BEFORE, c["hash"])
        else:
            copies.append(c)
    if dry_run or not copies:
        for c in copies:
            report(c["dst"], c["src"], "planned")
        return results, None
    paths = sorted(set().union(*[copy_paths(c) for c in copies]))
    snap = snapshot(paths)
    paths = [p for p in paths if p.endswith(".c")]
    _, baseline = build(effect, paths)
    for c in copies:
        apply_copy(c)
    if verify(effect, paths, baseline):
        kept = copies
    else:
        # Try them one at a time and keep the ones that match. A corrected type that one copy
        # brings can warn until another copy corrects its user, so warnings are first
        # counted over all of the kept copies.
        restore(snap)
        kept = one_at_a_time(effect, copies, paths, None)
        if kept and not verify(effect, paths, baseline):
            restore(snap)
            kept = one_at_a_time(effect, copies, paths, baseline)
    for c in copies:
        if c not in kept:
            report(c["dst"], c["src"], "failed", "doesn't build or match as a copy", c["hash"])
    if not kept:
        return results, None
    return results, {"effect": effect, "kept": kept, "snap": snap, "paths": paths,
                     "baseline": baseline}


def settle(effect, overlay, strict=False):
    """Check one overlay's kept copies with the portability checks: keep the copies the new
    findings don't name, then try the others in halves until each bad one is alone. Returns
    (kept, the copies the checks reject). With strict, any new finding counts, for when the
    findings name no copy at all."""
    kept, snap, paths, baseline = (overlay[k] for k in ("kept", "snap", "paths", "baseline"))

    found = {}

    def clean(copies):
        # Some checks read every source file, so a finding that names none of these copies
        # belongs to another overlay's.
        ok, found["named"] = portable(effect)
        return ok or not strict and not any(mentions(c, found["named"]) for c in copies)

    if clean(kept):
        return kept, []
    named = found["named"]
    unportable = []
    suspects = [c for c in kept if mentions(c, named)] or kept
    kept = [c for c in kept if c not in suspects]
    restore(snap)
    for c in kept:
        apply_copy(c)
    if kept and not (verify(effect, paths, baseline) and clean(kept)):
        restore(snap)
        suspects, kept = kept + suspects, []
    todo = [suspects]
    while todo:
        part = todo.pop(0)
        one = snapshot(set().union(*[copy_paths(c) for c in part]))
        for c in part:
            apply_copy(c)
        if verify(effect, paths, baseline) and clean(part):
            kept += part
            continue
        restore(one)
        if len(part) == 1:
            unportable += part
        else:
            todo[:0] = [part[:len(part) // 2], part[len(part) // 2:]]
    build(effect, paths)
    return kept, unportable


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
    ap.add_argument("-j", "--jobs", type=int, default=1,
                    help="overlays to build at once")
    ap.add_argument("--only", type=pick.only_set, metavar="SET",
                    help="only copy into these overlays, e.g. effect_006,effect_228-250")
    args = ap.parse_args()
    if args.only is not None:
        args.effects = sorted(args.only.intersection(args.effects or args.only))
        if not args.effects:
            ap.error("--only holds none of the overlays named")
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

    jobs = [(effect, work[effect], args.dry_run, args.retry,
             {k: r for k, r in before.items() if r.get("effect") == effect}, ASM_ROOT)
            for effect in sorted(work)]
    if args.jobs > 1 and len(jobs) > 1:
        # Each overlay builds in a directory of its own and its copies write only its own
        # files, so overlays can go side by side.
        with concurrent.futures.ProcessPoolExecutor(args.jobs) as pool:
            done = list(pool.map(build_overlay, jobs))
    else:
        done = [build_overlay(job) for job in jobs]
    pending = {}
    for rows, overlay in done:
        results += rows
        if overlay:
            pending[overlay["effect"]] = overlay

    # A copy can match and still repeat a declaration the portability checks reject. Some of
    # those checks read every source file, so they run once over the whole tree; an overlay
    # whose copies a new finding names is checked again by itself, its copies in halves.
    # When a finding names no copy, every overlay is.
    settled = {}
    if pending:
        ok, named = portable()
        blamed = [] if ok else [e for e in sorted(pending)
                                if any(mentions(c, named) for c in pending[e]["kept"])]
        for effect in blamed:
            settled[effect] = settle(effect, pending[effect])
        if not ok and not blamed:
            for effect in sorted(pending):
                settled[effect] = settle(effect, pending[effect], strict=True)
    for effect, overlay in sorted(pending.items()):
        kept, unportable = settled.get(effect, (overlay["kept"], []))
        if kept:
            touched.add(effect)
        for c in overlay["kept"]:
            if c in kept:
                results.append(row_of(effect, c["dst"], c["src"], "matched"))
            else:
                results.append(row_of(effect, c["dst"], c["src"], "failed",
                                      "the overlay fails tools/portability/run.py with it", c["hash"]))
            print(json.dumps(results[-1]))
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
