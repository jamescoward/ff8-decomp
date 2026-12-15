#!/usr/bin/env python3
"""Find functions that are byte-identical copies of each other across binaries.

Reads the per-function .s files splat writes (asm/**/nonmatchings and
asm/**/matchings, so split with disassemble_all, which the config sets) and
groups functions whose code is the same once symbol addresses are taken out.

Normalisation of one function:
  - address and raw-byte comments are dropped;
  - opcodes, registers and immediates are kept;
  - a symbol reference becomes its kind: CALL for a jal/j target that is a
    function, JTBL for a jump table, DATA for anything else. %hi/%lo markers
    and "+ 0x.." offsets on the symbol are kept;
  - a branch or jump to a local label becomes its offset from the start of the
    function, which is what a PC-relative branch encodes anyway; a conditional
    branch to a symbol keeps its raw PC-relative offset;
  - a jump table in the function's rodata is kept as its list of label offsets.

Functions with identical normalised text form a group. Groups are then
refined until nothing changes: two functions stay together only if each of
their calls goes to callees that are themselves in the same group. A call
whose callee has no asm of its own (outside the split binaries) has to name
the same symbol.

Each group also gets "near": groups with the same number have the same code
once immediate values are taken out as well, so C that matches one of them is
a close draft for the others.

Each member is also tagged with its source state: "c" (the function has C
that matches), "nonmatching" (C behind #ifdef NON_MATCHING, asm otherwise),
"asm" (still INCLUDE_ASM) or "sdk" (Psy-Q SDK, never decompiled here).

Functions in hand-written asm segments (src/**/*.s) and binaries configured
as a single bin segment have no per-function .s file and are not counted.

To cover every effect overlay, split them all first, e.g.
    make split EFFECTS=all
or `make split-effect_NNN` for each one.

Output: build/dedup/groups.json (every group, biggest first, with each
member's binary, tier, address, name, state and asm path) and
build/dedup/summary.json.

Usage: python3 tools/dedup/fingerprint.py [--asm asm] [--src src] [--out build/dedup]
"""
import argparse
import hashlib
import json
import os
import re
import sys
from collections import defaultdict

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))

INS_RE = re.compile(r"^\s*/\*\s*([0-9A-Fa-f]+)\s+([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]{8})\s*\*/\s*(.*)$")
GLABEL_RE = re.compile(r"^\s*glabel\s+(\S+)")
LABEL_RE = re.compile(r"^\s*(?:jlabel\s+)?(\.L[0-9A-Fa-f_]+|L[0-9A-Fa-f]{8})\s*:?\s*$")
DLABEL_RE = re.compile(r"^\s*(?:dlabel|glabel|jlabel)\s+(\S+)")
SECTION_RE = re.compile(r"^\s*\.section\s+(\S+)")
LOCAL_LABEL_RE = re.compile(r"\.L([0-9A-Fa-f]{8})\w*")
SYMBOL_RE = re.compile(r"(?<![\w.$])([A-Za-z_][A-Za-z0-9_.]*)(\s*[+-]\s*0x[0-9A-Fa-f]+|\s*[+-]\s*\d+)?")
IMM_RE = re.compile(r"-?0x[0-9A-Fa-f]+|(?<![\w$@])-?\d+\b")
INCLUDE_RE = re.compile(r'INCLUDE_ASM\(\s*"([^"]+)"\s*,\s*([A-Za-z0-9_]+)\s*\)')
IFDEF_RE = re.compile(r"^\s*#\s*(ifdef|ifndef|if|else|elif|endif)\b\s*(.*)")

BRANCH_OPS = {
    "b", "beq", "bne", "beqz", "bnez", "bgez", "bgtz", "blez", "bltz",
    "bgezal", "bltzal", "beql", "bnel", "bal", "j",
}
CALL_OPS = {"jal"}
REGISTER_WORDS = {
    "zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3",
    "t4", "t5", "t6", "t7", "t8", "t9", "s0", "s1", "s2", "s3", "s4", "s5",
    "s6", "s7", "k0", "k1", "gp", "sp", "fp", "ra", "hi", "lo",
}

# Tiers, as tools/agent/pick.py orders them: longest prefix wins.
TIERS = [
    ("menu", "menu"),
    ("field", "field"),
    ("battle", "battle"),
    ("world", "world"),
    ("effect_", "effects"),
]
TIER_ORDER = ["main", "field", "battle", "world", "menu", "other", "effects"]


def tier_of(binary):
    if binary == "main":
        return "main"
    for prefix, tier in TIERS:
        if binary.startswith(prefix):
            return tier
    return "other"


def asm_roots(splat_dir):
    """Map each binary's asm_path to its name, from the generated splat configs."""
    roots = {}
    for fn in os.listdir(splat_dir):
        if not fn.endswith(".yaml"):
            continue
        name = None
        asm_path = None
        with open(os.path.join(splat_dir, fn)) as f:
            for line in f:
                m = re.match(r"\s*basename:\s*(\S+)", line)
                if m:
                    name = m.group(1).strip("'\"")
                m = re.match(r"\s*asm_path:\s*(\S+)", line)
                if m:
                    asm_path = m.group(1).strip("'\"")
        if asm_path:
            roots[asm_path.rstrip("/")] = "main" if (name or "").upper().startswith("SLUS") or fn.startswith("SLUS") else name
    return roots


def binary_of(rel_dir, roots):
    """The binary whose asm_path is the longest prefix of rel_dir."""
    best = None
    for root, name in roots.items():
        if rel_dir == root or rel_dir.startswith(root + "/"):
            if best is None or len(root) > len(best[0]):
                best = (root, name)
    return best[1] if best else None


class Function:
    __slots__ = ("binary", "name", "addr", "folder", "path", "text", "calls",
                 "size", "state", "base_hash", "group", "near")

    def __init__(self):
        self.calls = []


def parse_function(path):
    """Return (name, addr, normalised lines, call targets, size) or None."""
    with open(path, errors="replace") as f:
        lines = f.read().splitlines()

    name = None
    start = None
    section = ".text"
    text_ins = []    # (addr, rest-of-line)
    rodata = []      # (label, [words])
    current_rodata = None
    for line in lines:
        m = SECTION_RE.match(line)
        if m:
            section = m.group(1)
            continue
        if section.startswith(".text"):
            if name is None:
                m = GLABEL_RE.match(line)
                if m:
                    name = m.group(1)
                    continue
            m = INS_RE.match(line)
            if m:
                addr = int(m.group(2), 16)
                if start is None:
                    start = addr
                word = int.from_bytes(bytes.fromhex(m.group(3)), "little")
                text_ins.append((addr, word, m.group(4)))
        else:
            m = DLABEL_RE.match(line)
            if m:
                current_rodata = (m.group(1), [])
                rodata.append(current_rodata)
                continue
            m = INS_RE.match(line)
            if m and current_rodata is not None:
                current_rodata[1].append(m.group(4))

    if name is None or start is None:
        return None
    end = text_ins[-1][0] + 4

    def label_offset(hexaddr):
        a = int(hexaddr, 16)
        if start <= a < end:
            return "@%X" % (a - start)
        return None

    calls = []
    out = []
    for addr, word, rest in text_ins:
        rest = rest.split("#", 1)[0].strip()
        if not rest:
            continue
        parts = rest.split(None, 1)
        op = parts[0]
        args = parts[1] if len(parts) > 1 else ""


        raw = word

        def repl_symbol(m):
            word = m.group(1)
            if word in ("hi", "lo", "gp_rel") or word.startswith("@"):
                return m.group(0)
            if word.lower() in REGISTER_WORDS:
                return m.group(0)
            offset = (m.group(2) or "").replace(" ", "")
            if op in BRANCH_OPS and op != "j":
                # A conditional branch to a symbol rather than a local label
                # still encodes a PC-relative offset: keep it.
                return "PCREL%d" % (((raw & 0xFFFF) ^ 0x8000) - 0x8000)
            if op in CALL_OPS or op == "j":
                calls.append(word)
                return "CALL" + offset
            if word.startswith("jtbl"):
                return "JTBL" + offset
            return "DATA" + offset
        # Registers are written $name, so a bare word is a symbol.
        tokens = re.split(r"(\$\w+)", args)
        args = "".join(t if t.startswith("$") else SYMBOL_RE.sub(repl_symbol, t) for t in tokens)

        # Local labels last: SYMBOL_RE skips words that follow a dot, so it
        # leaves ".L80012345" alone.
        def repl_label(m):
            off = label_offset(m.group(1))
            return off if off is not None else "LABEL"
        args = LOCAL_LABEL_RE.sub(repl_label, args)
        args = re.sub(r"\s+", "", args)
        out.append(op + " " + args)

    # Jump tables kept as offsets into the function.
    for label, words in rodata:
        if not label.startswith("jtbl"):
            continue
        entries = []
        for w in words:
            m = LOCAL_LABEL_RE.search(w)
            if m:
                off = label_offset(m.group(1))
                entries.append(off if off is not None else "LABEL")
            else:
                entries.append("WORD")
        out.append("JTBL[" + ",".join(entries) + "]")

    return name, start, out, calls, end - start


def scan_sources(src_dir):
    """Map (folder, func) -> 'asm' | 'nonmatching' | 'sdk' for every INCLUDE_ASM."""
    states = {}
    for dirpath, _, filenames in os.walk(src_dir):
        sdk = "psxsdk" in dirpath.split(os.sep)
        for fn in filenames:
            if not fn.endswith(".c"):
                continue
            with open(os.path.join(dirpath, fn), errors="replace") as f:
                lines = f.read().splitlines()
            # Track whether we're in the #else of an #ifdef NON_MATCHING.
            stack = []  # each entry: [is_nonmatching_block, in_else]
            for line in lines:
                m = IFDEF_RE.match(line)
                if m:
                    kind, cond = m.group(1), m.group(2)
                    if kind in ("ifdef", "ifndef", "if"):
                        stack.append([kind == "ifdef" and cond.strip().startswith("NON_MATCHING"), False])
                    elif kind in ("else", "elif") and stack:
                        stack[-1][1] = True
                    elif kind == "endif" and stack:
                        stack.pop()
                    continue
                for m in INCLUDE_RE.finditer(line):
                    folder, func = m.group(1), m.group(2)
                    if sdk or "/psxsdk" in folder:
                        state = "sdk"
                    elif any(nm and ie for nm, ie in stack):
                        state = "nonmatching"
                    else:
                        state = "asm"
                    states[(folder, func)] = state
    return states


def collect(asm_dir, states, roots):
    funcs = []
    for dirpath, _, filenames in os.walk(asm_dir):
        rel = os.path.relpath(dirpath, ROOT)
        parts = rel.split("/")
        if "matchings" in parts:
            kind = "matchings"
        elif "nonmatchings" in parts:
            kind = "nonmatchings"
        else:
            continue
        for fn in filenames:
            if not fn.endswith(".s"):
                continue
            parsed = parse_function(os.path.join(dirpath, fn))
            if parsed is None:
                continue
            name, addr, text, calls, size = parsed
            func = Function()
            func.binary = binary_of(rel, roots)
            if func.binary is None:
                continue
            func.name = name
            func.addr = addr
            func.folder = rel
            func.path = os.path.join(rel, fn)
            func.text = text
            func.calls = calls
            func.size = size
            if kind == "matchings":
                func.state = "c"
            else:
                state = states.get((rel, name))
                if state is None:
                    # splat writes nonmatchings for a brand-new C file too; with no
                    # INCLUDE_ASM naming it, the function has C.
                    state = "c"
                func.state = state
            if "psxsdk" in parts:
                func.state = "sdk"
            funcs.append(func)
    return funcs


def visible_binaries(config_path):
    """For each binary, the binaries whose symbols it reads (symbol_addrs_path order)."""
    chain = {}
    current = None
    name_re = re.compile(r"^- name:\s*(\S+)")
    path_re = re.compile(r"symbol_addrs_path:\s*\[(.*)\]")
    with open(config_path) as f:
        for line in f:
            m = name_re.match(line)
            if m:
                current = m.group(1)
                if current.startswith("SLUS"):
                    current = "main"
                continue
            m = path_re.search(line)
            if m and current:
                files = [p.strip() for p in m.group(1).split(",")]
                bins = []
                for p in files:
                    b = os.path.basename(p)[len("symbols."):].split(".")[0]
                    bins.append(b)
                # Own binary first, then the ones under it, nearest first.
                ordered = [current] + [b for b in reversed(bins) if b != current]
                chain[current] = list(dict.fromkeys(ordered))
    return chain


def group_functions(funcs, chain):
    by_name = defaultdict(dict)  # binary -> name -> index
    for i, f in enumerate(funcs):
        by_name[f.binary][f.name] = i

    def resolve(binary, callee):
        for b in chain.get(binary, [binary, "main"]):
            idx = by_name.get(b, {}).get(callee)
            if idx is not None:
                return idx
        if binary != "main":
            idx = by_name.get("main", {}).get(callee)
            if idx is not None:
                return idx
        return None

    callees = []
    unresolved = 0
    for f in funcs:
        row = []
        for c in f.calls:
            idx = resolve(f.binary, c)
            if idx is None:
                unresolved += 1
            row.append(idx if idx is not None else "EXT:" + c)
        callees.append(row)

    base = {}
    for f in funcs:
        h = hashlib.sha1("\n".join(f.text).encode()).hexdigest()
        f.base_hash = h
        base.setdefault(h, len(base))
    cls = [base[f.base_hash] for f in funcs]

    rounds = 0
    while True:
        rounds += 1
        sigs = {}
        new = []
        for i, f in enumerate(funcs):
            sig = (cls[i], tuple(cls[c] if isinstance(c, int) else c for c in callees[i]))
            new.append(sigs.setdefault(sig, len(sigs)))
        if len(sigs) == len(set(cls)):
            cls = new
            break
        cls = new
    return cls, rounds, unresolved, len(base)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--asm", default=os.path.join(ROOT, "asm"))
    ap.add_argument("--src", default=os.path.join(ROOT, "src"))
    ap.add_argument("--config", default=os.path.join(ROOT, "config", "ff8.yaml"))
    ap.add_argument("--splat", default=os.path.join(ROOT, "build", "splat"),
                    help="generated splat configs (make splat-config)")
    ap.add_argument("--out", default=os.path.join(ROOT, "build", "dedup"))
    args = ap.parse_args()

    states = scan_sources(args.src)
    roots = asm_roots(args.splat)
    funcs = collect(args.asm, states, roots)
    if not funcs:
        sys.exit("no function .s files under %s; run make split first" % args.asm)
    chain = visible_binaries(args.config)
    cls, rounds, unresolved, base_groups = group_functions(funcs, chain)

    groups = defaultdict(list)
    for i, f in enumerate(funcs):
        groups[cls[i]].append(f)

    # Near-duplicates: groups whose code is the same once immediate values and
    # jump tables are left out as well (a copy only shows its jump tables
    # where its binary's config has rodata).
    near = {}
    for members in groups.values():
        text = [IMM_RE.sub("N", l) for l in members[0].text if not l.startswith("JTBL[")]
        h = hashlib.sha1("\n".join(text).encode()).hexdigest()
        near.setdefault(h, len(near))
        for x in members:
            x.near = near[h]

    # Stable group ids: biggest first, then by first member.
    ordered = sorted(groups.values(), key=lambda m: (-len(m), min((x.binary, x.addr) for x in m)))
    out_groups = []
    for gid, members in enumerate(ordered):
        members.sort(key=lambda x: (TIER_ORDER.index(tier_of(x.binary)), x.binary, x.addr))
        out_groups.append({
            "id": gid,
            "size": members[0].size,
            "instructions": len(members[0].text),
            "near": members[0].near,
            "members": [{
                "binary": x.binary,
                "tier": tier_of(x.binary),
                "addr": "0x%08X" % x.addr,
                "name": x.name,
                "state": x.state,
                "asm": x.path,
            } for x in members],
        })

    os.makedirs(args.out, exist_ok=True)
    with open(os.path.join(args.out, "groups.json"), "w") as f:
        json.dump(out_groups, f, indent=1)
    summary = {
        "functions": len(funcs),
        "groups": len(out_groups),
        "groups_before_call_refinement": base_groups,
        "refinement_rounds": rounds,
        "unresolved_calls": unresolved,
        "near_duplicate_classes": len(near),
    }
    with open(os.path.join(args.out, "summary.json"), "w") as f:
        json.dump(summary, f, indent=1)
    print(json.dumps(summary, indent=1))


if __name__ == "__main__":
    main()
