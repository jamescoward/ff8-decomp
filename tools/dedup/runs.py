#!/usr/bin/env python3
"""Find runs of functions that many effect overlays carry in the same order.

A shared source file shows up in the effect overlays as a run: the same
functions, one after the other, in every overlay built with it. This tool
reads build/dedup/groups.json (tools/dedup/fingerprint.py) and lists such
runs, so each can become one file under src/effect/lib that
tools/dedup/share_lib.py links into every overlay that has it.

Two functions count as the same here when their code is the same once
symbols and immediate values are taken out, so a run may differ between
overlays in constants that include/effect/params/effect_NNN/effect_params.h
can carry, and in which copy of a function a call reaches.

A run starts from the function with the most copies not yet in a run and
grows to the left and to the right for as long as at least --keep (default
0.8) of the overlays it started with still agree on the neighbour. The
overlays that drop out keep their functions for a later, smaller run. The
empty function never starts a run.

Each run is reported with:
  - "length", "overlays" and "functions" (length x overlays);
  - "asm": how many of those functions are still INCLUDE_ASM, and "asm_bytes";
  - "with_c": how many of the run's functions have matching C in some copy;
  - "variants": for each function, how many byte-different forms the run's
    copies have (1 means every copy is identical);
  - "library": the src/effect/lib file the run already builds from in some
    overlay, when there is one;
  - "first": one copy of the run's first function.

Output: build/dedup/runs.json, ranked by asm_bytes, and the top of the list
as a table.

Usage: python3 tools/dedup/runs.py [--asm-root DIR] [--keep 0.8] [--min-overlays 2] [--top 40]
"""
import argparse
import json
import os
import re
import sys
from collections import Counter, defaultdict

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import share_lib as S  # noqa: E402

OUT = os.path.join(ROOT, "build", "dedup", "runs.json")
LIB_RE = re.compile(r"/(?:non)?matchings/(lib/[^/]+)/")


def find_runs(groups, keep, min_overlays):
    idx = S.Index(groups)
    size = {}
    empty = set()
    seq = {}
    for effect, members in idx.funcs.items():
        seq[effect] = [S.masked_hash(m["asm"]) for m in members]
    for grp in groups:
        for m in grp["members"]:
            if m["tier"] == "effects":
                size[m["asm"]] = grp["size"]
                if grp["instructions"] == 2 and grp["size"] == 8:
                    empty.add(S.masked_hash(m["asm"]))
    has_c = set()
    for grp in groups:
        if any(m["state"] == "c" for m in grp["members"]):
            for m in grp["members"]:
                if m["tier"] == "effects":
                    has_c.add(S.masked_hash(m["asm"]))
                    break
    occ = defaultdict(list)
    for effect, tokens in seq.items():
        for i, t in enumerate(tokens):
            occ[t].append((effect, i))
    covered = set()
    runs = []

    def free(effect, i):
        return 0 <= i < len(seq[effect]) and (effect, i) not in covered

    order = sorted(occ, key=lambda t: (-len({e for e, _ in occ[t]}), occ[t][0]))
    for token in order:
        if token in empty:
            continue
        # One start per overlay: a function an overlay holds twice starts
        # from its first free copy.
        starts = {}
        for effect, i in occ[token]:
            if (effect, i) not in covered:
                starts.setdefault(effect, i)
        if len(starts) < min_overlays:
            continue
        floor = keep * len(starts)
        left = 0
        length = 1
        for step in (1, -1):
            while True:
                at = length if step == 1 else -left - 1
                nxt = Counter(seq[e][i + at] for e, i in starts.items() if free(e, i + at))
                if not nxt:
                    break
                t, n = nxt.most_common(1)[0]
                if n < floor or n < min_overlays:
                    break
                starts = {e: i for e, i in starts.items() if free(e, i + at) and seq[e][i + at] == t}
                if step == 1:
                    length += 1
                else:
                    left += 1
        places = {e: i - left for e, i in starts.items()}
        length += left
        for e, i in places.items():
            for j in range(i, i + length):
                covered.add((e, j))
        asm = asm_bytes = 0
        variants = [set() for _ in range(length)]
        libs = Counter()
        for e, i in places.items():
            for j in range(length):
                m = idx.funcs[e][i + j]
                variants[j].add(idx.gid[m["asm"]])
                if m["state"] == "asm":
                    asm += 1
                    asm_bytes += size[m["asm"]]
                lib = LIB_RE.search(m["asm"])
                if lib:
                    libs[lib.group(1)] += 1
        e0 = sorted(places)[0]
        first = idx.funcs[e0][places[e0]]
        runs.append({
            "length": length,
            "overlays": len(places),
            "functions": length * len(places),
            "asm": asm,
            "asm_bytes": asm_bytes,
            "with_c": sum(1 for j in range(length) if seq[e0][places[e0] + j] in has_c),
            "variants": [len(v) for v in variants],
            "library": libs.most_common(1)[0][0] if libs else None,
            "first": "%s %s %s" % (e0, first["addr"], first["name"]),
            "places": {e: idx.funcs[e][i]["addr"] for e, i in sorted(places.items())},
        })
    runs.sort(key=lambda r: (-r["asm_bytes"], -r["functions"], r["first"]))
    return runs


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--asm-root", default=ROOT,
                    help="directory holding the asm/ tree groups.json was made from")
    ap.add_argument("--keep", type=float, default=0.8)
    ap.add_argument("--min-overlays", type=int, default=2)
    ap.add_argument("--top", type=int, default=40)
    args = ap.parse_args()
    S.ASM_ROOT = os.path.abspath(args.asm_root)
    runs = find_runs(S.load_groups(), args.keep, args.min_overlays)
    with open(OUT, "w") as f:
        json.dump(runs, f, indent=1)
    print("%4s %4s %8s %6s %6s %9s %7s  %-16s %s" % (
        "rank", "len", "overlays", "funcs", "asm", "asm bytes", "with C", "library", "first"))
    for n, r in enumerate(runs[:args.top], 1):
        print("%4d %4d %8d %6d %6d %9d %7d  %-16s %s" % (
            n, r["length"], r["overlays"], r["functions"], r["asm"], r["asm_bytes"], r["with_c"],
            r["library"] or "", r["first"]))
    asm = sum(r["asm"] for r in runs)
    print("%d runs cover %d functions, %d of them still asm" % (
        len(runs), sum(r["functions"] for r in runs), asm))


if __name__ == "__main__":
    main()
