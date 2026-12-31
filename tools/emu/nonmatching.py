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

With --together, the second run has every function swapped at once, each linked at its own
address from 0x80200000 up, to see how the NON_MATCHING C behaves as a whole. A function that
can't be relinked (it uses its file's own data, say) is left out and listed. The check then
reports each screenshot and RAM dump that differs, with how many pixels or words and where,
and --json writes that down. Nothing in it comes from the game but counts, addresses and
symbol names.

Instead of a SCHEDULE, --scenario, --mark and --frames start the game the way a port scenario
fixture does and capture at the mode's own frames (run.py). --build-only only builds the
replacements and prints the listing, which --listing then reuses for each schedule or fixture.

Usage:
    python3 tools/emu/nonmatching.py SCHEDULE --card emu/card.mcd [FUNC ...]
                                     [--binary NAME] [--out emu/nonmatching]
    python3 tools/emu/nonmatching.py --together [SCHEDULE | --scenario POKES --mark MARK
                                     --frames F,...] --card emu/card.mcd [--names BINARY ...]
                                     [--json FILE] [--build-only | --listing LIST] [FUNC ...]

Without FUNC it checks every function in src/ with a NON_MATCHING definition.
Needs a verified build (the original symbols come from the built ELF) and tools/emu/setup.sh.
"""
import argparse
import concurrent.futures
import filecmp
import functools
import glob
import os
import re
import shutil
import subprocess
import json
import struct
import sys
import zlib

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
HERE = os.path.dirname(os.path.abspath(__file__))
SIG_BYTES = 12
LOAD_ADDR = 0x80700000
# With --together the replacements go one after another from here, up to the end of 8 MB.
TOGETHER_ADDR = 0x80200000
REPLACE_END = 0x80800000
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
"""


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


@functools.lru_cache(maxsize=None)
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


def global_symbols(path, local=False):
    """name -> address of the global symbols nm lists for path, with local ones too if asked."""
    syms = {}
    for line in run([NM, path]).splitlines():
        parts = line.split()
        if len(parts) == 3 and (parts[1] in "ABDGRSTVW" or local and parts[1] in "bdgrst"):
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


@functools.lru_cache(maxsize=None)
def original_symbols(elf, local=False):
    """global_symbols() of a verified binary, which many replacements are linked against."""
    return global_symbols(os.path.join(ROOT, elf), local)


class CantReplace(Exception):
    pass


def link_replacement(name, src, binary, work, load, compiled=None):
    """Compile name's NON_MATCHING C, unless compiled is its object already, and link it at load
    against the original binary's symbols. Returns (blob, FUNC line, end address)."""
    os.makedirs(work, exist_ok=True)
    if compiled:
        # A copy, since the object changes below and other functions of the file need it too.
        obj = shutil.copy(compiled, os.path.join(work, "source.o"))
    else:
        obj = compile_nonmatching(src, binary, work)
    if name not in global_symbols(obj):
        if name not in global_symbols(obj, local=True):
            raise CantReplace("%s has no %s with NON_MATCHING=1" % (src, name))
        # A static function: make it global, so the linker can place it and find it.
        run([OBJCOPY, "--globalize-symbol=" + name, obj])
    refs = local_data_refs(obj, name)
    if refs:
        raise CantReplace("%s uses its file's own data (%s), which a relinked copy can't share"
                          % (name, ", ".join(sorted(set(refs)))))

    # Everything else the object defines is weak, so the original binary's addresses win and
    # the replacement calls and reads the real code and data.
    weak = os.path.join(work, "weaken.txt")
    with open(weak, "w") as f:
        f.writelines(s + "\n" for s in global_symbols(obj) if s != name)
    relinkable = os.path.join(work, "replacement.o")
    run([OBJCOPY, "--weaken-symbols=" + weak, obj, relinkable])

    original_elf = binaries()[binary][1]
    original = dict(original_symbols(original_elf))
    if name not in original:
        original[name] = original_symbols(original_elf, local=True).get(name)
        if original[name] is None:
            raise CantReplace("%s is not in the %s ELF" % (name, binary))
    syms_ld = os.path.join(work, "symbols.ld")
    with open(syms_ld, "w") as f:
        f.writelines("%s = 0x%08X;\n" % (s, a) for s, a in sorted(original.items()) if s != name)
    place_ld = os.path.join(work, "place.ld")
    with open(place_ld, "w") as f:
        f.write(PLACE_LD % load)
    elf = os.path.join(work, "replacement.elf")
    run([LD, "--no-check-sections", "-T", syms_ld, "-T", place_ld, relinkable, "-o", elf])
    blob = os.path.join(work, "replacement.bin")
    run([OBJCOPY, "-O", "binary", elf, blob])

    addr = original[name]
    sig = code_at(original_elf, addr, SIG_BYTES).hex()
    func = "FUNC %08X %s %08X %s\n" % (addr, sig, global_symbols(elf)[name], name)
    return blob, func, load + os.path.getsize(blob)


def build_replacement(name, src, binary, work):
    try:
        blob, func, _ = link_replacement(name, src, binary, work, LOAD_ADDR)
    except CantReplace as e:
        sys.exit(str(e))
    listing = os.path.join(work, "replace.txt")
    with open(listing, "w") as f:
        f.write("BLOB %s %08X\n" % (blob, LOAD_ADDR))
        f.write(func)
    return listing


def compile_once(src, binary, work):
    """The binary src is built into, and its object with NON_MATCHING=1."""
    of = binary_of(src, binary)
    return of, compile_nonmatching(src, of, work)


def build_together(todo, binary, work):
    """One listing that swaps every function in todo at once. Returns (listing, patched
    addresses, {name: why it was left out})."""
    load, lines, patched, left_out = TOGETHER_ADDR, [], [], {}
    # A file with many functions is compiled once, and the files side by side. The links go one after
    # another, because each function's address depends on the size of those before it.
    sources = sorted({src for _, src in todo})
    with concurrent.futures.ThreadPoolExecutor(max_workers=os.cpu_count()) as pool:
        objects = {src: pool.submit(compile_once, src, binary, os.path.join(work, "objects")) for src in sources}
        for done, future in enumerate(concurrent.futures.as_completed(objects.values()), 1):
            if done % 25 == 0 or done == len(sources):
                print("compiled %d of %d files" % (done, len(sources)), flush=True)
    for name, src in todo:
        try:
            of, compiled = objects[src].result()
            # Two overlays can have a function of the same name.
            blob, func, end = link_replacement(name, src, of, os.path.join(work, of, name), load, compiled)
        except (CantReplace, subprocess.CalledProcessError, SystemExit) as e:
            left_out[name] = str(e).strip().splitlines()[-1] if str(e).strip() else "doesn't build"
            continue
        if end > REPLACE_END:
            left_out[name] = "no room left above 0x%08X" % TOGETHER_ADDR
            continue
        lines += ["BLOB %s %08X\n" % (blob, load), func]
        patched.append(int(func.split()[1], 16))
        load = (end + 15) & ~15
    listing = os.path.join(work, "replace.txt")
    with open(listing, "w") as f:
        f.writelines(lines)
    return listing, patched, left_out


def play(schedule, card, out, replace, scenario=None):
    shutil.rmtree(out, ignore_errors=True)
    os.makedirs(out)
    cmd = [sys.executable, os.path.join(HERE, "run.py"), "--card", card, "--out", out, "--replace", replace]
    if scenario:
        cmd += ["--scenario", scenario[0], "--mark", scenario[1], "--frames", scenario[2]]
    else:
        cmd.insert(2, schedule)
    subprocess.run(cmd, cwd=ROOT, check=True)
    return open(os.path.join(out, "run.log"), errors="replace").read()


def outputs(out):
    names = glob.glob(os.path.join(out, "shots", "*.png")) + glob.glob(os.path.join(out, "ram_*.bin"))
    return sorted(os.path.relpath(n, out) for n in names)


def differing_words(plain, replaced, patched):
    """The addresses of the words that differ between two RAM dumps. The two words patched at
    each replaced function's entry don't count, nor do saved return addresses into the
    replacement code."""
    a, b = open(plain, "rb").read(), open(replaced, "rb").read()
    entries = set()
    for addr in patched:
        entries.update((addr & 0x7FFFFF, (addr & 0x7FFFFF) + 4))
    words = []
    for i in range(0, min(len(a), len(b)), 4):
        if a[i:i + 4] == b[i:i + 4] or i in entries:
            continue
        if TOGETHER_ADDR <= int.from_bytes(b[i:i + 4], "little") < REPLACE_END:
            continue
        words.append(0x80000000 + i)
    return words


def ram_differences(plain, replaced, patched):
    return len(differing_words(plain, replaced, [patched]))


def read_png(path):
    """(width, height, rows of RGB bytes) of a PNG as run.py writes them: 8-bit RGB, no filter."""
    data = open(path, "rb").read()
    pos, idat, width, height = 8, b"", 0, 0
    while pos < len(data):
        length, tag = struct.unpack(">I4s", data[pos:pos + 8])
        body = data[pos + 8:pos + 8 + length]
        if tag == b"IHDR":
            width, height = struct.unpack(">II", body[:8])
        elif tag == b"IDAT":
            idat += body
        pos += 12 + length
    raw = zlib.decompress(idat)
    stride = width * 3 + 1
    return width, height, [raw[y * stride + 1:(y + 1) * stride] for y in range(height)]


def pixel_differences(a, b):
    """How many pixels differ between two screenshots, and the box around them."""
    wa, ha, ra = read_png(a)
    wb, hb, rb = read_png(b)
    if (wa, ha) != (wb, hb):
        return {"pixels": wa * ha, "of": wa * ha, "box": None, "size": "%dx%d against %dx%d" % (wa, ha, wb, hb)}
    count, box = 0, None
    for y in range(ha):
        if ra[y] == rb[y]:
            continue
        for x in range(wa):
            if ra[y][x * 3:x * 3 + 3] != rb[y][x * 3:x * 3 + 3]:
                count += 1
                box = [x, y, x, y] if box is None else [min(box[0], x), min(box[1], y),
                                                       max(box[2], x), max(box[3], y)]
    return {"pixels": count, "of": wa * ha, "box": box}


def symbol_table(names):
    """Sorted (address, name) of the global symbols of main and the binaries named, to say
    where a RAM difference is. An overlay's own symbols win over main's."""
    elfs = binaries()
    syms = {}
    for name in ["main"] + [n for n in names if n != "main"]:
        if name in elfs:
            for sym, addr in global_symbols(os.path.join(ROOT, elfs[name][1])).items():
                # Section and segment markers name no variable.
                if "." not in sym and not sym.endswith(("_END", "_START", "_VRAM", "_ROM")):
                    syms[addr] = sym
    return sorted(syms.items())


def name_of(table, addr):
    lo, hi = 0, len(table)
    while lo < hi:
        mid = (lo + hi) // 2
        if table[mid][0] <= addr:
            lo = mid + 1
        else:
            hi = mid
    if lo == 0:
        return "0x%08X" % addr
    base, sym = table[lo - 1]
    if addr - base >= 0x40000:
        return "0x%08X" % addr
    return sym if base == addr else "%s+0x%X" % (sym, addr - base)


def ranges_of(words, table, limit=20):
    """Runs of differing words, those less than 16 bytes apart joined, biggest first."""
    runs = []
    for w in words:
        if runs and w - runs[-1][1] <= 16:
            runs[-1][1] = w + 4
        else:
            runs.append([w, w + 4])
    runs.sort(key=lambda r: r[0] - r[1])
    return len(runs), [{"start": "0x%08X" % s, "end": "0x%08X" % e, "bytes": e - s, "at": name_of(table, s)}
                       for s, e in runs[:limit]]


def together(args, todo):
    out = os.path.abspath(args.out)
    shutil.rmtree(out, ignore_errors=True)
    os.makedirs(out)
    scenario = (args.scenario, args.mark, args.frames) if args.scenario else None
    if args.listing and not args.build_only:
        listing = os.path.abspath(args.listing)
        patched = [int(l.split()[1], 16) for l in open(listing) if l.startswith("FUNC ")]
        left_out = json.load(open(listing + ".left_out.json"))
    else:
        listing, patched, left_out = build_together(todo, args.binary, os.path.join(out, "build"))
        with open(listing + ".left_out.json", "w") as f:
            json.dump(left_out, f)
    for name, why in sorted(left_out.items()):
        print("left out %s: %s" % (name, why))
    if args.build_only:
        print("%d functions to swap: %s" % (len(patched), listing))
        return 0
    empty = os.path.join(out, "empty.txt")
    open(empty, "w").close()
    plain, swapped = os.path.join(out, "original"), os.path.join(out, "together")
    what = args.schedule or args.scenario
    print("playing %s with the original code" % what, flush=True)
    play(args.schedule, args.card, plain, empty, scenario)
    print("playing %s with %d functions swapped" % (what, len(patched)), flush=True)
    log = play(args.schedule, args.card, swapped, listing, scenario)
    calls = dict((m.group(1), int(m.group(2))) for m in re.finditer(r"RAN (\w+) count=(\d+)", log))
    table = symbol_table(args.names)

    result = {"swapped": len(patched), "left_out": left_out,
              "called": sorted(n for n, c in calls.items() if c),
              "shots": [], "ram": []}
    expected, got = outputs(plain), outputs(swapped)
    for n in sorted(set(expected) | set(got)):
        a, b = os.path.join(plain, n), os.path.join(swapped, n)
        frame = re.search(r"(\d+)", os.path.basename(n)).group(1).lstrip("0") or "0"
        if n not in expected or n not in got:
            entry = {"frame": int(frame), "missing": "original" if n not in expected else "together"}
        elif n.startswith("ram_"):
            words = differing_words(a, b, patched)
            count, ranges = ranges_of(words, table)
            entry = {"frame": int(frame), "bytes": 4 * len(words), "ranges": count, "largest": ranges}
        else:
            entry = dict(frame=int(frame), **pixel_differences(a, b))
        (result["ram"] if n.startswith("ram_") else result["shots"]).append(entry)
        if "missing" in entry:
            print("%s: only in the %s run" % (n, "together" if entry["missing"] == "original" else "original"))
        elif "bytes" in entry:
            print("%s: %d bytes differ in %d ranges" % (n, entry["bytes"], entry["ranges"]))
        else:
            print("%s: %d of %d pixels differ" % (n, entry["pixels"], entry["of"]))
    print("%d functions swapped, %d of them called, %d left out"
          % (len(patched), len(result["called"]), len(left_out)))
    if args.json:
        with open(args.json, "w") as f:
            json.dump(result, f, indent=1)
    return 0


def main():
    p = argparse.ArgumentParser()
    p.add_argument("schedule", nargs="?")
    p.add_argument("--card", required=True)
    p.add_argument("funcs", nargs="*")
    p.add_argument("--binary")
    p.add_argument("--out", default=os.path.join(ROOT, "emu", "nonmatching"))
    p.add_argument("--together", action="store_true")
    p.add_argument("--scenario")
    p.add_argument("--mark")
    p.add_argument("--frames")
    p.add_argument("--names", nargs="*", default=[])
    p.add_argument("--json")
    p.add_argument("--build-only", action="store_true")
    p.add_argument("--listing")
    args = p.parse_args()
    if args.scenario:
        if not (args.together and args.mark and args.frames):
            sys.exit("--scenario needs --together, --mark and --frames")
        if args.schedule:
            args.funcs.insert(0, args.schedule)
            args.schedule = None
    elif not args.schedule and not args.build_only:
        sys.exit("give a SCHEDULE or --scenario")

    if args.funcs:
        todo = [(name, source_of(name)) for name in args.funcs]
    else:
        todo = nonmatching_functions()
    if not todo:
        sys.exit("no NON_MATCHING functions in src/")
    if args.build_only or args.listing:
        if not args.together:
            sys.exit("--build-only and --listing go with --together")
    if args.together:
        return together(args, todo)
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
