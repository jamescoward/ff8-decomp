#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""List what each binary's port object still needs from outside itself.

    link_report.py --nm NM --dir build/port/<target>/bin --out build/port/<target>/missing.txt

Each binary's undefined symbols are looked up in the binary itself, then in the binaries that
stay loaded under it (config/ff8.yaml's symbol_addrs_path order), main last. What is left is
sorted into kinds:

  missing   a game function with no C: INCLUDE_ASM without NON_MATCHING C, or a handwritten
            .s file under src/. These are what the decompilation still owes the port.
  sdk       a Psy-Q SDK function (declared in include/psxsdk/, or in asm under src/psxsdk/),
            or a C library one. PSY-Z supplies these.
  data      a data symbol. The generated linker script places it in psx_ram (task C2).
  toolchain the compiler's runtime (__aeabi_idivmod, ...), which the toolchain links.
  port      the port's own runtime (port_*, psx_*), written in C4.
  other     a function or symbol of a binary that isn't loaded under this one (an overlay call
            that needs a trampoline, task C2), or one nothing names.

missing.txt holds the missing functions, one per line: `<binary> <function> <where>`, where
<where> is the asm folder of its INCLUDE_ASM or the .s file. Each binary is listed once per
function, so a function several binaries call appears under each. The other kinds go to
<out>.<kind>.txt, and the counts are printed.
"""
import argparse
import collections
import os
import re
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "tools", "portability"))
import common  # noqa: E402

INCLUDE_ASM = re.compile(r'INCLUDE_ASM\(\s*"([^"]+)"\s*,\s*(\w+)\s*\)')
ASM_GLOBAL = re.compile(r"^\s*(?:\.globl|glabel)\s+(\w+)", re.M)
SYMBOL_LINE = re.compile(r"^\s*(\w+)\s*=\s*(0x[0-9A-Fa-f]+)\s*;(.*)$")


def nm(tool, path):
    """(defined, undefined) symbol names of an object."""
    out = subprocess.run([tool, path], capture_output=True, text=True, check=True).stdout
    defined, undefined = set(), set()
    for line in out.splitlines():
        parts = line.split()
        if len(parts) == 2 and parts[0] == "U":
            undefined.add(parts[1])
        elif len(parts) == 3 and parts[1] not in "Uw":
            defined.add(parts[2])
    return defined, undefined


def folder_binary(folder):
    parts = folder.split("/")
    return parts[2] if len(parts) > 2 and parts[1] == "ovl" else "main"


def asm_functions():
    """function -> [(asm folder, is_sdk)] for every INCLUDE_ASM, and the .s files' globals. A name
    can be asm in several binaries (the effect overlays' shared functions)."""
    out = collections.defaultdict(list)
    files = subprocess.run(["git", "ls-files", "src/*.c", "src/*.s"], cwd=ROOT, capture_output=True,
                           text=True, check=True).stdout.split()
    for path in files:
        text = open(os.path.join(ROOT, path), errors="replace").read()
        if path.endswith(".s"):
            for name in ASM_GLOBAL.findall(text):
                out[name].append((path, False))
        else:
            for folder, name in INCLUDE_ASM.findall(text):
                out[name].append((folder, common.is_sdk(path)))
    return out


def symbol_types():
    """name -> the type: comment of its symbols file entry ("func", "data", ... or "")."""
    out = {}
    cfg = os.path.join(ROOT, "config")
    for f in sorted(os.listdir(cfg)):
        if not (f.startswith("symbols.") and f.endswith(".txt")):
            continue
        for line in open(os.path.join(cfg, f)):
            m = SYMBOL_LINE.match(line)
            if m:
                t = re.search(r"type:(\w+)", m.group(3))
                out.setdefault(m.group(1), t.group(1) if t else "")
    return out


# The C library functions the game calls, which Psy-Q's libc supplies on the PS1.
LIBC = {"abs", "labs", "memcpy", "memset", "memmove", "memcmp", "strcpy", "strncpy", "strlen", "strcmp",
        "strncmp", "strcat", "rand", "srand", "printf", "sprintf"}


SDK_DECL = re.compile(r"\b(\w+)\s*\(")


def sdk_functions():
    """The function names include/psxsdk/ declares."""
    out = set(LIBC)
    d = os.path.join(ROOT, "include", "psxsdk")
    paths = [os.path.join(r, f) for r, _, fs in os.walk(d) for f in fs]
    for path in paths:
        text = re.sub(r"/\*.*?\*/|//[^\n]*", "", open(path, errors="replace").read(), flags=re.S)
        for line in text.split(";"):
            line = line.strip()
            if line.startswith(("#", "typedef")) or "{" in line:
                continue
            m = SDK_DECL.search(line)
            if m:
                out.add(m.group(1))
    return out


def classify(name, asm, types, sdk):
    if name.startswith("__"):
        return "toolchain"
    if name in sdk:
        return "sdk"
    if name in asm:
        return "sdk" if asm[name][0][1] else "missing"
    if name.startswith(("port_", "psx_")):
        return "port"
    if name.startswith(("D_", "jtbl_")) or types.get(name, "func") != "func" or \
            (name in types and types[name] == "" and not name.startswith("func_")):
        return "data"
    return "other"


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--nm", required=True)
    ap.add_argument("--dir", required=True)
    ap.add_argument("--out", required=True)
    args = ap.parse_args()

    bins = {common.short(n): b for n, b in common.binaries().items()}
    syms = {}
    for f in sorted(os.listdir(args.dir)):
        if f.endswith(".o"):
            syms[f[:-2]] = nm(args.nm, os.path.join(args.dir, f))

    asm = asm_functions()
    types = symbol_types()
    sdk = sdk_functions()
    found = collections.defaultdict(set)
    for name, (defined, undefined) in syms.items():
        chain = [common.short(u) for u in bins[name]["under"]]
        provided = set().union(*(syms[u][0] for u in chain if u in syms))
        for sym in sorted(undefined - provided):
            kind = classify(sym, asm, types, sdk)
            if kind == "missing":
                # the asm of this binary or of one under it, else of whichever binary has it
                where = [f for f, _ in asm[sym] if folder_binary(f) in [name] + chain] or [asm[sym][0][0]]
                found[kind].add("%s %s %s" % (name, sym, where[0]))
            else:
                found[kind].add(sym if kind != "other" else "%s %s" % (name, sym))

    with open(args.out, "w") as f:
        f.write("".join(line + "\n" for line in sorted(found["missing"])))
    for kind in ("sdk", "data", "toolchain", "port", "other"):
        with open("%s.%s.txt" % (args.out, kind), "w") as f:
            f.write("".join(line + "\n" for line in sorted(found[kind])))

    funcs = {line.split()[1] for line in found["missing"]}
    print("%s: %d binaries; missing functions: %d (%d distinct); sdk: %d, data: %d, port: %d, other: %d"
          % (os.path.relpath(args.out, ROOT), len(syms), len(found["missing"]), len(funcs),
             len(found["sdk"]), len(found["data"]), len(found["port"]), len(found["other"])))
    # (toolchain symbols differ between targets and need nothing, so they aren't counted)


if __name__ == "__main__":
    main()
