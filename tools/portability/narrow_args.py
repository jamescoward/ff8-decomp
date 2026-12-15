#!/usr/bin/env python3
"""List functions with an 8 or 16 bit parameter that some caller sees through a wider prototype.

    python3 tools/portability/narrow_args.py [--baseline] [-j N]

MIPS leaves narrowing to the callee: a function taking a u8 masks the register itself, so a
caller compiled against `void f(s32)`, or with no prototype at all, still works. ARM leaves it
to the caller and the callee trusts the register: a caller passing -3 for a u8 leaves
0xFFFFFFFD in the callee's "u8" (FF9 found this in its sound driver's arguments). Fix the
declaration so every caller sees the definition's type.

The same goes for a result: MIPS widens an 8 or 16 bit return value in the callee, so a caller
that believes the function returns `int` reads a clean register. A compiler that leaves the
upper bits to the caller gives that caller garbage there.

Reported: a declaration that resolves to the definition (see decl_check.py) and declares a
wider integer where the definition has an 8 or 16 bit one, for a parameter (WIDE) or for the
return type (RETURN), and a call with no prototype in scope to a function that takes or returns
one (IMPLICIT; decl_check.py lists every implicit call).

Adapted from the idea of ff9-3ds's tools/narrow_args.py (CC0); the types come from cc1, as in
decl_check.py.
"""
import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import common  # noqa: E402
import decl_check  # noqa: E402


def narrow(t):
    k = decl_check.kind(decl_check.param_type(t))
    return isinstance(k, tuple) and k[0] == "int" and k[1] < 32


def wide(t):
    k = decl_check.kind(decl_check.param_type(t))
    return isinstance(k, tuple) and k[0] == "int" and k[1] == 32


def narrow_kind(t):
    k = decl_check.kind(t)
    return isinstance(k, tuple) and k[0] == "int" and k[1] < 32


def wide_kind(t):
    k = decl_check.kind(t)
    return isinstance(k, tuple) and k[0] == "int" and k[1] == 32


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--baseline", action="store_true", help="fail only on findings not in the baseline")
    ap.add_argument("-j", type=int, default=os.cpu_count() or 1)
    args = ap.parse_args(argv)

    defs, decls, implicit, _errors = decl_check.collect(args.j)
    findings = []
    for (loc, name), (bins, tus, ret, params, variadic) in sorted(decls.items()):
        if params is None or variadic:
            continue
        for b in sorted(bins):
            for dloc, d in decl_check.resolve(defs, name, b, tus):
                dparams = d[3]
                if loc != dloc and narrow_kind(d[2]) and wide_kind(ret):
                    findings.append((
                        "RETURN %s %s %s" % (name, loc.split(":")[0], dloc.split(":")[0]),
                        "RETURN   %s: decl %s returns '%s' vs def %s '%s'" % (name, loc, ret, dloc, d[2])))
                if loc == dloc or dparams is None or d[4] or len(dparams) != len(params):
                    continue
                for i, (a, c) in enumerate(zip(params, dparams)):
                    if narrow(c) and wide(a):
                        findings.append((
                            "WIDE %s %s %s %d" % (name, loc.split(":")[0], dloc.split(":")[0], i + 1),
                            "WIDE     %s: decl %s param %d '%s' vs def %s '%s'" % (name, loc, i + 1, a, dloc, c)))
    for (src, name), locs in sorted(implicit.items()):
        bins = {b for b, info in common.binaries().items() if src in info["sources"]}
        for b in sorted(bins):
            for dloc, d in decl_check.resolve(defs, name, b, set()):
                dparams = d[3] or []
                idx = [str(i + 1) for i, c in enumerate(dparams) if narrow(c)]
                what = []
                if idx:
                    what.append("has narrow param %s" % ",".join(idx))
                if narrow_kind(d[2]):
                    what.append("returns '%s'" % d[2])
                if what:
                    findings.append((
                        "IMPLICIT %s %s" % (name, src),
                        "IMPLICIT %s: called with no prototype at %s; def %s %s" % (
                            name, sorted(locs)[0], dloc, " and ".join(what))))
    return common.report("narrow_args", findings, ["--baseline"] if args.baseline else [])


if __name__ == "__main__":
    sys.exit(main())
