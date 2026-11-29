#!/usr/bin/env python3
"""Link the shared effect library (src/effect/lib/*.c) into more effect overlays.

Several effect overlays carry byte-identical copies of the functions in
src/effect/lib/*.c. An overlay uses a library file by listing it as a `c`
subsegment in config/ff8.yaml at the offset where its run of functions starts,
as effect_027 does. This tool finds such runs in an overlay that hasn't been
converted yet and rewrites it to use the library:

  - config/ff8.yaml: the overlay's single `c` subsegment is split around each
    library run, and its `.rodata` is split the same way;
  - src/effect/effect_NNN.c keeps the overlay's own functions up to the first
    run; each later stretch of its own functions moves to
    src/effect/effect_NNN_XXXX.c, named by its offset like effect_022_0D00.c;
  - config/symbols.effect_NNN.txt gets the names the library's C refers to,
    at this overlay's addresses (the same names the converted overlays use);
  - include/effect/params/effect_NNN/effect_params.h gets the emitter and
    particle counts, read from this overlay's own allocators, when a library
    file needs them.

A run counts when every function in it is in the same group as the library's
function (tools/dedup/fingerprint.py), or differs from it only in immediates
(the per-overlay counts). Library files with rodata of their own are left out.

The tool only rewrites files. Check each overlay with
    make split-effect_NNN && make verify-effect_NNN
and undo the overlay's changes when it doesn't match (--files lists them).

Usage:
    python3 tools/dedup/share_lib.py plan [effect_NNN ...]
    python3 tools/dedup/share_lib.py apply effect_NNN
    python3 tools/dedup/share_lib.py files effect_NNN
"""
import argparse
import hashlib
import json
import os
import re
import sys
from collections import defaultdict

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import fingerprint as F  # noqa: E402

YAML = os.path.join(ROOT, "config", "ff8.yaml")
# Where the overlays' original split lives. Converting an overlay and splitting
# it again moves its asm, so plans are made from a copy taken beforehand
# (--asm-root).
ASM_ROOT = ROOT
GROUPS = os.path.join(ROOT, "build", "dedup", "groups.json")
LIB_SRC = os.path.join(ROOT, "src", "effect", "lib")
IMM_RE = re.compile(r"-?0x[0-9A-Fa-f]+|(?<![\w$@])-?\d+\b")
INS_RE = re.compile(r"^\s*/\*\s*[0-9A-F]+\s+([0-9A-F]{8})\s+[0-9A-F]{8}\s*\*/\s*(.*)$")
SYMREF_RE = re.compile(r"(?<![\w.$%])([A-Za-z_][A-Za-z0-9_]*)(?:\s*\+\s*(0x[0-9A-Fa-f]+|\d+))?")
SUB_RE = re.compile(r"^    - \[(0x[0-9A-Fa-f]+), ([.\w]+), ([\w/]+)\]\s*$")
PLACEHOLDER_RE = re.compile(r"^(?:func|D|jtbl)_([0-9A-F]{8})$")
LIB_WITH_RODATA = {"lib/particlestep", "lib/list"}
PARAMS_NAMES = ("EFFECT_EMITTER_COUNT", "EFFECT_PARTICLE_COUNT")


def load_groups():
    with open(GROUPS) as f:
        return json.load(f)


def masked_hash(path, cache={}):
    if path not in cache:
        text = F.parse_function(os.path.join(ASM_ROOT, path))[2]
        cache[path] = hashlib.sha1("\n".join(IMM_RE.sub("N", l) for l in text).encode()).hexdigest()
    return cache[path]


def yaml_blocks():
    with open(YAML) as f:
        text = f.read()
    parts = re.split(r"(?m)^(?=- name: )", text)
    return text, parts


def effect_block(name):
    _, parts = yaml_blocks()
    for i, b in enumerate(parts):
        if re.match(r"- name: %s\n" % re.escape(name), b):
            return parts, i
    return parts, None


def subsegments(block):
    out = []
    for line in block.split("\n"):
        m = SUB_RE.match(line)
        if m:
            out.append((int(m.group(1), 16), m.group(2), m.group(3)))
    return out


def vram_of(block):
    return int(re.search(r"vram: (0x[0-9A-Fa-f]+)", block).group(1), 16)


def lib_includes_params(lib):
    """Does lib/<x>.c pull in effect_params.h, directly or through a lib header?"""
    seen = set()

    def walk(path):
        if path in seen or not os.path.exists(path):
            return False
        seen.add(path)
        with open(path) as f:
            text = f.read()
        if '"effect_params.h"' in text:
            return True
        for inc in re.findall(r'#include "(effect/lib/[\w]+\.h)"', text):
            if walk(os.path.join(ROOT, "include", inc)):
                return True
        return False
    return walk(os.path.join(ROOT, "src", "effect", lib + ".c"))


class Index:
    """Functions per effect in address order, plus the library references."""

    def __init__(self, groups):
        self.gid = {}
        self.funcs = defaultdict(list)
        for grp in groups:
            for m in grp["members"]:
                self.gid[m["asm"]] = grp["id"]
                if m["tier"] == "effects":
                    self.funcs[m["binary"]].append(m)
        for b in self.funcs:
            self.funcs[b].sort(key=lambda m: int(m["addr"], 16))
        # Library file -> {effect: [members in order]} for effects already using it.
        self.libs = defaultdict(dict)
        for b, members in self.funcs.items():
            for m in members:
                mm = re.search(r"/matchings/(lib/[^/]+)/", m["asm"])
                if mm:
                    self.libs[mm.group(1)].setdefault(b, []).append(m)

    def reference(self, lib):
        effects = sorted(self.libs[lib])
        return effects[0], self.libs[lib][effects[0]]

    def runs(self, effect):
        """Library runs found in an effect: (lib, start index, length, exact)."""
        members = self.funcs.get(effect, [])
        found = []
        for lib in sorted(self.libs):
            if effect in self.libs[lib]:
                continue
            _, ref = self.reference(lib)
            n = len(ref)
            ref_g = [self.gid[m["asm"]] for m in ref]
            ref_h = [masked_hash(m["asm"]) for m in ref]
            for i in range(len(members) - n + 1):
                exact = True
                ok = True
                for j in range(n):
                    m = members[i + j]
                    if self.gid[m["asm"]] == ref_g[j]:
                        continue
                    if masked_hash(m["asm"]) == ref_h[j]:
                        exact = False
                        continue
                    ok = False
                    break
                if ok:
                    found.append((lib, i, n, exact))
        # Drop overlapping runs, keeping the longer one.
        found.sort(key=lambda r: (-r[2], r[1]))
        taken = set()
        keep = []
        for r in found:
            span = set(range(r[1], r[1] + r[2]))
            if span & taken:
                continue
            taken |= span
            keep.append(r)
        keep.sort(key=lambda r: r[1])
        return keep


def asm_symbols(path):
    """Symbol references of a function's text, in order: (name, offset)."""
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
                for name, off in SYMREF_RE.findall(tok):
                    if name in ("hi", "lo"):
                        continue
                    out.append((name, int(off, 0) if off else 0))
    return out


def rodata_labels(path):
    """Addresses of the rodata symbols migrated into a function's .s file."""
    out = []
    section = ".text"
    with open(os.path.join(ASM_ROOT, path)) as f:
        for line in f:
            s = line.strip()
            if s.startswith(".section"):
                section = s.split()[1]
                continue
            if section.startswith(".rodata") or section.startswith(".late_rodata"):
                m = re.match(r"(?:dlabel|glabel|jlabel)\s+(\S+)", s)
                if m:
                    pm = PLACEHOLDER_RE.match(m.group(1))
                    if pm:
                        out.append(int(pm.group(1), 16))
                    else:
                        out.append(m.group(1))
    return out


def read_symbols(path):
    names = {}
    if os.path.exists(path):
        with open(path) as f:
            for line in f:
                m = re.match(r"\s*(\w+)\s*=\s*(0x[0-9A-Fa-f]+)\s*;(.*)$", line)
                if m:
                    names[m.group(1)] = (int(m.group(2), 16), m.group(3).strip())
    return names


def global_names():
    names = set()
    for fn in ("symbols.main.txt", "symbols.main.private.txt", "symbols.battle.txt"):
        names |= set(read_symbols(os.path.join(ROOT, "config", fn)))
    return names


class Plan:
    def __init__(self, effect, reason=None):
        self.effect = effect
        self.reason = reason
        self.runs = []
        self.symbols = {}
        self.params = None
        self.pieces = []
        self.dropped = []


def make_plan(idx, effect):
    parts, bi = effect_block(effect)
    if bi is None:
        return Plan(effect, "not in ff8.yaml")
    block = parts[bi]
    subs = subsegments(block)
    shape = [(t, n) for _, t, n in subs]
    if shape not in ([("c", effect), (".rodata", effect), ("bin", effect)], [("c", effect), ("bin", effect)]):
        return Plan(effect, "config is not a single C file")
    plan = Plan(effect)
    vram = vram_of(block)
    members = idx.funcs.get(effect, [])
    runs = [r for r in idx.runs(effect) if r[0] not in LIB_WITH_RODATA]
    if not runs:
        return Plan(effect, "no library run")

    # Counts for effect_params.h, from this effect's own allocators.
    counts = {}
    for lib, name in (("lib/emitteralloc", "EFFECT_EMITTER_COUNT"), ("lib/particlealloc", "EFFECT_PARTICLE_COUNT")):
        _, ref = idx.reference(lib)
        h = masked_hash(ref[0]["asm"])
        for m in members:
            if masked_hash(m["asm"]) == h:
                text = F.parse_function(os.path.join(ASM_ROOT, m["asm"]))[2]
                for line in text:
                    mm = re.match(r"slti \$v0,\$s0,(0x[0-9A-Fa-f]+|\d+)$", line)
                    if mm:
                        counts[name] = int(mm.group(1), 0)
                        break
                break
    if any(lib_includes_params(r[0]) for r in runs):
        if all(n in counts for n in PARAMS_NAMES):
            plan.params = counts
        else:
            runs = [r for r in runs if not lib_includes_params(r[0])]
            if not runs:
                return Plan(effect, "library runs need counts this overlay doesn't show")
    plan.runs = runs

    # Names the library C refers to, mapped to this overlay's addresses. A
    # library file whose names would clash with what the overlay already has,
    # or with an earlier library file, is left out.
    taken = global_names()
    own = read_symbols(os.path.join(ROOT, "config", "symbols.%s.txt" % effect))
    symbols = {}
    kept = []
    for run in runs:
        lib, i, n, _ = run
        ref_effect, ref = idx.reference(lib)
        ref_syms = read_symbols(os.path.join(ROOT, "config", "symbols.%s.txt" % ref_effect))
        mine = {}
        problem = None
        for j in range(n):
            tgt = members[i + j]
            refm = ref[j]
            mine[refm["name"]] = (int(tgt["addr"], 16), ref_syms.get(refm["name"], (0, "// type:func"))[1])
            a = asm_symbols(refm["asm"])
            b = asm_symbols(tgt["asm"])
            if len(a) != len(b):
                problem = "symbol references differ in %s" % refm["name"]
                break
            for (rn, ro), (tn, to) in zip(a, b):
                if rn == tn or rn in taken:
                    continue
                pm = PLACEHOLDER_RE.match(tn)
                if not pm:
                    problem = "%s maps to %s, which already has a name" % (rn, tn)
                    break
                addr = int(pm.group(1), 16) + to - ro
                if mine.get(rn, (addr,))[0] != addr:
                    problem = "%s maps to two addresses" % rn
                    break
                mine[rn] = (addr, ref_syms.get(rn, (0, ""))[1])
            if problem:
                break
        if not problem:
            for name, (addr, _) in mine.items():
                if symbols.get(name, (addr,))[0] != addr:
                    problem = "%s maps to two addresses" % name
                for other, (oaddr, _) in symbols.items():
                    if oaddr == addr and other != name:
                        problem = "0x%08X would get two names" % addr
                for oname, (oaddr, _) in own.items():
                    if (oaddr == addr) != (oname == name):
                        problem = "clashes with %s" % oname
        if problem:
            plan.dropped.append((lib, problem))
            continue
        symbols.update(mine)
        kept.append(run)
    runs = kept
    plan.runs = runs
    if not runs:
        return Plan(effect, "every library run clashes: " + "; ".join(p for _, p in plan.dropped))
    plan.symbols = symbols

    # Pieces: the overlay's own stretches of functions between the runs.
    in_run = {}
    for lib, i, n, _ in runs:
        for j in range(i, i + n):
            in_run[j] = lib
    pieces = []
    k = 0
    while k < len(members):
        if k in in_run:
            lib = in_run[k]
            pieces.append(("lib", lib, int(members[k]["addr"], 16) - vram, [members[k]]))
            k += 1
            while k in in_run and in_run[k] == lib and members[k - 1] is not None:
                pieces[-1][3].append(members[k])
                k += 1
            continue
        start = k
        while k < len(members) and k not in in_run:
            k += 1
        pieces.append(("own", None, int(members[start]["addr"], 16) - vram, members[start:k]))
    first_own = True
    named = []
    for kind, lib, off, ms in pieces:
        if kind == "lib":
            named.append((kind, lib, off, ms))
        else:
            name = effect if first_own else "%s_%04X" % (effect, off)
            first_own = False
            named.append((kind, name, off, ms))
    plan.pieces = named

    # Rodata: each own piece takes the rodata its functions own, in order.
    ro = [s for s in subs if s[1] == ".rodata"]
    plan.rodata = []
    if ro:
        ro_start = ro[0][0]
        ro_end = [s for s in subs if s[1] == "bin"][0][0]
        owner = {}
        for p, (kind, name, off, ms) in enumerate(named):
            for m in ms:
                for lab in rodata_labels(m["asm"]):
                    if isinstance(lab, str):
                        return Plan(effect, "rodata label %s is named" % lab)
                    if kind == "lib":
                        return Plan(effect, "library function owns rodata")
                    owner[lab - vram] = p
        if not owner:
            return Plan(effect, "rodata with no owner")
        offs = sorted(owner)
        if offs[0] != ro_start or offs[-1] >= ro_end:
            return Plan(effect, "rodata outside its subsegment")
        last = -1
        for o in offs:
            if owner[o] < last:
                return Plan(effect, "rodata order differs from text order")
            if owner[o] != last:
                plan.rodata.append((o, named[owner[o]][1]))
            last = owner[o]
    return plan


def c_items(path):
    """Split an effect source into its preamble and top-level items."""
    with open(path) as f:
        text = f.read()
    lines = text.split("\n")
    i = 0
    preamble = []
    while i < len(lines):
        l = lines[i]
        if l.startswith("INCLUDE_ASM") or re.match(r"^[A-Za-z_].*\bfunc_[0-9A-F]{8}\s*\(.*\)\s*\{", l):
            break
        preamble.append(l)
        i += 1
    for l in preamble:
        s = l.strip()
        if s and not (s.startswith("#include") or s.startswith("/*") or s.startswith("*")
                      or s.startswith("*/")):
            return None, None
    items = []
    while i < len(lines):
        l = lines[i]
        if not l.strip():
            i += 1
            continue
        m = re.match(r'INCLUDE_ASM\("[^"]+",\s*(func_[0-9A-F]{8})\);', l)
        if m:
            items.append((m.group(1), [l]))
            i += 1
            continue
        m = re.match(r"^[A-Za-z_].*\b(func_[0-9A-F]{8})\s*\(.*\)\s*\{", l)
        if m:
            body = [l]
            depth = l.count("{") - l.count("}")
            i += 1
            while depth > 0 and i < len(lines):
                body.append(lines[i])
                depth += lines[i].count("{") - lines[i].count("}")
                i += 1
            items.append((m.group(1), body))
            continue
        return None, None
    return preamble, items


def apply_plan(plan):
    effect = plan.effect
    src = os.path.join(ROOT, "src", "effect", effect + ".c")
    preamble, items = c_items(src)
    if preamble is None:
        return "source has more than INCLUDE_ASM and plain functions"
    by_name = dict(items)
    # Functions the library calls by name keep that name in this overlay too.
    renamed = {}
    for sym, (addr, _) in plan.symbols.items():
        renamed["func_%08X" % addr] = sym
    used = set()
    written = []
    for kind, name, off, ms in plan.pieces:
        if kind != "own":
            for m in ms:
                used.add(m["name"])
            continue
        body = []
        for m in ms:
            if m["name"] not in by_name:
                return "%s not found in %s" % (m["name"], src)
            used.add(m["name"])
            text = "\n".join(by_name[m["name"]])
            if name != effect:
                text = text.replace("nonmatchings/%s\"" % effect, "nonmatchings/%s\"" % name)
            if m["name"] in renamed:
                text = re.sub(r"\b%s\b" % m["name"], renamed[m["name"]], text)
            body.append(text)
        head = "\n".join(preamble).rstrip("\n")
        if name != effect:
            head = head.replace("@file %s.c" % effect, "@file %s.c" % name)
        written.append((os.path.join(ROOT, "src", "effect", name + ".c"), head + "\n\n" + "\n\n".join(body) + "\n"))
    # A function with C that moves into a later piece but is called from
    # another piece needs its prototype in that piece's header.
    headers = {}
    for kind, name, off, ms in plan.pieces:
        if kind != "own":
            continue
        inside = {m["asm"] for m in ms}
        protos = []
        for m in ms:
            body = by_name.get(m["name"], [""])
            if body[0].startswith("INCLUDE_ASM") or body[0].startswith("static"):
                continue
            fname = renamed.get(m["name"], m["name"])
            use = re.compile(r"\b(jal|\.word)\s+%s\b" % re.escape(m["name"]))
            for dirpath, _, files in os.walk(os.path.join(ASM_ROOT, "asm", "ovl", effect)):
                rels = [os.path.relpath(os.path.join(dirpath, f), ASM_ROOT) for f in files]
                if any(r not in inside and use.search(open(os.path.join(ASM_ROOT, r)).read()) for r in rels):
                    protos.append(re.sub(r"\s*\{\s*$", ";", body[0]).replace(m["name"], fname))
                    break
        if protos:
            headers[name] = protos
    for i, (path, text) in enumerate(written):
        unit = os.path.basename(path)[:-2]
        if unit not in headers:
            continue
        guard = "EFFECT_%s_H" % unit.upper()
        with open(os.path.join(ROOT, "include", "effect", unit + ".h"), "w") as f:
            f.write("#ifndef %s\n#define %s\n\n#include \"common.h\"\n\n%s\n\n#endif /* %s */\n"
                    % (guard, guard, "\n".join(headers[unit]), guard))
        written[i] = (path, text.replace('#include "common.h"\n',
                                         '#include "common.h"\n#include "effect/%s.h"\n' % unit, 1))
    plan.headers = sorted(headers)
    leftover = set(by_name) - used
    if leftover:
        return "functions in the source with no asm: %s" % ", ".join(sorted(leftover))
    for path, text in written:
        with open(path, "w") as f:
            f.write(text)

    # Config.
    parts, bi = effect_block(effect)
    block = parts[bi]
    subs = subsegments(block)
    tail = [s for s in subs if s[1] == "bin"]
    new = []
    for kind, name, off, ms in plan.pieces:
        new.append((off, "c", name))
    for off, name in plan.rodata:
        new.append((off, ".rodata", name))
    new += tail
    lines = block.split("\n")
    first = next(i for i, l in enumerate(lines) if SUB_RE.match(l))
    last = max(i for i, l in enumerate(lines) if SUB_RE.match(l))
    lines[first:last + 1] = ["    - [0x%X, %s, %s]" % s for s in new]
    if not any(l.strip().startswith("section_order:") for l in lines):
        at = next(i for i, l in enumerate(lines) if l.strip().startswith("symbol_addrs_path:"))
        lines.insert(at + 1, "    section_order: [.text, .rodata, .data, .bss]")
    parts[bi] = "\n".join(lines)
    with open(YAML, "w") as f:
        f.write("".join(parts))

    # Symbols, sorted by address.
    sym_path = os.path.join(ROOT, "config", "symbols.%s.txt" % effect)
    entries = {}
    if os.path.exists(sym_path):
        with open(sym_path) as f:
            for line in f:
                m = re.match(r"\s*(\w+)\s*=\s*(0x[0-9A-Fa-f]+)", line)
                if m:
                    entries[m.group(1)] = (int(m.group(2), 16), line.rstrip("\n"))
    for name, (addr, comment) in plan.symbols.items():
        if name not in entries:
            entries[name] = (addr, ("%s = 0x%08X; %s" % (name, addr, comment)).rstrip())
    with open(sym_path, "w") as f:
        for _, line in sorted(entries.values()):
            f.write(line + "\n")

    if plan.params:
        d = os.path.join(ROOT, "include", "effect", "params", effect)
        os.makedirs(d, exist_ok=True)
        with open(os.path.join(d, "effect_params.h"), "w") as f:
            f.write("#ifndef EFFECT_PARAMS_H\n#define EFFECT_PARAMS_H\n\n")
            f.write("#define EFFECT_EMITTER_COUNT 0x%X\n" % plan.params["EFFECT_EMITTER_COUNT"])
            f.write("#define EFFECT_PARTICLE_COUNT 0x%X\n" % plan.params["EFFECT_PARTICLE_COUNT"])
            f.write("\n#endif /* EFFECT_PARAMS_H */\n")
    return None


def files_of(plan):
    out = ["config/ff8.yaml", "config/symbols.%s.txt" % plan.effect, "src/effect/%s.c" % plan.effect]
    for kind, name, off, ms in plan.pieces:
        if kind == "own" and name != plan.effect:
            out.append("src/effect/%s.c" % name)
    if plan.params:
        out.append("include/effect/params/%s/effect_params.h" % plan.effect)
    for kind, name, off, ms in plan.pieces:
        if kind == "own" and name != plan.effect:
            out.append("include/effect/%s.h" % name)
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("cmd", choices=["plan", "apply", "files"])
    ap.add_argument("effects", nargs="*")
    ap.add_argument("--asm-root", default=ROOT,
                    help="directory holding the asm/ tree groups.json was made from")
    args = ap.parse_args()
    global ASM_ROOT
    ASM_ROOT = os.path.abspath(args.asm_root)
    idx = Index(load_groups())
    effects = args.effects or sorted(idx.funcs)
    total = 0
    for e in effects:
        plan = make_plan(idx, e)
        if args.cmd == "files":
            print("\n".join(files_of(plan)))
            continue
        if plan.reason:
            print(json.dumps({"effect": e, "skip": plan.reason}))
            continue
        covered = sum(len(ms) for kind, _, _, ms in plan.pieces if kind == "lib")
        total += covered
        if args.cmd == "apply":
            err = apply_plan(plan)
            print(json.dumps({"effect": e, "applied": err is None, "error": err, "functions": covered}))
        else:
            print(json.dumps({"effect": e, "functions": covered,
                              "libs": [p[1] for p in plan.pieces if p[0] == "lib"],
                              "params": plan.params}))
    if args.cmd == "plan":
        print(json.dumps({"total_functions": total}))


if __name__ == "__main__":
    main()
