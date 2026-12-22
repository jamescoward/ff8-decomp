#!/usr/bin/env python3
"""Print decomp progress as a markdown table for updating the README.

C counts functions whose C matches. NON_MATCHING counts functions that have complete C
behind the NON_MATCHING guard but still build from asm, so they are in ASM as well.
Raw addresses counts the lines of C that use a raw PSX address, which a port has to replace
with a symbol (the same rule as tools/agent/lint.py).
"""

import glob
import os
import re
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "agent"))
from lint import RAW_ADDRESS_RE  # noqa: E402

# Overlay names in display order, with file extensions
MENU_OVERLAYS = [
    "menumain", "menucfg", "menupty", "menusts", "menuabl", "menushop",
    "menuext", "menuitem", "menumgc", "menugf", "menujnc2", "menusav",
    "menucrd", "menututo", "menutmag", "menutips", "menutest",
]


def effect_overlays():
    """The effect overlays the Makefile compiles. The splat config carries all
    343 of them; EFFECTS names the ones with source worth counting. `all` only
    ever arrives on the command line, which is not a README table."""
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    with open(os.path.join(root, "Makefile")) as f:
        match = re.search(r"^EFFECTS \?= (.*)$", f.read(), re.M)
    names = match.group(1).split() if match else []
    return [name for name in names if name != "all"]


def effect_sources(name):
    """The C units an effect overlay links, from its ff8.yaml entry: its own
    files and the library units it shares with the other effects."""
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    with open(os.path.join(root, "config", "ff8.yaml")) as f:
        entry = re.search(r"^- name: " + name + r"\n(.*?)(?=^- name: |\Z)", f.read(), re.M | re.S)
    units = re.findall(r"^\s*- \[0x[0-9A-Fa-f]+, c, ([\w/]+)\]", entry.group(1), re.M) if entry else [name]
    return [f"src/effect/{unit}.c" for unit in units]


EFFECT_OVERLAYS = effect_overlays()
CODE_OVERLAYS = [
    "field_init", "intro", "field",
    "tripletriad", "debug", "battle", "stage_006", "world",
] + EFFECT_OVERLAYS

OVERLAY_EXT = {name: "ovl" for name in MENU_OVERLAYS}
OVERLAY_EXT.update({name: "bin" for name in CODE_OVERLAYS})

# C-source globs per overlay. Mirrors the Makefile's <name>_C_SRCS list.
# Defaults to src/ovl/<name>/*.c; override here when sources live elsewhere.
OVERLAY_SRC_GLOBS = {
    "intro":       ["src/intro.c", "src/intro_assets.c", "src/intro_state.c"],
    "field":       ["src/field/*.c"],
    "battle":      ["src/battle/*.c"],
    "stage_006":   ["src/stage/stage_006.c"],
    "debug":       ["src/debug/*.c"],
    "tripletriad": ["src/tripletriad/*.c"],
    "world":       ["src/world/*.c"],
    **{name: effect_sources(name) for name in EFFECT_OVERLAYS},
    **{name: [f"src/menu/{name}/*.c"] for name in MENU_OVERLAYS},
}


def count_raw_addresses(content):
    """Lines of C, outside comments and INCLUDE_ASM, that use a raw PSX address."""
    code = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), content, flags=re.S)
    return sum(1 for line in code.split("\n")
               if "INCLUDE_ASM" not in line and RAW_ADDRESS_RE.search(line.split("//")[0]))


def count_functions_in_file(filepath):
    """Count C function definitions and INCLUDE_ASM macros in a .c file.

    Returns (c_count, nonmatching_count, asm_count, raw_address_count).
    """
    with open(filepath) as f:
        content = f.read()

    asm_count = content.count("INCLUDE_ASM(")

    lines = content.split("\n")
    c_count = 0
    nonmatching_count = 0
    in_nonmatching = False
    i = 0
    while i < len(lines):
        line = lines[i]
        stripped = line.strip()

        if re.match(r"#\s*ifdef\s+NON_MATCHING\b", stripped):
            in_nonmatching = True
        elif re.match(r"#\s*(else|endif)\b", stripped):
            in_nonmatching = False

        # Skip INCLUDE_ASM lines
        if "INCLUDE_ASM(" in stripped:
            i += 1
            continue

        # Skip lines not at column 0, empty, comments, preprocessor
        if not line or line[0] in " \t#/" or stripped.startswith(("/*", "*")):
            i += 1
            continue

        # Skip type/struct/extern definitions
        if stripped.startswith(("typedef ", "struct ", "enum ", "union ", "extern ")):
            i += 1
            continue

        # Look for function definitions: line has ( and is followed by {
        if "(" in stripped:
            found_brace = "{" in stripped
            found_semi = stripped.endswith(";")
            j = i + 1
            while not found_brace and not found_semi and j < min(i + 10, len(lines)):
                ns = lines[j].strip()
                if "{" in ns:
                    found_brace = True
                if ns.endswith(";") and "{" not in ns:
                    found_semi = True
                j += 1

            if found_brace and not found_semi:
                first_word = stripped.split()[0] if stripped.split() else ""
                if first_word not in (
                    "if", "else", "for", "while", "switch", "do", "return", "{", "}",
                ):
                    if in_nonmatching:
                        nonmatching_count += 1
                    else:
                        c_count += 1

        i += 1

    return c_count, nonmatching_count, asm_count, count_raw_addresses(content)



def main():
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    os.chdir(root)

    rows = []

    # Collect overlay source paths first so we can exclude them from the main count.
    overlay_sources = {}
    for name in MENU_OVERLAYS + CODE_OVERLAYS:
        globs = OVERLAY_SRC_GLOBS.get(name, [f"src/ovl/{name}/*.c"])
        overlay_sources[name] = sorted(
            f for pattern in globs for f in glob.glob(pattern)
        )

    all_overlay_files = {f for files in overlay_sources.values() for f in files}

    def count(files):
        totals = [0, 0, 0, 0]
        for f in files:
            totals = [t + n for t, n in zip(totals, count_functions_in_file(f))]
        return totals

    # Main binary: src/*.c minus anything claimed by an overlay.
    rows.append(("SLUS_008.92", *count(f for f in sorted(glob.glob("src/*.c"))
                                       if f not in all_overlay_files)))

    # Overlays: count from their own source files.
    for name in MENU_OVERLAYS + CODE_OVERLAYS:
        rows.append((f"{name}.{OVERLAY_EXT[name]}", *count(overlay_sources[name])))

    # Print markdown table
    print("| Binary | C | NON_MATCHING | ASM | Total | % Decomped | % In C | Raw addresses |")
    print("|--------|---|--------------|-----|-------|------------|--------|---------------|")

    def pct(n, total):
        return (n / total * 100) if total > 0 else 0

    grand = [0, 0, 0, 0]
    for name, c, nm, asm, raw in rows:
        total = c + asm
        print(f"| `{name}` | {c} | {nm} | {asm} | {total} | {pct(c, total):.1f}% | "
              f"{pct(c + nm, total):.1f}% | {raw} |")
        grand = [g + n for g, n in zip(grand, (c, nm, asm, raw))]

    c, nm, asm, raw = grand
    total = c + asm
    print(f"| **Total** | **{c}** | **{nm}** | **{asm}** | **{total}** | "
          f"**{pct(c, total):.1f}%** | **{pct(c + nm, total):.1f}%** | **{raw}** |")


if __name__ == "__main__":
    main()
