#!/usr/bin/env python3
"""Link the shared effect library (src/effect/lib/*.c) into more effect overlays.

Several effect overlays carry byte-identical copies of the functions in
src/effect/lib/*.c. An overlay uses a library file by listing it as a `c`
subsegment in config/ff8.yaml at the offset where its run of functions starts,
as effect_027 does. This tool finds such runs in an overlay, whether its
config is one C file or already split, and rewrites it to use the library:

  - config/ff8.yaml: the C file that holds a run is split around it. Its
    `.rodata` is split the same way, and a library file with a jump table
    gets a `.rodata` subsegment of its own, cut out of the bin after the code
    when the overlay's config has no rodata there yet;
  - the overlay's own functions before the run stay in their file; each later
    stretch moves to src/effect/effect_NNN_XXXX.c, named by its offset like
    effect_022_0D00.c. Prototypes in the file's header follow their functions;
  - config/symbols.effect_NNN.txt gets the names the library's C refers to,
    at this overlay's addresses (the same names the converted overlays use),
    and the overlay's own C and headers switch to those names;
  - include/effect/params/effect_NNN/effect_params.h gets what the library
    file reads from it: the emitter and particle counts, read from this
    overlay's own allocators, and any other value from the overlay whose form
    of the file this one matches.

A run counts when every function in it is in the same group as the library's
function (tools/dedup/fingerprint.py), or has the same code once immediates
are taken out. A library file may compile to different code in different
overlays, from their effect_params.h. Every form found among the overlays
that already link the file is tried. --run LIB@ADDRESS makes the first overlay
of a new form: it takes the functions from ADDRESS on as that library file
without comparing them, and leaves what its effect_params.h already says.

`plan` lists what would change. `apply` rewrites the files and nothing else.
`convert` applies, then runs `make split-effect_NNN && make verify-effect_NNN`
and undoes the overlay's changes when it doesn't match or gains a compiler
warning. It tries all of an overlay's library files at once, then one at a
time. Converting an overlay moves its asm, so plan from a copy of asm/ taken
when groups.json was made (--asm-root).

Usage:
    python3 tools/dedup/share_lib.py plan [--asm-root DIR] [effect_NNN ...]
    python3 tools/dedup/share_lib.py apply [--asm-root DIR] effect_NNN
    python3 tools/dedup/share_lib.py convert [--asm-root DIR] [--run LIB@ADDRESS] [effect_NNN ...]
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
import propagate as P  # noqa: E402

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
SUB_RE = re.compile(r"^    - \[(0x[0-9A-Fa-f]+), ([.\w]+)(?:, ([\w/]+))?\]\s*$")
PLACEHOLDER_RE = re.compile(r"^(?:func|D|jtbl)_([0-9A-F]{8})$")
# The lowest address an effect overlay is loaded at.
EFFECT_VRAM = 0x80190000
PARAMS_NAMES = ("EFFECT_EMITTER_COUNT", "EFFECT_PARTICLE_COUNT")


def load_groups():
    with open(GROUPS) as f:
        return json.load(f)


def masked_hash(path, cache={}):
    """A function's code with immediates taken out. Its jump tables are left
    out too: a copy only shows them where its overlay's config has rodata."""
    if path not in cache:
        text = [l for l in F.parse_function(os.path.join(ASM_ROOT, path))[2] if not l.startswith("JTBL[")]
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
                mm = re.search(r"/(?:non)?matchings/(lib/[^/]+)/", m["asm"])
                if mm:
                    self.libs[mm.group(1)].setdefault(b, []).append(m)

    def references(self, lib):
        """One overlay per form of a library file: (effect, members).

        A library file can compile to different code in different overlays,
        from what their effect_params.h says, or to the same code with another
        global in it. Each form found among the overlays that already link the
        file can be matched against.
        """
        out = []
        seen = set()
        for effect in sorted(self.libs[lib]):
            members = self.libs[lib][effect]
            params = params_defines(effect)
            form = (tuple(masked_hash(m["asm"]) for m in members),
                    tuple(params.get(n, "0") for n in sorted(lib_params(lib)) if n not in PARAMS_NAMES))
            if form not in seen:
                seen.add(form)
                out.append((effect, members))
        return out

    def reference(self, lib):
        return self.references(lib)[0]

    def runs(self, effect, units=None, used=(), forced=()):
        """Library runs found in an effect: (lib, start index, length, exact,
        reference effect).

        units gives each function's source unit; a run has to sit inside one
        of the overlay's own units. Library files in used are already linked.
        forced lists (lib, address) runs to take without comparing the code,
        for the first overlay to use a new form of a library file.
        """
        members = self.funcs.get(effect, [])
        found = []
        for lib, addr in forced:
            ref_effect, ref = self.reference(lib)
            starts = [i for i, m in enumerate(members) if int(m["addr"], 16) == addr]
            if starts and lib not in used:
                found.append((lib, starts[0], len(ref), False, ref_effect))
        for lib in sorted(self.libs):
            if lib in used or (units is None and effect in self.libs[lib]) or lib in [f[0] for f in forced]:
                continue
            for ref_effect, ref in self.references(lib):
                n = len(ref)
                ref_g = [self.gid[m["asm"]] for m in ref]
                ref_h = [masked_hash(m["asm"]) for m in ref]
                for i in range(len(members) - n + 1):
                    if units is not None and (units[i].startswith("lib/") or len(set(units[i:i + n])) != 1):
                        continue
                    exact = True
                    ok = True
                    for j in range(n):
                        m = members[i + j]
                        if self.gid[m["asm"]] == ref_g[j]:
                            exact = exact and resident_globals(m["asm"]) == resident_globals(ref[j]["asm"])
                            continue
                        if masked_hash(m["asm"]) == ref_h[j]:
                            exact = False
                            continue
                        ok = False
                        break
                    if ok:
                        found.append((lib, i, n, exact, ref_effect))
        # Drop overlapping runs, keeping the longer one, and a second run of
        # the same library file: one object can be linked only once.
        found.sort(key=lambda r: (-r[2], r[1], not r[3]))
        taken = set()
        libs = set()
        keep = []
        for r in found:
            span = set(range(r[1], r[1] + r[2]))
            if span & taken or r[0] in libs:
                continue
            taken |= span
            libs.add(r[0])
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


def resident_globals(path, cache={}):
    """The globals below the effect overlays that a function refers to, in order.
    Two forms of a library file can differ only in these."""
    if path not in cache:
        placeholders = [PLACEHOLDER_RE.match(name) for name, _ in asm_symbols(path)]
        cache[path] = [m.group(0) for m in placeholders if m and int(m.group(1), 16) < EFFECT_VRAM]
    return cache[path]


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


def rodata_words(path):
    """Size in bytes of the rodata migrated into a function's .s file, or None
    when it holds anything but words."""
    size = 0
    section = ".text"
    with open(os.path.join(ASM_ROOT, path)) as f:
        for line in f:
            s = line.strip()
            if s.startswith(".section"):
                section = s.split()[1]
                continue
            if not (section.startswith(".rodata") or section.startswith(".late_rodata")):
                continue
            m = INS_RE.match(line)
            if m:
                if not m.group(2).strip().startswith(".word"):
                    return None
                size += 4
    return size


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


def unit_users(cache={}):
    """Source unit -> the overlays whose config builds it."""
    if not cache:
        _, parts = yaml_blocks()
        for b in parts:
            m = re.match(r"- name: (\S+)\n", b)
            if not m:
                continue
            for _, t, n in subsegments(b):
                if t == "c":
                    cache.setdefault(n, set()).add(m.group(1))
    return cache


def params_defines(effect):
    """The #defines of an overlay's effect_params.h, in order."""
    path = os.path.join(ROOT, "include", "effect", "params", effect, "effect_params.h")
    out = {}
    if os.path.exists(path):
        with open(path) as f:
            for m in re.finditer(r"^#define (\w+) (\S+)[ \t]*$", f.read(), re.M):
                if m.group(1) != "EFFECT_PARAMS_H":
                    out[m.group(1)] = m.group(2)
    return out


def lib_params(lib, cache={}):
    """The effect_params.h names a library file reads, directly or through a
    library header."""
    if lib in cache:
        return cache[lib]
    known = set(PARAMS_NAMES)
    base = os.path.join(ROOT, "include", "effect", "params")
    for d in os.listdir(base):
        known |= set(params_defines(d))
    words = set()
    macros = {}
    seen = set()

    def walk(path):
        if path in seen or not os.path.exists(path):
            return
        seen.add(path)
        with open(path) as f:
            text = f.read()
        # A macro counts only when something uses it: a header can define one from a
        # params name that this library file never needs.
        for name, body in re.findall(r"^#define (\w+)((?:[^\n]*\\\n)*[^\n]*)$", text, re.M):
            macros.setdefault(name, set()).update(re.findall(r"\b[A-Z][A-Z0-9_]+\b", body))
        rest = re.sub(r"^#define (?:[^\n]*\\\n)*[^\n]*$", "", text, flags=re.M)
        words.update(re.findall(r"\b[A-Z][A-Z0-9_]+\b", rest))
        for inc in re.findall(r'#include "(effect/lib/[\w]+\.h)"', text):
            walk(os.path.join(ROOT, "include", inc))
    walk(os.path.join(ROOT, "src", "effect", lib + ".c"))
    todo = list(words)
    while todo:
        new = macros.pop(todo.pop(), set()) - words
        words.update(new)
        todo.extend(new)
    cache[lib] = words & known
    return cache[lib]


class Plan:
    def __init__(self, effect, reason=None):
        self.effect = effect
        self.reason = reason
        self.runs = []
        self.symbols = {}
        self.params = None
        self.pieces = []
        self.dropped = []
        self.tail = []
        self.live = {}


def make_plan(idx, effect, only=None, forced=()):
    """Plan the library files an overlay can take. only limits it to some;
    forced names (lib, address) runs to take whatever their code is."""
    parts, bi = effect_block(effect)
    if bi is None:
        return Plan(effect, "not in ff8.yaml")
    block = parts[bi]
    subs = subsegments(block)
    if not any(t == "c" for _, t, _ in subs):
        return Plan(effect, "config has no C file")
    if any(t not in ("c", ".rodata", "bin", "pad") for _, t, _ in subs):
        return Plan(effect, "config has a subsegment type this tool doesn't know")
    text = [(o, n) for o, t, n in subs if t == "c"]
    tail = [s for s in subs if s[1] != "c"]
    if not tail or [s for s in subs if s[1] == "c"] != subs[:len(text)]:
        return Plan(effect, "config doesn't keep its C files first")
    for _, n in text:
        if n.startswith("lib/"):
            continue
        if not re.match(r"%s(_\w+)?$" % effect, n) or unit_users()[n] != {effect}:
            return Plan(effect, "shares source files with another overlay")
    plan = Plan(effect)
    vram = vram_of(block)
    members = idx.funcs.get(effect, [])
    offs = [int(m["addr"], 16) - vram for m in members]
    units = []
    for o in offs:
        units.append([n for uo, n in text if uo <= o][-1])
    if set(units) != {n for _, n in text}:
        return Plan(effect, "a C file has no function")
    used = {n for _, n in text if n.startswith("lib/")}
    runs = [r for r in idx.runs(effect, units, used, forced) if only is None or r[0] in only]
    if not runs:
        return Plan(effect, "no library run")

    own = read_symbols(os.path.join(ROOT, "config", "symbols.%s.txt" % effect))
    by_addr = {addr: name for name, (addr, _) in own.items()}
    plan.live = {m["asm"]: by_addr.get(int(m["addr"], 16), m["name"]) for m in members}

    # What each library file reads from effect_params.h: the ring sizes come
    # from this effect's own allocators, anything else from the overlay whose
    # form of the file this one matches.
    have = params_defines(effect)
    counts = {}
    for lib, name in (("lib/emitteralloc", "EFFECT_EMITTER_COUNT"), ("lib/particlealloc", "EFFECT_PARTICLE_COUNT")):
        if not idx.libs[lib]:
            continue
        _, ref = idx.reference(lib)
        h = masked_hash(ref[0]["asm"])
        for m in members:
            if masked_hash(m["asm"]) == h:
                for line in F.parse_function(os.path.join(ASM_ROOT, m["asm"]))[2]:
                    mm = re.match(r"slti \$v0,\$s0,(0x[0-9A-Fa-f]+|\d+)$", line)
                    if mm:
                        counts[name] = "0x%X" % int(mm.group(1), 0)
                        break
                break
    wanted = {}
    fits = []
    for run in runs:
        theirs = params_defines(run[4])
        mine = {}
        missing = None
        for name in sorted(lib_params(run[0])):
            value = counts.get(name) if name in PARAMS_NAMES else theirs.get(name)
            if name in have and run[0] in [f[0] for f in forced]:
                continue
            if name in have or name in wanted:
                if value is not None and int(have.get(name) or wanted.get(name), 0) != int(value, 0):
                    missing = "%s is already %s here" % (name, have.get(name) or wanted.get(name))
            elif value is None:
                missing = "needs %s, which this overlay doesn't show" % name
            else:
                mine[name] = value
        if missing:
            plan.dropped.append((run[0], missing))
            continue
        wanted.update(mine)
        fits.append(run)
    runs = fits
    plan.params = wanted or None

    # Names the library C refers to, mapped to this overlay's addresses. A
    # library file whose names would clash with what the overlay already has,
    # or with an earlier library file, is left out.
    taken = global_names()
    symbols = {}
    kept = []
    rodata_of = {}
    for run in runs:
        lib, i, n, _, ref_effect = run
        ref = idx.libs[lib][ref_effect]
        ref_syms = read_symbols(os.path.join(ROOT, "config", "symbols.%s.txt" % ref_effect))
        mine = {}
        problem = None
        ro_start = None
        ro_size = 0
        for j in range(n):
            tgt = members[i + j]
            refm = ref[j]
            mine[refm["name"]] = (int(tgt["addr"], 16), ref_syms.get(refm["name"], (0, "// type:func"))[1])
            a = asm_symbols(refm["asm"])
            b = asm_symbols(tgt["asm"])
            if len(a) != len(b):
                problem = "symbol references differ in %s" % refm["name"]
                break
            words = rodata_words(refm["asm"])
            if words is None:
                problem = "%s has rodata that isn't a jump table" % refm["name"]
                break
            ro_size += words
            for (rn, ro), (tn, to) in zip(a, b):
                pm = PLACEHOLDER_RE.match(tn)
                if rn.startswith("jtbl_"):
                    # The library's own jump table: only where it sits matters.
                    if not pm:
                        problem = "jump table %s is named %s here" % (rn, tn)
                        break
                    at = int(pm.group(1), 16) - vram
                    ro_start = at if ro_start is None else min(ro_start, at)
                    continue
                if rn == tn or rn in taken:
                    continue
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
        if ro_size:
            rodata_of[lib] = (ro_start, ro_size)
    runs = kept
    plan.runs = runs
    if not runs:
        return Plan(effect, "no library run fits: " + "; ".join("%s: %s" % d for d in plan.dropped))
    plan.symbols = symbols

    # Pieces: every C file in order, with the units that hold a run cut around it.
    unit_off = {n: o for o, n in text}
    in_run = {}
    for lib, i, n, _, _ in runs:
        for j in range(i, i + n):
            in_run[j] = lib
    pieces = []
    k = 0
    while k < len(members):
        u = units[k]
        j = k
        if k in in_run:
            while j < len(members) and in_run.get(j) == in_run[k]:
                j += 1
            pieces.append(("lib", in_run[k], offs[k], members[k:j], u))
        else:
            while j < len(members) and units[j] == u and j not in in_run:
                j += 1
            if u.startswith("lib/"):
                pieces.append(("lib", u, unit_off[u], members[k:j], None))
            else:
                first = k == 0 or units[k - 1] != u
                pieces.append(("own", u if first else "%s_%04X" % (effect, offs[k]),
                               unit_off[u] if first else offs[k], members[k:j], u))
        k = j
    plan.pieces = pieces
    names = [p[1] for p in pieces]
    if len(set(names)) != len(names):
        return Plan(effect, "two pieces would get the same name")
    cut = {p[4] for p in pieces if p[0] == "lib" and p[4]}

    # Rodata. A unit that is cut has its rodata cut the same way, each piece
    # starting at the first label one of its functions owns. A library file
    # with a jump table where the overlay has no rodata subsegment takes its
    # table out of the bin that follows the code.
    new_tail = []
    for t, (o, typ, name) in enumerate(tail):
        end = tail[t + 1][0] if t + 1 < len(tail) else None
        if typ == ".rodata" and name in cut:
            owner = {}
            mine = [p for p in pieces if p[4] == name]
            for p, piece in enumerate(mine):
                for m in piece[3]:
                    for lab in rodata_labels(m["asm"]):
                        if isinstance(lab, str):
                            return Plan(effect, "rodata label %s is named" % lab)
                        owner[lab - vram] = p
            starts = sorted(owner)
            if not starts or starts[0] < o or (end is not None and starts[-1] >= end):
                return Plan(effect, "rodata of %s is outside its subsegment" % name)
            last = -1
            for s in starts:
                if owner[s] < last:
                    return Plan(effect, "rodata order differs from text order")
                if owner[s] != last:
                    new_tail.append((o if last == -1 else s, ".rodata", mine[owner[s]][1]))
                last = owner[s]
            continue
        if typ == "bin":
            inside = sorted((ro, size, lib) for lib, (ro, size) in rodata_of.items()
                            if ro is not None and ro >= o and (end is None or ro < end)
                            and not any(tt == ".rodata" and nn == lib for _, tt, nn in new_tail))
            at = o
            for ro, size, lib in inside:
                if ro < at:
                    return Plan(effect, "jump tables overlap")
                if ro > at:
                    # Rodata comes before data, so only alignment may sit in between.
                    target = re.search(r"target_path: (\S+)", block).group(1)
                    with open(os.path.join(ROOT, target), "rb") as f:
                        f.seek(at)
                        gap = f.read(ro - at)
                    if ro - at >= 8 or any(gap):
                        return Plan(effect, "the jump table of %s isn't next to the overlay's rodata" % lib)
                    new_tail.append((at, "pad", None))
                new_tail.append((ro, ".rodata", lib))
                at = ro + size
            if inside:
                if end is None or at < end:
                    new_tail.append((at, "bin", "%s_%04X" % (effect, at)))
                continue
        new_tail.append((o, typ, name))
    for lib, (ro, size) in rodata_of.items():
        if not any(t == ".rodata" and n == lib for _, t, n in new_tail):
            return Plan(effect, "no place for the rodata of %s" % lib)
    plan.tail = new_tail
    return plan


ITEM_ASM_RE = re.compile(r'INCLUDE_ASM\("[^"]+",\s*(\w+)\);')
ITEM_DEF_RE = re.compile(r"^[A-Za-z_][\w\s\*]*?\b(\w+)\s*\([^;]*\)\s*\{")
PROTO_RE = re.compile(r"^(?:extern\s+)?[A-Za-z_][\w\s\*]*?\b(\w+)\s*(?:\([^;{]*\)|\[[^;]*\])?\s*;\s*$")


def c_items(path, any_preamble=False):
    """Split an effect source into its preamble and top-level items. The preamble may
    hold only comments and #include lines, unless any_preamble is set."""
    with open(path) as f:
        text = f.read()
    lines = text.split("\n")
    i = 0
    preamble = []
    while i < len(lines):
        l = lines[i]
        if l.startswith("INCLUDE_ASM") or ITEM_DEF_RE.match(l):
            break
        preamble.append(l)
        i += 1
    for l in [] if any_preamble else preamble:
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
        m = ITEM_ASM_RE.match(l)
        if m:
            items.append((m.group(1), [l]))
            i += 1
            continue
        m = ITEM_DEF_RE.match(l)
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


def own_files(effect):
    """The overlay's own sources and headers that exist now."""
    out = []
    for d, ext in (("src/effect", ".c"), ("include/effect", ".h")):
        full = os.path.join(ROOT, d)
        for fn in sorted(os.listdir(full)):
            if fn.endswith(ext) and re.match(r"%s(_\w+)?\%s$" % (effect, ext), fn):
                out.append(os.path.join(full, fn))
    return out


def code_of(text):
    """A source's C with INCLUDE_ASM lines and comments taken out."""
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    text = re.sub(r"//[^\n]*", "", text)
    return "\n".join(l for l in text.split("\n") if not l.startswith("INCLUDE_ASM") and not l.startswith("#include"))


def header_text(unit, includes, protos):
    guard = "EFFECT_%s_H" % unit.upper()
    return ("#ifndef %s\n#define %s\n\n%s\n\n%s\n\n#endif /* %s */\n"
            % (guard, guard, "\n".join(includes), "\n".join(protos), guard))


def add_include(text, include):
    """Add an #include line after the file's last one."""
    if include in text:
        return text
    lines = text.split("\n")
    last = max(i for i, l in enumerate(lines) if l.startswith("#include"))
    lines.insert(last + 1, include)
    return "\n".join(lines)


def header_is_empty(text):
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    left = [l for l in text.split("\n")
            if l.strip() and not re.match(r"\s*(#\s*(ifndef|define|endif|include)\b|//)", l)]
    return not left


TYPEDEF_RE = r"^typedef (?:struct|union)\b[^{;]*\{\n(?:(?!^\}).*\n)*\} (\w+);[^\n]*\n"
UNUSED_RES = [re.compile(r"(?:^//[^\n]*\n)*" + TYPEDEF_RE + r"\n?", re.M),
              re.compile(r"^#define (\w+)\b[^\n]*\n", re.M),
              re.compile(r"^extern [^\n;(]*?\b(\w+)(?:\[[^\]\n]*\])*;\n\n?", re.M)]


def uses(name, files):
    return sum(len(re.findall(r"\b%s\b" % re.escape(name), text)) for text in files.values())


def prune(files, before):
    """Take out the types, defines and externs that only the functions the library took used."""
    changed = True
    while changed:
        changed = False
        for path in files:
            if files[path] == before.get(path) and path.endswith(".c"):
                continue
            for rx in UNUSED_RES:
                for m in list(rx.finditer(files[path])):
                    name = m.group(1)
                    if name.endswith("_H") or uses(name, files) != 1 or uses(name, before) < 2:
                        continue
                    files[path] = files[path].replace(m.group(0), "", 1)
                    changed = True
            files[path] = re.sub(r"\n\n\n+", "\n\n", files[path])


def apply_plan(plan):
    effect = plan.effect
    src_dir = os.path.join(ROOT, "src", "effect")
    inc_dir = os.path.join(ROOT, "include", "effect")
    files = {}
    for path in own_files(effect):
        with open(path) as f:
            files[path] = f.read()
    before = dict(files)

    # The units that are cut, rewritten as one file per stretch of own functions.
    cut = sorted({p[4] for p in plan.pieces if p[0] == "lib" and p[4]})
    piece_of = {}
    for kind, name, off, ms, unit in plan.pieces:
        for m in ms:
            piece_of[plan.live[m["asm"]]] = (kind, name)
    for unit in cut:
        path = os.path.join(src_dir, unit + ".c")
        # Types and declarations at the top can stay when only one stretch of own functions
        # has C, and it keeps the file: the other stretches need none of them.
        by_name = dict(c_items(path, any_preamble=True)[1] or [])
        with_c = [p[1] for p in plan.pieces if p[0] == "own" and p[4] == unit and any(
            not by_name.get(plan.live[m["asm"]], ["INCLUDE_ASM"])[0].startswith("INCLUDE_ASM") for m in p[3])]
        keeps = with_c == [unit] or not with_c
        preamble, items = c_items(path, any_preamble=keeps)
        if preamble is None:
            return "%s.c has more than INCLUDE_ASM and plain functions" % unit
        by_name = dict(items)
        used = set()
        del files[path]
        for kind, name, off, ms, src in plan.pieces:
            if src != unit:
                continue
            for m in ms:
                live = plan.live[m["asm"]]
                if live not in by_name:
                    return "%s not found in %s.c" % (live, unit)
                used.add(live)
            if kind != "own":
                # Own C for these goes: the build checks that the library's gives the same bytes.
                continue
            body = []
            for m in ms:
                text = "\n".join(by_name[plan.live[m["asm"]]])
                body.append(text.replace('nonmatchings/%s"' % unit, 'nonmatchings/%s"' % name))
            head = "\n".join(preamble).rstrip("\n")
            if keeps and name not in with_c and name != unit:
                doc = re.match(r"/\*\*.*?\*/\n", head, re.S)
                head = (doc.group(0) if doc else "") + '#include "common.h"'
            head = head.replace("@file %s.c" % unit, "@file %s.c" % name)
            if name != unit:
                head = head.replace('#include "effect/%s.h"\n' % unit, "")
            files[os.path.join(src_dir, name + ".c")] = head + "\n\n" + "\n\n".join(body) + "\n"
        if set(by_name) - used:
            return "functions in %s.c with no asm: %s" % (unit, ", ".join(sorted(set(by_name) - used)))

    # Library names take the place of this overlay's placeholders.
    own_syms = read_symbols(os.path.join(ROOT, "config", "symbols.%s.txt" % effect))
    by_addr = {addr: name for name, (addr, _) in own_syms.items()}
    renamed = {}
    for sym, (addr, _) in plan.symbols.items():
        for old in (by_addr.get(addr), "func_%08X" % addr, "D_%08X" % addr):
            if old and old != sym:
                renamed[old] = sym
    if renamed:
        rx = re.compile(r"\b(%s)\b" % "|".join(sorted(map(re.escape, renamed), key=len, reverse=True)))
        for path in files:
            files[path] = rx.sub(lambda m: renamed[m.group(1)], files[path])
        piece_of = {renamed.get(n, n): v for n, v in piece_of.items()}
        # The library's types are named after its functions: an own copy of one goes, and what
        # uses it takes the library's.
        for kind, name, off, ms, unit in plan.pieces:
            if kind != "lib" or not unit:
                continue
            header = '#include "effect/%s.h"' % name
            for old, new in {**{sym: sym for sym in plan.symbols}, **renamed}.items():
                for path in list(files):
                    views = {v for v in re.findall(r"\b%s(_\w+)" % re.escape(old), files[path])
                             if new + v in P.direct_provides(header)}
                    for v in views:
                        own_type = P.typedef_span(old + v, files[path])
                        if own_type:
                            rest = re.sub(r"^[^\n]*\n+", "", files[path][own_type[1]:])
                            files[path] = files[path][:own_type[0]] + rest
                        files[path] = re.sub(r"\b%s\b" % re.escape(old + v), new + v, files[path])
                    if any(re.search(r"\b%s\b" % re.escape(new + v), code_of(files[path])) for v in views):
                        files[path] = add_include(files[path], header)

    # A declaration of something the library now declares goes; a file whose C
    # uses it includes the library's header instead.
    lib_names = {}
    for kind, name, off, ms, unit in plan.pieces:
        if kind == "lib" and unit:
            header = '#include "effect/%s.h"' % name
            for sym in plan.symbols:
                lib_names.setdefault(sym, header)
    for path in list(files):
        lines = files[path].split("\n")
        kept = []
        for l in lines:
            m = PROTO_RE.match(l)
            if m and m.group(1) in lib_names and not l.startswith("INCLUDE_ASM"):
                continue
            kept.append(l)
        text = "\n".join(kept)
        words = set(re.findall(r"\b[A-Za-z_]\w*\b", code_of(text)))
        for sym in sorted(words & set(lib_names)):
            for kind, name, off, ms, unit in plan.pieces:
                if kind == "lib" and unit and sym in P.provides('#include "effect/%s.h"' % name):
                    text = add_include(text, '#include "effect/%s.h"' % name)
                    break
        files[path] = text

    prune(files, before)

    # Prototypes follow their functions into the new files' headers.
    new_protos = defaultdict(list)
    new_includes = {}
    for unit in cut:
        hpath = os.path.join(inc_dir, unit + ".h")
        if hpath not in files:
            continue
        kept = []
        for l in files[hpath].split("\n"):
            m = PROTO_RE.match(l)
            home = piece_of.get(m.group(1)) if m and "(" in l else None
            if home and home[0] == "own" and home[1] != unit:
                new_protos[home[1]].append(l)
                new_includes[home[1]] = re.findall(r"^#include [^\n]+", files[hpath], re.M)
                continue
            kept.append(l)
        files[hpath] = "\n".join(kept)
    # A function with C that another piece calls needs its prototype in its
    # own piece's header.
    declared = set()
    for path, text in files.items():
        if path.endswith(".h"):
            declared |= {m.group(1) for m in map(PROTO_RE.match, text.split("\n")) if m}
    for names in new_protos.values():
        declared |= {PROTO_RE.match(l).group(1) for l in names}
    asm_dir = os.path.join(ASM_ROOT, "asm", "ovl", effect)
    asm_text = {}
    for dirpath, _, fns in os.walk(asm_dir):
        for fn in fns:
            if fn.endswith(".s"):
                rel = os.path.relpath(os.path.join(dirpath, fn), ASM_ROOT)
                with open(os.path.join(dirpath, fn)) as f:
                    asm_text[rel] = f.read()
    old_name = {v: k for k, v in renamed.items()}
    for kind, name, off, ms, unit in plan.pieces:
        if kind != "own" or unit not in cut:
            continue
        path = os.path.join(src_dir, name + ".c")
        inside = {m["asm"] for m in ms}
        for m in ms:
            fname = renamed.get(plan.live[m["asm"]], plan.live[m["asm"]])
            mm = re.search(r"^(?!static\b)([A-Za-z_][\w\s\*]*?\b%s\s*\([^;]*\))\s*\{" % re.escape(fname),
                           files[path], re.M)
            if not mm or fname in declared:
                continue
            use = re.compile(r"\b(jal|\.word)\s+(%s|%s)\b" % (re.escape(m["name"]), re.escape(fname)))
            called = any(rel not in inside and use.search(t) for rel, t in asm_text.items())
            called = called or any(p != path and p.endswith(".c") and re.search(r"\b%s\b" % re.escape(fname), code_of(t))
                                   for p, t in files.items())
            if called:
                new_protos[name].append(mm.group(1) + ";")
                declared.add(fname)
    for name, protos in new_protos.items():
        hpath = os.path.join(inc_dir, name + ".h")
        if hpath in files:
            lines = files[hpath].rstrip("\n").split("\n")
            at = max(i for i, l in enumerate(lines) if l.startswith("#endif"))
            lines[at:at] = protos + [""]
            files[hpath] = "\n".join(lines) + "\n"
        else:
            files[hpath] = header_text(name, new_includes.get(name, ['#include "common.h"']), protos)
        include = '#include "effect/%s.h"' % name
        for path in list(files):
            if not path.endswith(".c"):
                continue
            if path == os.path.join(src_dir, name + ".c"):
                lines = files[path].split("\n")
                if include not in lines:
                    at = lines.index('#include "common.h"') + 1 if '#include "common.h"' in lines else None
                    if at is None:
                        files[path] = add_include(files[path], include)
                    else:
                        lines.insert(at, include)
                        files[path] = "\n".join(lines)
                continue
            words = set(re.findall(r"\b[A-Za-z_]\w*\b", code_of(files[path])))
            if words & {PROTO_RE.match(l).group(1) for l in protos}:
                files[path] = add_include(files[path], include)
    # A header left with nothing in it goes, with the lines that include it.
    for hpath in [p for p in files if p.endswith(".h")]:
        if header_is_empty(files[hpath]) or not os.path.exists(
                os.path.join(src_dir, os.path.basename(hpath)[:-2] + ".c")) and \
                os.path.join(src_dir, os.path.basename(hpath)[:-2] + ".c") not in files:
            if not header_is_empty(files[hpath]):
                return "%s would lose its source file" % os.path.relpath(hpath, ROOT)
            del files[hpath]
            line = '#include "effect/%s"\n' % os.path.basename(hpath)
            for path in files:
                files[path] = files[path].replace(line, "")

    for path in before:
        if path not in files:
            os.remove(path)
    for path, text in files.items():
        if before.get(path) != text:
            with open(path, "w") as f:
                f.write(text)

    # Config.
    parts, bi = effect_block(effect)
    block = parts[bi]
    new = [(off, "c", name) for kind, name, off, ms, unit in plan.pieces] + plan.tail
    lines = block.split("\n")
    first = next(i for i, l in enumerate(lines) if SUB_RE.match(l))
    last = max(i for i, l in enumerate(lines) if SUB_RE.match(l))
    lines[first:last + 1] = ["    - [0x%X, %s]" % (s[0], s[1]) if s[2] is None
                             else "    - [0x%X, %s, %s]" % s for s in new]
    if not any(l.strip().startswith("section_order:") for l in lines):
        at = next(i for i, l in enumerate(lines) if l.strip().startswith("symbol_addrs_path:"))
        lines.insert(at + 1, "    section_order: [.text, .rodata, .data, .bss]")
    parts[bi] = "\n".join(lines)
    with open(YAML, "w") as f:
        f.write("".join(parts))
    unit_users().clear()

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
        path = os.path.join(d, "effect_params.h")
        defines = ["#define %s %s" % kv for kv in plan.params.items()]
        if os.path.exists(path):
            with open(path) as f:
                lines = f.read().rstrip("\n").split("\n")
            at = max(i for i, l in enumerate(lines) if l.startswith("#endif"))
            while at > 0 and not lines[at - 1].strip():
                at -= 1
            lines[at:at] = defines
            text = "\n".join(lines) + "\n"
        else:
            text = "#ifndef EFFECT_PARAMS_H\n#define EFFECT_PARAMS_H\n\n%s\n\n#endif /* EFFECT_PARAMS_H */\n" % "\n".join(defines)
        with open(path, "w") as f:
            f.write(text)
    return None


def tracked(effect):
    """Every file a conversion of this overlay may write."""
    out = [YAML, os.path.join(ROOT, "config", "symbols.%s.txt" % effect),
           os.path.join(ROOT, "include", "effect", "params", effect, "effect_params.h")]
    return out + own_files(effect)


def snapshot(effect):
    snap = {}
    for p in tracked(effect):
        if os.path.exists(p):
            with open(p) as f:
                snap[p] = f.read()
    return snap


def restore(effect, snap):
    for p in tracked(effect):
        if p not in snap:
            os.remove(p)
    for p, text in snap.items():
        with open(p, "w") as f:
            f.write(text)
    unit_users().clear()


def build(effect):
    """Split and build the overlay: (matches, warnings in its own files)."""
    for p in own_files(effect):
        os.utime(p)
    r = subprocess.run("make split-%s && make verify-%s" % (effect, effect), shell=True,
                       cwd=ROOT, capture_output=True, text=True)
    out = r.stdout + r.stderr
    warnings = len(re.findall(r"^(?:src|include)/effect/%s\w*\.[ch]:\d+: warning" % effect, out, re.M))
    return r.returncode == 0 and "MATCH!" in r.stdout, warnings


def convert(idx, effect, forced=()):
    """Apply an overlay's plan and keep what still matches: first every
    library file at once, then one at a time."""
    plan = make_plan(idx, effect, None, forced)
    if plan.reason:
        return {"effect": effect, "skip": plan.reason}
    libs = [r[0] for r in plan.runs]
    result = {"effect": effect, "libs": [], "failed": {}, "functions": 0}
    for lib, why in plan.dropped:
        result["failed"][lib] = why
    baseline = []

    def attempt(only):
        p = make_plan(idx, effect, only, forced)
        if p.reason:
            return p.reason
        snap = snapshot(effect)
        err = apply_plan(p)
        if err is None:
            ok, warnings = build(effect)
            if ok and warnings:
                # Only then is it worth a second build to count what was there before.
                if not baseline:
                    now = snapshot(effect)
                    restore(effect, snap)
                    baseline.append(build(effect)[1])
                    restore(effect, now)
                    build(effect)
                ok = warnings <= baseline[0]
                err = None if ok else "adds a compiler warning"
            elif not ok:
                err = "doesn't build or match"
        if err is not None:
            restore(effect, snap)
            return err
        result["libs"] += [r[0] for r in p.runs]
        result["functions"] += sum(r[2] for r in p.runs)
        return None

    err = attempt(None)
    if err is not None and len(libs) > 1:
        for lib in libs:
            err = attempt({lib})
            if err is not None:
                result["failed"][lib] = err
    elif err is not None:
        result["failed"][libs[0]] = err
    if not result["libs"]:
        subprocess.run(["make", "split-" + effect], cwd=ROOT, capture_output=True)
    return result


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("cmd", choices=["plan", "apply", "convert"])
    ap.add_argument("effects", nargs="*")
    ap.add_argument("--asm-root", default=ROOT,
                    help="directory holding the asm/ tree groups.json was made from")
    ap.add_argument("--run", action="append", default=[], metavar="LIB@ADDRESS",
                    help="with one effect: take the functions from ADDRESS on as this library "
                         "file without comparing the code (the first overlay to use a new form of it)")
    args = ap.parse_args()
    forced = [(r.split("@")[0], int(r.split("@")[1], 16)) for r in args.run]
    if forced and len(args.effects) != 1:
        ap.error("--run needs exactly one effect")
    global ASM_ROOT
    ASM_ROOT = os.path.abspath(args.asm_root)
    P.ASM_ROOT = ASM_ROOT
    idx = Index(load_groups())
    effects = args.effects or sorted(idx.funcs)
    total = 0
    done = []
    for e in effects:
        if args.cmd == "convert":
            r = convert(idx, e, forced)
            print(json.dumps(r))
            sys.stdout.flush()
            if r.get("libs"):
                done.append(e)
                total += r["functions"]
            continue
        plan = make_plan(idx, e, None, forced)
        if plan.reason:
            print(json.dumps({"effect": e, "skip": plan.reason}))
            continue
        covered = sum(r[2] for r in plan.runs)
        total += covered
        if args.cmd == "apply":
            err = apply_plan(plan)
            print(json.dumps({"effect": e, "applied": err is None, "error": err, "functions": covered}))
        else:
            print(json.dumps({"effect": e, "functions": covered, "libs": [r[0] for r in plan.runs],
                              "dropped": dict(plan.dropped), "params": plan.params}))
    if args.cmd == "convert":
        extra = P.add_to_effects(done)
        if extra:
            print(json.dumps({"added_to_EFFECTS": extra}))
    print(json.dumps({"total_functions": total}))


if __name__ == "__main__":
    main()
