#!/usr/bin/env python3
"""Check that NON_MATCHING C behaves like the original code, by playing a schedule twice.

The first run is the original game. In the second, calls to one function go to its
NON_MATCHING C instead, compiled and linked against the original binary's symbols and
loaded at 0x80700000 (replace.lua). Both runs use the interpreter and 8 MB of RAM, so they
differ only in that function.

A screenshot that differs fails the check, and so does a function the schedule never calls,
since that proves nothing. RAM dumps are compared too, but only reported: code that isn't
byte for byte the original takes a different number of cycles, and a few timing counters
always end up different even when the behaviour is the same.

Usage:
    python3 tools/emu/nonmatching.py SCHEDULE --card emu/card.mcd [FUNC ...]
                                     [--binary NAME] [--out emu/nonmatching]

Without FUNC it checks every function in src/ with a NON_MATCHING definition.
Needs a verified build (the original symbols come from the built ELF) and tools/emu/setup.sh.
"""
import argparse
import filecmp
import glob
import os
import re
import shutil
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
HERE = os.path.dirname(os.path.abspath(__file__))
SIG_BYTES = 12
LOAD_ADDR = 0x80700000
NM = "mipsel-linux-gnu-nm"
LD = "mipsel-linux-gnu-ld"
OBJCOPY = "mipsel-linux-gnu-objcopy"
READELF = "mipsel-linux-gnu-readelf"

INCLUDE_ASM_RE = re.compile(r'INCLUDE_ASM\(\s*"([^"]+)"\s*,\s*(\w+)\s*\)')
DEFINITION_RE = re.compile(r"^[A-Za-z_][\w\s\*]*?\b(\w+)\s*\([^;]*\)\s*\{\s*$")

PLACE_LD = """SECTIONS {
    . = 0x%08X;
    .text : { *(.text*) }
    .rodata : { *(.rodata*) }
    .data : { *(.data*) *(.sdata*) }
    .bss : { *(.sbss*) *(.bss*) *(COMMON) }
    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.pdr) *(.comment) *(.mdebug*) *(.gnu.attributes) }
}
""" % LOAD_ADDR


def run(cmd, **kw):
    return subprocess.run(cmd, cwd=ROOT, check=True, capture_output=True, text=True, **kw).stdout


def nonmatching_functions():
    """(name, source) for every function defined inside an #ifdef NON_MATCHING block."""
    found = []
    for path in sorted(glob.glob(os.path.join(ROOT, "src", "**", "*.c"), recursive=True)):
        inside = False
        for line in open(path, errors="replace"):
            if re.match(r"\s*#\s*ifdef\s+NON_MATCHING\b", line):
                inside = True
            elif re.match(r"\s*#\s*(else|endif)\b", line):
                inside = False
            elif inside:
                m = DEFINITION_RE.match(line)
                if m:
                    found.append((m.group(1), os.path.relpath(path, ROOT)))
    return found


def source_of(name):
    for path in glob.glob(os.path.join(ROOT, "src", "**", "*.c"), recursive=True):
        text = open(path, errors="replace").read()
        if any(m.group(2) == name for m in INCLUDE_ASM_RE.finditer(text)) or re.search(
                r"^[A-Za-z_][^;\n]*\b%s\s*\([^;]*\)\s*\{" % re.escape(name), text, re.M):
            return os.path.relpath(path, ROOT)
    sys.exit("no source in src/ for %s" % name)


def binaries():
    """name -> (object directory, ELF) for every binary, from splat's binary map."""
    text = open(os.path.join(ROOT, "build", "splat", "binaries.mk")).read()
    dirs = dict(re.findall(r"^(\S+)_DIR := (\S+)$", text, re.M))
    elfs = dict(re.findall(r"^(\S+)_ELF := (\S+)$", text, re.M))
    return {name: (dirs[name], elfs[name]) for name in dirs if name in elfs}


def binary_of(src, wanted):
    obj = src[:-2] + ".o"
    hits = [name for name, (d, _) in binaries().items()
            if os.path.exists(os.path.join(ROOT, d, obj))]
    if wanted:
        if wanted not in hits:
            sys.exit("%s is not built into %s" % (src, wanted))
        return wanted
    if len(hits) != 1:
        sys.exit("%s is built into %s; choose one with --binary" % (src, ", ".join(hits) or "nothing"))
    return hits[0]


def compile_nonmatching(src, binary, work):
    """Build src with NON_MATCHING=1 into work/, using the Makefile's own recipe."""
    obj = os.path.join(binaries()[binary][0], src[:-2] + ".o")
    recipe = run(["make", "-s", "-n", "-W", src, "NON_MATCHING=1", obj])
    recipe = re.sub(r"(?<![\w/.-])build/", work + "/build/", recipe)
    subprocess.run(["bash", "-e", "-c", recipe], cwd=ROOT, check=True)
    return os.path.join(work, obj)


def global_symbols(path):
    """name -> address of the global symbols nm lists for path."""
    syms = {}
    for line in run([NM, path]).splitlines():
        parts = line.split()
        if len(parts) == 3 and parts[1] in "ABDGRSTVW":
            syms[parts[2]] = int(parts[0], 16)
    return syms


def local_data_refs(obj, name):
    """Relocations in name's code that point at the object's own writable data. The copy
    linked here would have its own copy of that data, so the check would not be fair."""
    syms = run([READELF, "-sW", obj])
    m = re.search(r"^\s*\d+:\s+([0-9a-f]+)\s+(\d+)\s+FUNC\s+\w+\s+\w+\s+\S+\s+%s$" % re.escape(name),
                  syms, re.M)
    if not m:
        return []
    start, size = int(m.group(1), 16), int(m.group(2))
    refs, section = [], None
    for line in run([READELF, "-rW", obj]).splitlines():
        h = re.match(r"Relocation section '\.rel(\.\S+)'", line)
        if h:
            section = h.group(1)
            continue
        r = re.match(r"\s*([0-9a-f]+)\s+[0-9a-f]+\s+\S+\s+[0-9a-f]+\s+(\.s?data|\.s?bss)\b", line)
        if r and section == ".text" and start <= int(r.group(1), 16) < start + size:
            refs.append(r.group(2))
    return refs


def code_at(elf, addr, size):
    """The bytes at addr in a linked ELF. The verified build is byte for byte the original."""
    for line in run([READELF, "-SW", elf]).splitlines():
        m = re.match(r"\s*\[\s*\d+\]\s+\S+\s+PROGBITS\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)", line)
        if m:
            start, off, length = (int(g, 16) for g in m.groups())
            if start <= addr < start + length:
                with open(os.path.join(ROOT, elf), "rb") as f:
                    f.seek(off + addr - start)
                    return f.read(size)
    sys.exit("no code at %08X in %s" % (addr, elf))


def build_replacement(name, src, binary, work):
    os.makedirs(work, exist_ok=True)
    obj = compile_nonmatching(src, binary, work)
    if name not in global_symbols(obj):
        sys.exit("%s has no global %s with NON_MATCHING=1" % (src, name))
    refs = local_data_refs(obj, name)
    if refs:
        sys.exit("%s uses its file's own data (%s), which a relinked copy can't share"
                 % (name, ", ".join(sorted(set(refs)))))

    # Everything else the object defines is weak, so the original binary's addresses win and
    # the replacement calls and reads the real code and data.
    weak = os.path.join(work, "weaken.txt")
    with open(weak, "w") as f:
        f.writelines(s + "\n" for s in global_symbols(obj) if s != name)
    relinkable = os.path.join(work, "replacement.o")
    run([OBJCOPY, "--weaken-symbols=" + weak, obj, relinkable])

    original_elf = binaries()[binary][1]
    original = global_symbols(os.path.join(ROOT, original_elf))
    if name not in original:
        sys.exit("%s is not in the %s ELF" % (name, binary))
    syms_ld = os.path.join(work, "symbols.ld")
    with open(syms_ld, "w") as f:
        f.writelines("%s = 0x%08X;\n" % (s, a) for s, a in sorted(original.items()) if s != name)
    place_ld = os.path.join(work, "place.ld")
    with open(place_ld, "w") as f:
        f.write(PLACE_LD)
    elf = os.path.join(work, "replacement.elf")
    run([LD, "--no-check-sections", "-T", syms_ld, "-T", place_ld, relinkable, "-o", elf])
    blob = os.path.join(work, "replacement.bin")
    run([OBJCOPY, "-O", "binary", elf, blob])

    addr = original[name]
    sig = code_at(original_elf, addr, SIG_BYTES).hex()
    listing = os.path.join(work, "replace.txt")
    with open(listing, "w") as f:
        f.write("BLOB %s %08X\n" % (blob, LOAD_ADDR))
        f.write("FUNC %08X %s %08X %s\n" % (addr, sig, global_symbols(elf)[name], name))
    return listing


def play(schedule, card, out, replace):
    shutil.rmtree(out, ignore_errors=True)
    os.makedirs(out)
    subprocess.run([sys.executable, os.path.join(HERE, "run.py"), schedule, "--card", card,
                    "--out", out, "--replace", replace], cwd=ROOT, check=True)
    return open(os.path.join(out, "run.log"), errors="replace").read()


def outputs(out):
    names = glob.glob(os.path.join(out, "shots", "*.png")) + glob.glob(os.path.join(out, "ram_*.bin"))
    return sorted(os.path.relpath(n, out) for n in names)


def ram_differences(plain, replaced, patched):
    """The words that differ between two RAM dumps. The two words patched at the function's
    entry don't count, nor do saved return addresses into the replacement code."""
    a, b = open(plain, "rb").read(), open(replaced, "rb").read()
    entry = patched & 0x7FFFFF
    count = 0
    for i in range(0, min(len(a), len(b)), 4):
        if a[i:i + 4] == b[i:i + 4] or i in (entry, entry + 4):
            continue
        if LOAD_ADDR <= int.from_bytes(b[i:i + 4], "little") < LOAD_ADDR + 0x100000:
            continue
        count += 1
    return count


def main():
    p = argparse.ArgumentParser()
    p.add_argument("schedule")
    p.add_argument("--card", required=True)
    p.add_argument("funcs", nargs="*")
    p.add_argument("--binary")
    p.add_argument("--out", default=os.path.join(ROOT, "emu", "nonmatching"))
    args = p.parse_args()

    if args.funcs:
        todo = [(name, source_of(name)) for name in args.funcs]
    else:
        todo = nonmatching_functions()
    if not todo:
        sys.exit("no NON_MATCHING functions in src/")
    out = os.path.abspath(args.out)
    os.makedirs(out, exist_ok=True)

    empty = os.path.join(out, "empty.txt")
    open(empty, "w").close()
    plain = os.path.join(out, "original")
    print("playing %s with the original code" % args.schedule, flush=True)
    play(args.schedule, args.card, plain, empty)
    expected = outputs(plain)
    shots = [n for n in expected if not n.startswith("ram_")]
    if not shots:
        sys.exit("the schedule takes no screenshots, so there is nothing to compare")

    failed = 0
    for name, src in todo:
        work = os.path.join(out, name)
        listing = build_replacement(name, src, binary_of(src, args.binary), os.path.join(work, "build"))
        print("playing %s with %s from %s" % (args.schedule, name, src), flush=True)
        log = play(args.schedule, args.card, os.path.join(work, "run"), listing)
        m = re.search(r"RAN %s count=(\d+)" % re.escape(name), log)
        calls = int(m.group(1)) if m else 0
        got = outputs(os.path.join(work, "run"))
        patched = int(open(listing).read().split("FUNC ")[1].split()[0], 16)
        differ, ram = [], []
        for n in expected:
            a, b = os.path.join(plain, n), os.path.join(work, "run", n)
            if n not in got:
                differ.append(n)
            elif n.startswith("ram_"):
                ram.append("%s %d words" % (n, ram_differences(a, b, patched)))
            elif not filecmp.cmp(a, b, shallow=False):
                differ.append(n)
        if calls == 0:
            print("%s: FAIL, the schedule never calls it" % name)
            failed += 1
        elif differ:
            print("%s: FAIL, %d calls, %d of %d screenshots differ, first %s (see %s)"
                  % (name, calls, len(differ), len(shots), differ[0], os.path.join(work, "run")))
            failed += 1
        else:
            print("%s: same, %d calls, %d screenshots" % (name, calls, len(shots)))
        if ram:
            print("    RAM differences: " + ", ".join(ram))
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
