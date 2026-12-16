#!/usr/bin/env python3
"""Check that every declaration of a function agrees with its definition, across all binaries.

    python3 tools/portability/decl_check.py [--baseline] [--types] [--implicit] [-j N]

Needs no disc. Every C file is preprocessed with -DNON_MATCHING (a port builds the NON_MATCHING
C) and run through the cc1 the Makefile gives it with `-aux-info`, which lists each function
prototype a translation unit declares (implicit `int f()` declarations and those from headers
included) and each function it defines, with the types as written. An effect overlay's file
gets its overlay's include/effect/params directory, as in the build.

A declaration seen in a file of binary B resolves to a static definition in the same file;
else B's definition; else the definition in a binary loaded under B (its symbol_addrs_path,
main last). From main, a declaration may also resolve to an overlay's definition. Overlays
share load addresses and placeholder names, so the same name in another overlay is another
function. Definitions and calls in src/psxsdk/ are left out: the port replaces the Psy-Q SDK.

Reported (the PS1 build matches either way; a port compiled from src/ does not):
  IMPLICIT  a call with no prototype in scope. gcc 2.7 assumes `int f()`; a modern compiler
            rejects it.
  RETURN    declaration and definition disagree on void, pointer or integer return.
  NPARAMS   different parameter counts (variadic and unprototyped `()` declarations excepted).
  PARAM     a parameter is a pointer on one side and an integer on the other.
  POINTEE   a parameter or return value points at one struct type on one side and another on
            the other, so the two sides read the same memory through different layouts.
  CONFLICT  a declaration and the definition in the same file differ in any type. A modern
            compiler rejects these as conflicting types.
  ERROR     cc1 rejected a file, so its other checks are incomplete.
With --types, integer width and sign differences are listed too (not counted).

What cc1 says about a file is kept in build/portability/aux/, keyed on the preprocessed text,
the cc1 binary and its flags, so a later run only runs cc1 on files whose preprocessed text
changed. --no-cache runs cc1 on every file.

Adapted from ff9-decomp's tools/decl_check.py (CC0).
"""
import argparse
import hashlib
import json
import os
import re
import subprocess
import sys
import tempfile
import threading
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import common  # noqa: E402

ROOT = common.ROOT
CC1 = {"psyq41": "tools/gcc-2.7.2-cdk/cc1", "psyq43": "tools/gcc-2.8.0-psx/cc1"}
CC1_FLAGS = ["-quiet", "-O2", "-G0"]
CACHE = os.path.join(ROOT, "build", "portability", "aux")
USE_CACHE = [True]
AUX = re.compile(r"^/\* (\S+):(\d+):([NOI])([CF]) \*/ (.*?);(?: /\*.*\*/)?$")
INTS = {"char": (8, None), "short": (16, True), "int": (32, True), "long": (32, True),
        "s8": (8, True), "u8": (8, False), "s16": (16, True), "u16": (16, False), "s32": (32, True),
        "u32": (32, False), "u_char": (8, False), "u_short": (16, False), "u_int": (32, False),
        "u_long": (32, False)}


def psyq43_sources():
    text = open(os.path.join(ROOT, "Makefile")).read().replace("\\\n", " ")
    m = re.search(r"^PSYQ43_SRCS\s*:?=(.*)$", text, re.M)
    return set(m.group(1).split()) if m else set()


def translation_units():
    """(source, include dirs) -> set of binaries that build it."""
    units = defaultdict(set)
    for name, b in common.binaries().items():
        for src in b["sources"]:
            units[(src, tuple(b["includes"]))].add(name)
    return units


def run_aux(unit, psyq43, tmp):
    src, includes = unit
    base = os.path.join(tmp, re.sub(r"\W", "_", src + "_".join(includes)))
    cpp = ["cpp", "-E", "-lang-c", "-nostdinc", "-Iinclude", "-DNON_MATCHING"]
    cpp += ["-I" + d for d in includes] + [src, "-o", base + ".i"]
    r = subprocess.run(cpp, cwd=ROOT, capture_output=True, text=True)
    if r.returncode != 0:
        return unit, None, r.stderr.strip().splitlines()[:4]
    cc1 = CC1["psyq43"] if src in psyq43 else CC1["psyq41"]
    with open(base + ".i", "rb") as f:
        key = hashlib.sha1(cc1_hash(cc1).encode() + b"\0" + " ".join(CC1_FLAGS).encode() + b"\0"
                           + f.read()).hexdigest()
    cached = os.path.join(CACHE, key[:2], key + ".json")
    if USE_CACHE[0] and os.path.exists(cached):
        with open(cached) as f:
            lines, errs = json.load(f)
        return unit, lines, errs
    r = subprocess.run([cc1] + CC1_FLAGS + ["-aux-info", base + ".aux", base + ".i", "-o", "/dev/null"],
                       cwd=ROOT, capture_output=True, text=True)
    errs = [l for l in r.stderr.splitlines() if ": " in l and "warning" not in l]
    lines = open(base + ".aux").read().splitlines() if os.path.exists(base + ".aux") else []
    errs = errs[:4] if r.returncode != 0 and errs else None
    if USE_CACHE[0]:
        os.makedirs(os.path.dirname(cached), exist_ok=True)
        # Written under another name first, so a reader never sees half a file.
        part = "%s.%d.%d" % (cached, os.getpid(), threading.get_ident())
        with open(part, "w") as f:
            json.dump([lines, errs], f)
        os.replace(part, cached)
    return unit, lines, errs


def cc1_hash(path, cache={}):
    """The SHA1 of a cc1 binary, so a new compiler doesn't reuse what the old one said."""
    if path not in cache:
        with open(os.path.join(ROOT, path), "rb") as f:
            cache[path] = hashlib.sha1(f.read()).hexdigest()
    return cache[path]


def split_params(s):
    out, depth, cur = [], 0, ""
    for c in s:
        if c == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
            continue
        depth += c in "(["
        depth -= c in ")]"
        cur += c
    if cur.strip():
        out.append(cur.strip())
    return out


def parse_proto(text):
    """'extern void foo (int a, char *b)' -> (name, ret, params or None, variadic, static)."""
    static = text.startswith("static ")
    text = re.sub(r"^(extern|static)\s+", "", text)
    end = len(text) - 1
    while text[end] != ")":
        end -= 1
    depth, i = 0, end
    while i >= 0:
        depth += text[i] == ")"
        depth -= text[i] == "("
        if depth == 0:
            break
        i -= 1
    head, params = text[:i].strip(), text[i + 1:end].strip()
    if head.endswith(")"):
        return None  # a function returning a function pointer
    m = re.match(r"^(.*?)(\w+)$", head)
    if not m:
        return None
    name, ret = m.group(2), m.group(1).strip()
    if params == "/* ??? */":
        return name, ret, None, False, static
    plist = split_params(params)
    variadic = bool(plist) and plist[-1] == "..."
    if variadic:
        plist = plist[:-1]
    if plist == ["void"]:
        plist = []
    return name, ret, plist, variadic, static


def kind(t):
    """A type as written -> void, ptr, struct, ("int", bits, signed) or ("type", name)."""
    t = re.sub(r"\b(const|volatile|register)\b", "", t)
    t = " ".join(t.split())
    if "*" in t or "[" in t or "(" in t:
        return "ptr"
    words = t.split()
    if not words:
        return ("int", 32, True)
    if words == ["void"]:
        return "void"
    if words[0] in ("struct", "union"):
        return "struct"
    if words[0] == "enum":
        return ("int", 32, True)
    signed = False if "unsigned" in words else True if "signed" in words else None
    base = [w for w in words if w not in ("unsigned", "signed")]
    b = base[-1] if base else "int"
    if b in INTS:
        bits, s = INTS[b]
        return ("int", bits, s if signed is None else signed)
    return ("type", b)


def param_type(p):
    """Drop the parameter's name: the last identifier, unless the whole thing is a type."""
    p = re.sub(r"\[[^\]]*\]$", "*", p.strip())
    if "(" in p:
        return "ptr"
    m = re.match(r"^(.*?)(\w+)$", p)
    if m and m.group(1).strip() and m.group(2) not in INTS and m.group(2) != "void":
        return m.group(1)
    return p


SPELLINGS = {"u8": "unsigned char", "s8": "signed char", "u16": "unsigned short", "s16": "short",
             "u32": "unsigned int", "s32": "int", "signed int": "int", "short int": "short",
             "unsigned short int": "unsigned short", "long": "int", "unsigned long": "unsigned int"}


def norm(t):
    """A type with its top-level qualifiers dropped and the integer typedefs spelled out, so that
    `volatile u32` and `unsigned int` compare equal, as they do in a prototype."""
    t = re.sub(r"\s+", " ", re.sub(r"\b(struct|union|const|volatile|register) ", "", t)).strip()
    return SPELLINGS.get(t, t)


def pointee(t):
    """The struct or typedef a pointer type points at, or None for a pointer to void, to an
    integer or to a function, and for anything that isn't a pointer."""
    t = norm(t)
    if "*" not in t or "(" in t:
        return None
    base = norm(t.replace("*", " "))
    if base == "void" or base in INTS or base in SPELLINGS.values() or kind(base) == ("int", 32, True):
        return None
    return base if isinstance(kind(base), tuple) and kind(base)[0] == "type" else None


_COLLECTED = {}


def collect(jobs):
    """Run every translation unit through cc1 and gather what -aux-info says.

    Returns (defs, decls, implicit, errors):
      defs      name -> loc -> [binaries, units, ret, params, variadic, static]
      decls     (loc, name) -> [binaries, units, ret, params, variadic]
      implicit  (source, name) -> {loc}
      errors    [(source, first error lines)]"""
    if "all" not in _COLLECTED:
        _COLLECTED["all"] = _collect(jobs)
    return _COLLECTED["all"]


def _collect(jobs):
    units = translation_units()
    psyq43 = psyq43_sources()
    defs = defaultdict(dict)
    decls = {}
    implicit = defaultdict(set)
    errors = []
    with tempfile.TemporaryDirectory() as tmp, ThreadPoolExecutor(jobs) as pool:
        results = list(pool.map(lambda u: run_aux(u, psyq43, tmp), sorted(units)))
    for unit, lines, err in results:
        if err:
            errors.append((unit[0], err))
        bins = units[unit]
        for line in lines or []:
            m = AUX.match(line)
            if not m:
                continue
            path, ln, style, what, proto = m.groups()
            if path.startswith("/") or "<" in path:
                continue
            p = parse_proto(proto)
            if p is None:
                continue
            name, ret, params, variadic, static = p
            loc = "%s:%s" % (path, ln)
            if style == "I":
                if common.is_sdk(unit[0]):
                    continue
                implicit[(unit[0], name)].add(loc)
            elif what == "F":
                if common.is_sdk(path):
                    continue
                d = defs[name].setdefault(loc, [set(), set(), ret, params, variadic, static])
                d[0] |= bins
                d[1].add(unit)
            else:
                d = decls.setdefault((loc, name), [set(), set(), ret, params, variadic])
                d[0] |= bins
                d[1].add(unit)
    return defs, decls, implicit, errors


def area(path):
    """include/battle/x.h and src/battle/y.c -> battle; a file at the top -> ''."""
    parts = path.split("/")
    return parts[1] if len(parts) > 2 else ""


def resolve(defs, name, binary, tus, loc=None):
    """The definitions a declaration seen in `tus` of `binary` refers to: [(loc, def)]."""
    binaries = common.binaries()
    ds = defs.get(name, {})
    same_file = [(l, d) for l, d in ds.items() if d[5] and d[1] & tus]
    if same_file:
        return same_file
    public = [(l, d) for l, d in ds.items() if not d[5]]
    for pick in [binary] + binaries[binary]["under"][::-1]:
        got = [(l, d) for l, d in public if pick in d[0]]
        if got:
            return got
    # Only main can reach a function in a binary that isn't loaded under it. The overlays
    # share load addresses and placeholder names, so the same name in another overlay is
    # another function.
    if binary != common.MAIN:
        return []
    # main declares some overlay functions through each overlay's own header.
    same = [(l, d) for l, d in public if loc and area(l) == area(loc)]
    return same or public


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--baseline", action="store_true", help="fail only on findings not in the baseline")
    ap.add_argument("--types", action="store_true", help="also list integer width and sign differences")
    ap.add_argument("--implicit", action="store_true", help="list every implicit call site")
    ap.add_argument("-j", type=int, default=os.cpu_count() or 1)
    ap.add_argument("--no-cache", action="store_true", help="run cc1 on every file, ignoring build/portability/aux")
    args = ap.parse_args(argv)
    if args.no_cache:
        USE_CACHE[0] = False

    defs, decls, implicit, errors = collect(args.j)

    findings = []
    seen = set()

    def add(cat, key, detail):
        findings.append(("%s %s" % (cat, key), "%-8s %s" % (cat, detail)))

    for (loc, name), (bins, tus, ret, params, variadic) in sorted(decls.items()):
        for b in sorted(bins):
            for dloc, (dbins, _dtus, dret, dparams, dvar, _st) in resolve(defs, name, b, tus, loc):
                if loc == dloc or (loc, dloc) in seen:
                    continue
                seen.add((loc, dloc))
                dfile, file = dloc.split(":")[0], loc.split(":")[0]
                key = "%s %s %s" % (name, file, dfile)
                where = "%s: decl %s vs def %s" % (name, loc, dloc)
                kr, kd = kind(ret), kind(dret)
                if ((kr == "void") != (kd == "void") or (kr == "ptr") != (kd == "ptr")) \
                        and "struct" not in (kr, kd):
                    typedef = (isinstance(kr, tuple) and kr[0] == "type") or \
                              (isinstance(kd, tuple) and kd[0] == "type")
                    if not typedef or "void" in (kr, kd):
                        add("RETURN", key, "%s: returns '%s' vs '%s'" % (where, ret, dret))
                        continue
                if pointee(ret) and pointee(dret) and pointee(ret) != pointee(dret):
                    add("POINTEE", key, "%s: returns '%s' vs '%s'" % (where, ret, dret))
                if args.types and kr != kd and isinstance(kr, tuple) and isinstance(kd, tuple):
                    print("TYPE     %s: returns '%s' vs '%s'" % (where, ret, dret))
                if params is None or dparams is None or variadic or dvar:
                    continue
                if len(params) != len(dparams):
                    add("NPARAMS", key, "%s: %d vs %d params" % (where, len(params), len(dparams)))
                    continue
                for i, (a, c) in enumerate(zip(params, dparams)):
                    ka, kc = kind(param_type(a)), kind(param_type(c))
                    ints = all(k == "ptr" or (isinstance(k, tuple) and k[0] == "int") for k in (ka, kc))
                    if (ka == "ptr") != (kc == "ptr") and ints:
                        add("PARAM", key + " %d" % (i + 1),
                            "%s: param %d '%s' vs '%s'" % (where, i + 1, a, c))
                    elif ka == kc == "ptr" and pointee(param_type(a)) and pointee(param_type(c)) \
                            and pointee(param_type(a)) != pointee(param_type(c)):
                        add("POINTEE", key + " %d" % (i + 1),
                            "%s: param %d '%s' vs '%s'" % (where, i + 1, a, c))
                    elif args.types and ka != kc and isinstance(ka, tuple) and isinstance(kc, tuple) \
                            and ka[0] == kc[0] == "int":
                        print("TYPE     %s: param %d '%s' vs '%s'" % (where, i + 1, a, c))

    by_name = defaultdict(list)
    for (loc, n2), info in decls.items():
        by_name[n2].append((loc, info))
    for name, ds in defs.items():
        for dloc, (dbins, dtus, dret, dparams, dvar, _st) in ds.items():
            for loc, (bins, tus, ret, params, variadic) in by_name[name]:
                if not (dtus & tus) or loc == dloc or params is None or dparams is None:
                    continue
                a = [norm(param_type(x)) for x in params]
                c = [norm(param_type(x)) for x in dparams]
                if norm(ret) != norm(dret) or a != c or variadic != dvar:
                    add("CONFLICT", "%s %s %s" % (name, loc.split(":")[0], dloc.split(":")[0]),
                        "%s: decl %s vs def %s: '%s (%s)' vs '%s (%s)'" % (
                            name, loc, dloc, norm(ret), ", ".join(a), norm(dret), ", ".join(c)))

    for (src, name), locs in sorted(implicit.items()):
        shown = sorted(locs) if args.implicit else sorted(locs)[:1]
        add("IMPLICIT", "%s %s" % (name, src), "%-32s %3d site(s): %s" % (name, len(locs), " ".join(shown)))

    for src, err in errors:
        add("ERROR", src, "%s: %s" % (src, " / ".join(err)))

    return common.report("decl_check", findings, ["--baseline"] if args.baseline else [])


if __name__ == "__main__":
    sys.exit(main())
