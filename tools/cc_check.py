#!/usr/bin/env python3
"""Compile every C file to assembly, without the disc, to catch C that doesn't compile.

    python3 tools/cc_check.py [-j N]

Runs cpp and cc1 on every tracked .c under src/, with the compiler and flags the Makefile
gives it (PSYQ43_SRCS, NO_G0_SRCS, G4_SRCS, O0_SRCS). It doesn't assemble or link, so the
asm the C includes isn't needed. That makes it safe to run in CI on any pull request.

Files with NON_MATCHING code are compiled a second time with -DNON_MATCHING. An effect
overlay's file gets its overlay's include/effect/params directory. A shared src/effect/lib
file is compiled with the params directory of each overlay whose config links it, once for
every different effect_params.h among them.
"""
import argparse
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
CC1 = {
    "psyq41": "tools/gcc-2.7.2-cdk/cc1",
    "psyq43": "tools/gcc-2.8.0-psx/cc1",
}


def makefile_lists():
    """The per-file source lists from the Makefile, with line continuations joined."""
    text = open(os.path.join(ROOT, "Makefile")).read().replace("\\\n", " ")
    lists = {}
    for name in ("PSYQ43_SRCS", "NO_G0_SRCS", "G4_SRCS", "O0_SRCS"):
        m = re.search(r"^%s\s*:?=(.*)$" % name, text, re.M)
        lists[name] = set(m.group(1).split()) if m else set()
    return lists


def lib_params_dirs():
    """For each src/effect/lib file, the params directories it has to compile with: those of
    the overlays that list it in config/ff8.yaml, one per different effect_params.h, and no
    directory when an overlay that links it has none."""
    out = {}
    seen = {}
    effect = None
    for line in open(os.path.join(ROOT, "config/ff8.yaml")):
        m = re.match(r"- name: (\S+)", line)
        if m:
            effect = m.group(1)
            continue
        m = re.match(r"\s*- \[0x[0-9A-Fa-f]+, c, (lib/\w+)\]", line)
        if not m or not effect or not effect.startswith("effect_"):
            continue
        path = "src/effect/%s.c" % m.group(1)
        d = os.path.join("include/effect/params", effect)
        header = os.path.join(ROOT, d, "effect_params.h")
        text = open(header).read() if os.path.exists(header) else None
        if text not in seen.setdefault(path, set()):
            seen[path].add(text)
            out.setdefault(path, []).append([d] if text is not None else [])
    return out


def jobs_for(path, lists, lib_dirs):
    """Each (cc1, flags, include dirs, defines) a file has to compile under."""
    cc1 = CC1["psyq43"] if path in lists["PSYQ43_SRCS"] else CC1["psyq41"]
    if path in lists["O0_SRCS"]:
        flags = ["-O0", "-G0"]
    elif path in lists["G4_SRCS"]:
        flags = ["-O2", "-G4"]
    elif path in lists["NO_G0_SRCS"]:
        flags = ["-O2"]
    else:
        flags = ["-O2", "-G0"]

    if path.startswith("src/effect/lib/"):
        includes = lib_dirs.get(path, [[]])
    else:
        m = re.match(r"(effect_\d+)", os.path.basename(path))
        own = os.path.join("include/effect/params", m.group(1)) if m else None
        includes = [[own] if own and os.path.isdir(os.path.join(ROOT, own)) else []]

    defines = [[]]
    if "NON_MATCHING" in open(os.path.join(ROOT, path), errors="replace").read():
        defines.append(["-DNON_MATCHING"])

    return [(cc1, flags, inc, d) for inc in includes for d in defines]


def compile_one(path, cc1, flags, includes, defines):
    with tempfile.TemporaryDirectory() as tmp:
        i_file = os.path.join(tmp, "x.i")
        cpp = ["cpp", "-E", "-lang-c", "-nostdinc", "-Iinclude"]
        cpp += ["-I" + d for d in includes] + defines + [path, "-o", i_file]
        r = subprocess.run(cpp, cwd=ROOT, capture_output=True, text=True)
        if r.returncode == 0:
            r = subprocess.run([cc1, "-quiet", *flags, i_file, "-o", os.path.join(tmp, "x.s")],
                               cwd=ROOT, capture_output=True, text=True)
        if r.returncode != 0:
            what = " ".join(["-I" + d for d in includes] + defines)
            return "%s %s\n%s" % (path, what, (r.stderr or r.stdout).strip())
    return None


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("-j", type=int, default=os.cpu_count() or 1)
    args = ap.parse_args()

    files = subprocess.run(["git", "ls-files", "src/*.c"], cwd=ROOT, capture_output=True,
                           text=True, check=True).stdout.split()
    lists = makefile_lists()
    lib_dirs = lib_params_dirs()

    work = [(f, *job) for f in files for job in jobs_for(f, lists, lib_dirs)]
    with ThreadPoolExecutor(max_workers=args.j) as pool:
        failures = [r for r in pool.map(lambda w: compile_one(*w), work) if r]

    for f in failures:
        print(f, end="\n\n")
    print("cc_check: %d files, %d compiles, %d failed" % (len(files), len(work), len(failures)))
    sys.exit(1 if failures else 0)


if __name__ == "__main__":
    main()
