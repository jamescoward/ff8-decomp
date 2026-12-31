#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
#
# Adapted from ff9-3ds tools/portify.py (https://github.com/maurizi/ff9-3ds, commit 41c3c74),
# which is CC0. Changed for this repository's source layout and macros.
"""Copy a decompilation C file or header into build/ with the PS1-only parts adapted.

    portify.py SRC OUT [--report FILE]

src/ and include/ are never modified. The copy differs from SRC in these ways:

- port/config/patches.txt: exact-text replacements, each with the number of times its text
  must occur. A patch whose text has moved or gone fails the build. One that many files need is a template there.
- A register variable's pinned MIPS register (`register s32 x asm("$6")`) is dropped. It only
  steers the PS1 compiler's register allocation.
- A call through a cast that passes nothing, `((void (*)())func)()`, passes the parameters of the
  function it is in. The original leaves its own arguments in their registers for the callee, which
  a native compiler doesn't do. It fails where that function takes none.
- Scratchpad and hardware register addresses (`0x1F80xxxx`) become `PSX_HW(0x1F80xxxx)`, and an
  address plus an offset in their own parentheses, `(0x1F801C00 + voice * 16)`, becomes
  `(PSX_HW(0x1F801C00 + voice * 16))`.
- Main RAM addresses (`0x80xxxxxx` in [0x80010000, 0x80200000)) become `PSX_ADDR(...)`, except
  inside `PSX_RAM(type, addr)`, which the prelude maps itself, and the literals that
  port/config/addr_plain.txt lists as plain numbers. Each one wrapped is listed in the report:
  the decompilation should mark it with PSX_RAM or a symbol (docs/port-requests.md).
- The bit that the effects OR into the address of the next free primitive, `0x80000000`, becomes the start of
  `psx_ram`, which is 16 MiB aligned (docs/port-design.md section 7).
- An effect's use of its own first function as memory, `(u8 *)func_801A0000`, becomes the address in `psx_ram` where
  the overlay is loaded.
- The effects leave out polygons that are wholly outside of the PS1's picture, going by bits that they set for each corner. In
  widescreen battles that begins further out (port_wide_beside and port_wide_above in port/include/port_mem.h).
- Inline asm left after that fails the build, unless it is empty (a register allocation
  barrier), inside a `#ifndef NON_MATCHING` branch, which the port never compiles, or in a
  macro definition, which fails where the port compiles a use of it.
"""
import argparse
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
PATCH_FILE = os.path.join(ROOT, "port", "config", "patches.txt")
PLAIN_FILE = os.path.join(ROOT, "port", "config", "addr_plain.txt")

HW = re.compile(r"(?<![\w(])0x1[Ff]80[0-9A-Fa-f]{4}\b")
# A register address and an offset in their own parentheses: (0x1F801C00 + voice * 16).
HW_SUM = re.compile(r"(?<![\w])\(\s*(0x1[Ff]80[0-9A-Fa-f]{4})\s*\+((?:[^()]|\([^()]*\))*)\)")
RAM = re.compile(r"(?<!\w)0x80[0-9A-Fa-f]{6}\b")
# The effects keep the next free primitive's address in a word, and set bit 31 to make an address of a link's 24
# bits. The word is D_800FA5F0 or a field 0x7C of the effect's own.
LINK_BIT = re.compile(r"#define \w*(?:D_800FA5F0|UNK7C)_FLAG_80000000 (0x80000000)\b")
# An effect reaches the data in its own overlay by an offset from the overlay's start, whose symbol is a function's.
EFFECT_START = re.compile(r"(?<=\*\))&?func_(801A0000|80190000)\b(?!\s*\()")
# How the effects, and the battle for them, find what is wholly outside of the PS1's picture: a flag for each corner that is past an
# edge. The edge is a number, a macro for that, or a member that has been set to it. FLAG is what follows: the flag, and not a corner
# that is moved to the edge.
FLAG = r"(?=\)\s*\{\s*(?:(?:\*\(u16 \*\)&?)?[\w.>\[\]-]+ (?:\|= |= (?!-?\d+;))|(?:flags|[\w.>\[\]-]+\.half) = \d;))"
EDGES = {"320": (320, "beside"), "321": (321, "beside"), "WIDTH": (320, "beside"),
         "216": (216, "above"), "217": (217, "above"), "HEIGHT": (216, "above"), "224": (224, "above"),
         "X": (321, "beside"), "Y": (217, "above")}
PAST = re.compile(r"(?:(?<=if \()|(?<=clip = )|(?<=reject = ))((?:\([us]16\))?\w+->[\w.\[\]]+(?: >> 16)?) (>=?) "
                  r"(?:FUNC_\w+_SCREEN_|EFFECT_LIMIT_UNK|EFFECT_EMIT_CLIP_(?=[XY]))?(320|321|216|217|224|WIDTH|HEIGHT|X|Y)\b(?:%s|(?=;))" % FLAG)
BEFORE = re.compile(r"(?<=if \()(\(s16\)out->unk0|out->unk0 >> 16|\w+->unk0\.v[xy]) < 0%s" % FLAG)
CORNER = re.compile(r"(?<=if \()((?:\w+->unk(?:1C|20|24|30)(?:\[0\])?\.|out->)unk(?:0\.v([xy])|([02]))) (<|>=) (\w+->unk\w+)%s" % FLAG)
# What compares with one of these and is none of the above stops the build, unless it is in LEFT with the reason why it stays.
EDGE = r"(?:319|320|321|215|216|217|223|224|225|0x13F|0x140|0x141|0xD7|0xD8|0xD9)"
COMPARED = re.compile(r"(?<![-<>])[<>]=? ?\(?(?:\w+(?:->|\.))*(\w+)\b(?! [+-] port_wide)")
COMPARED_LAST = re.compile(r"\b(\w+)\)? [<>]=? ")  # the same the other way round
LOOP = re.compile(r"(?:^|\(|;)\s*\w+ (?:<|>)=? \w+;")
LEFT = [
    ("", r"\w+->unk4\.v[xy] >= \d+\)", "a corner's place in the copied picture, which is kept inside it"),
    ("", r"next >= \d+\)? (?:\?|\{)|^if \(next >= 216\)", "the last tile of a picture that is copied in tiles"),
    ("effect_038_", r"prim->[xy]\d < (?:320|240)", "only what is past both an edge of the sides and one above or below is left out, or nothing at all"),
    ("effect_066", r"time < 224", "a time"),
    ("bc_object21", r"x > 319", "letters over the battle"),
]
_macros = {}
# The same for the world map, which asks whether a corner is in the picture.
WITHIN = re.compile(r"(\w+\[-\d\]\.v[xy]|\(sxy & 0xFFFF\)|\(sxy >> 16\)) < (320|240)U?\b")
REG_PIN = re.compile(r'(\bregister\b[^;=()]*?)\s*(?:__asm__|asm)\s*\(\s*"[^"]*"\s*\)')
EMPTY_CALL = re.compile(r"(\(\(\w[\w ]*\**\s*\(\*\)\(\)\)\s*\w+\))\(\)")
# A new entry in a list of the battle's tasks, NULL when the list is full.
NEW_TASK = re.compile(r"(?<![\w.>])(\w+)(\s*=\s*(?:\([\w \t*]+\)\s*)?)(func_800B2(?:A84|B00|C58)\((?:[^();]|\([^()]*\))*\))(?=;)")
# The first line of a function's definition, with its parameters.
FUNC_DEF = re.compile(r"^\w[\w \t*]*\b\w+\(([^()]*)\)\s*\{", re.M)
ASM = re.compile(r"(?<![\w])(?:__asm__|asm)\b(?:\s+(?:__volatile__|volatile))?\s*\(")
EMPTY_ASM = re.compile(r'(?:__asm__|asm)\b(?:\s+(?:__volatile__|volatile))?\s*\(\s*""\s*[:)]')


def config_lines(path):
    """The entries of a config file: ` | `-separated fields, without `#` comment lines."""
    for n, line in enumerate(open(path, encoding="utf-8"), 1):
        line = line.rstrip("\n")
        if line.strip() and not line.lstrip().startswith("#"):
            yield n, [f.strip() for f in line.split(" | ")]


def patches():
    """The entries of patches.txt as (line, path, old, new, count). A line whose first field is %name defines a
    template, and `path | %name | WORD ...` uses it: $1, $2, ... in the template stand for the words, and $0 for the
    file's name without its extension. A new text of @FILE is what that file next to patches.txt holds."""
    templates = {}
    for n, fields in config_lines(PATCH_FILE):
        if len(fields) == 4 and fields[0].startswith("%"):
            templates[fields[0]] = fields[1:]
        elif len(fields) == 4:
            yield n, fields[0], fields[1], patch_text(fields[2]), fields[3]
        elif len(fields) == 3 and fields[1] in templates:
            words = [os.path.splitext(os.path.basename(fields[0]))[0]] + fields[2].split()
            old, new, count = templates[fields[1]]
            new = patch_text(new)
            used = set(int(d) for d in re.findall(r"\$(\d)", old + new)) | {0}
            if used != set(range(len(words))):
                sys.exit("port/config/patches.txt:%d: %s wants %d words, got %d" % (
                    n, fields[1], max(used), len(words) - 1))
            old, new = (re.sub(r"\$(\d)", lambda m: words[int(m.group(1))], t) for t in (old, new))
            yield n, fields[0], old, new, count
        else:
            sys.exit("port/config/patches.txt:%d: want `path | old | new | count`, or `path | %%template | words`" % n)


def patch_text(text):
    """A patch's new text, read from the file it names when it is @FILE, with the escapes of patches.txt."""
    if not text.startswith("@"):
        return text
    with open(os.path.join(os.path.dirname(PATCH_FILE), text[1:]), encoding="utf-8") as f:
        return f.read().replace("\\", r"\\")


def check_config_paths():
    """Every file the config names must exist, or its entries would silently never apply."""
    missing = []
    for path in (PATCH_FILE, PLAIN_FILE):
        for n, fields in config_lines(path):
            if not fields[0].startswith("%") and not os.path.exists(os.path.join(ROOT, fields[0])):
                missing.append("%s:%d: %s" % (os.path.relpath(path, ROOT), n, fields[0]))
    if missing:
        sys.exit("port config names files that don't exist (moved? renamed?):\n  " + "\n  ".join(missing))


def check_doubled_patches():
    """No two patches replace the same text. When the new text still has the old one in it both would apply, which
    happens when two branches that each have the patch are merged."""
    seen = {}
    for n, path, old, _, _ in patches():
        if seen.setdefault((path, old), n) != n:
            sys.exit("port/config/patches.txt:%d replaces the same text of %s as line %d" % (n, path, seen[path, old]))


def apply_patches(rel, text):
    for n, path, old, new, count in patches():
        if path != rel:
            continue
        old = old.encode().decode("unicode_escape")
        new = new.encode().decode("unicode_escape")
        found = text.count(old)
        if found != int(count):
            sys.exit("%s: port/config/patches.txt:%d expects %s x %r, found %d" % (rel, n, count, old, found))
        text = text.replace(old, new)
    return text


def plain_literals(rel):
    out = set()
    for n, fields in config_lines(PLAIN_FILE):
        if fields[0] == rel:
            out.add(fields[1].upper())
    return out


def blank_comments(text):
    """The text with comments and string literals blanked out, newlines kept, so a match's offset
    in it is the same offset in the original."""
    out = []
    i, n = 0, len(text)
    while i < n:
        if text.startswith("/*", i):
            j = text.find("*/", i + 2)
            j = n if j < 0 else j + 2
            out.append(re.sub(r"[^\n]", " ", text[i:j]))
            i = j
        elif text.startswith("//", i):
            j = text.find("\n", i)
            j = n if j < 0 else j
            out.append(" " * (j - i))
            i = j
        elif text[i] in "\"'":
            q = text[i]
            j = i + 1
            while j < n and text[j] != q and text[j] != "\n":
                j += 2 if text[j] == "\\" else 1
            out.append(q + re.sub(r"[^\n]", " ", text[i + 1:j]) + (q if j < n else ""))
            i = j + 1
        else:
            out.append(text[i])
            i += 1
    return "".join(out)


def substitute(text, pattern, repl):
    """Apply pattern to the comment-free view of text and splice the replacements into text."""
    code = blank_comments(text)
    pieces, last = [], 0
    for m in pattern.finditer(code):
        r = repl(m, code)
        if r is None:
            continue
        pieces.append(text[last:m.start()])
        pieces.append(r)
        last = m.end()
    pieces.append(text[last:])
    return "".join(pieces)


def define_lines(code):
    """Line numbers of macro definitions, continuation lines included. A macro that expands to
    asm fails when the port compiles a use of it, so the definition alone isn't an error."""
    out, cont = set(), False
    for n, line in enumerate(code.split("\n"), 1):
        if cont or line.lstrip().startswith("#define"):
            out.add(n)
            cont = line.rstrip().endswith("\\")
        else:
            cont = False
    return out


def matching_only_lines(code):
    """Line numbers inside the asm branch of a NON_MATCHING guard (`#ifndef NON_MATCHING`, or the
    `#else` of `#ifdef NON_MATCHING`), and in include_asm.h's PS1 branch, which the port never
    compiles."""
    dead, stack = set(), []
    for n, line in enumerate(code.split("\n"), 1):
        t = line.strip().replace(" ", "")
        if t.startswith("#if"):
            if t in ("#ifndefNON_MATCHING", "#if!defined(NON_MATCHING)") or t.startswith("#if!defined(M2CTX)"):
                stack.append("dead")
            elif t in ("#ifdefNON_MATCHING", "#ifdefined(NON_MATCHING)"):
                stack.append("live-nm")
            else:
                stack.append("other")
            continue
        if t.startswith("#else") and stack:
            stack[-1] = {"dead": "live", "live-nm": "dead"}.get(stack[-1], stack[-1])
            continue
        if t.startswith("#endif") and stack:
            stack.pop()
            continue
        if "dead" in stack:
            dead.add(n)
    return dead


def in_psx_ram(code, at):
    """Whether the literal at offset `at` is the address argument of PSX_RAM(type, addr)."""
    depth = 0
    i = at - 1
    while i >= 0 and at - i < 200:
        c = code[i]
        if c == ")":
            depth += 1
        elif c == "(":
            if depth == 0:
                return code[max(0, i - 7):i].endswith("PSX_RAM")
            depth -= 1
        i -= 1
    return False


def enclosing_params(rel, code, at):
    """The names of the parameters of the function whose body holds offset `at`."""
    params = [m.group(1) for m in FUNC_DEF.finditer(code, 0, at)]
    names = re.findall(r"(\w+)\s*(?:,|$)", params[-1].strip()) if params else []
    if not names or names == ["void"]:
        sys.exit("%s:%d: a call that passes on its caller's arguments, in a function that takes none" % (
            rel, code.count("\n", 0, at) + 1))
    return ", ".join(names)


def nullable_task(m, code):
    """The original writes to most new tasks without a look at the pointer. With a full list that is address 0, which the
    PS1 has memory at."""
    rest = code[m.end():]
    end = re.search(r"^}", rest, re.M)
    rest = rest[:end.start()] if end else rest
    v = m.group(1)
    if re.search(r"\b%s\s*[!=]=|(?:\b(?:if|while)\s*\(|&&|\|\|)\s*!?\s*%s\s*(?:\)|&&|\|\|)|\breturn\s+%s\s*;" % (v, v, v), rest):
        return None
    return "%s%sPSX_NZ(%s)" % m.groups()


def macro(name, code):
    """What a macro in the file or the headers stands for."""
    if not _macros:
        for folder, _, names in os.walk(os.path.join(ROOT, "include")):
            for header in names:
                with open(os.path.join(folder, header), encoding="utf-8") as f:
                    _macros.update(re.findall(r"^#define (\w+) (\w+)\s*(?://.*)?$", f.read(), re.M))
    own = re.search(r"^#define %s (\w+)" % name, code, re.M)
    return own.group(1) if own else _macros.get(name, "")


def check_edges(rel, text):
    """Stop at a test for the PS1's edges that isn't moved further out for widescreen."""
    code = blank_comments(text)
    dead = matching_only_lines(code) | define_lines(code)
    limits = set(re.findall(r"(?:->|\.)(\w+) = (?:320|321|216|217|224);", code))
    for m in (*COMPARED.finditer(code), *COMPARED_LAST.finditer(code)):
        name = m.group(1)
        if not (name in limits or name.isupper() or re.fullmatch(EDGE, name)):
            continue
        number, line = code.count("\n", 0, m.end()) + 1, code[code.rfind("\n", 0, m.start()) + 1:code.find("\n", m.end())].strip()
        if name in limits:
            if not re.search(r"unk0(?:\.v[xy])? (?:<|>)=? \w+->%s\)" % name, line):
                continue  # another member of that name
        elif not re.fullmatch(EDGE, macro(name, code) if name.isupper() else name):
            continue
        if number in dead or LOOP.search(line) or any(where in rel and re.search(what, line) for where, what, _ in LEFT):
            continue
        sys.exit("%s:%d: \"%s\" may leave out what widescreen shows past the PS1's edges: teach PAST, BEFORE or CORNER in portify.py this "
                 "form, or add it to LEFT with the reason why it stays" % (rel, number, line))


def portify(rel, text, report):
    text = apply_patches(rel, text)
    text = substitute(text, REG_PIN, lambda m, code: m.group(1))
    text = substitute(text, EMPTY_CALL, lambda m, code: "%s(%s)" % (
        m.group(1), enclosing_params(rel, code, m.start())))

    code = blank_comments(text)
    dead = matching_only_lines(code) | define_lines(code)
    bad = []
    for m in ASM.finditer(code):
        line = code.count("\n", 0, m.start()) + 1
        if line not in dead and not EMPTY_ASM.match(code, m.start()):
            bad.append(line)
    if bad:
        sys.exit("%s: inline asm the port can't build on lines %s (add a patch to port/config/patches.txt "
                 "or a definition to port/include/port_prelude.h)" % (rel, ", ".join(map(str, bad))))

    text = substitute(text, HW_SUM, lambda m, code: "(PSX_HW(%s +%s))" % (m.group(1), m.group(2)))
    text = substitute(text, HW, lambda m, code: "PSX_HW(%s)" % m.group(0))

    text = substitute(text, LINK_BIT, lambda m, code: m.group(0).replace(m.group(1), "PSX_ADDR(%s)" % m.group(1)))

    if rel.startswith("src/effect/"):
        text = substitute(text, EFFECT_START, lambda m, code: "PSX_ADDR(0x%s)" % m.group(1))
    if rel.startswith("src/effect/") or rel == "src/battle/bc_object16.c":
        text = substitute(text, PAST, lambda m, code: "PORT_PAST(%s, %d, port_wide_%s)" % (
            m.group(1), EDGES[m.group(3)][0] - (m.group(2) == ">="), EDGES[m.group(3)][1]))
        text = substitute(text, BEFORE, lambda m, code: "%s < -port_wide_%s" % (
            m.group(1), "above" if m.group(1)[-1] in "y6" else "beside"))
        text = substitute(text, CORNER, lambda m, code: "%s %s %s %s port_wide_%s" % (
            m.group(1), m.group(4), m.group(5), "-" if m.group(4) == "<" else "+",
            "above" if m.group(2) == "y" or m.group(3) == "2" else "beside"))

    if rel.startswith(("src/effect/", "src/battle/")):
        check_edges(rel, text)

    if rel in ("src/world/we_object6.c", "src/world/we_object11.c"):
        text = substitute(text, WITHIN, lambda m, code: "PORT_WITHIN(%s, %s, port_wide_%s)" % (
            m.group(1), m.group(2), "beside" if m.group(2) == "320" else "above"))

    text = substitute(text, NEW_TASK, nullable_task)

    plain = plain_literals(rel)

    def wrap(m, code):
        lit = m.group(0)
        value = int(lit, 16)
        if not 0x80010000 <= value < 0x80200000 or lit.upper() in plain:
            return None
        if code[max(0, m.start() - 9):m.start()].endswith("PSX_ADDR(") or in_psx_ram(code, m.start()):
            return None
        line = code.count("\n", 0, m.start()) + 1
        report.append("%s:%d: %s: %s" % (rel, line, lit, text.splitlines()[line - 1].strip()))
        return "PSX_ADDR(%s)" % lit

    return substitute(text, RAM, wrap)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("src")
    ap.add_argument("out")
    ap.add_argument("--report")
    args = ap.parse_args()

    check_config_paths()
    check_doubled_patches()
    rel = os.path.relpath(os.path.abspath(args.src), ROOT)
    report = []
    text = portify(rel, open(args.src, encoding="utf-8").read(), report)

    os.makedirs(os.path.dirname(os.path.abspath(args.out)), exist_ok=True)
    with open(args.out, "w", encoding="utf-8") as f:
        f.write('#line 1 "%s"\n' % rel + text)
    if args.report:
        with open(args.report, "w", encoding="utf-8") as f:
            f.write("".join(r + "\n" for r in report))


if __name__ == "__main__":
    main()
