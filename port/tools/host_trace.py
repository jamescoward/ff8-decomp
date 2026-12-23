#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Run the host program and write the functions with no C it reached, in the order it reached
them, as a trace for the agent loop (agent/traces/, docs/port-plan.md task C6).

    host_trace.py --disc DISC [--seconds N] [--out agent/traces/host_boot.txt]
                  [--missing build/port/host/missing.txt] [--program build/port/host/ff8]
                  [-- EXTRA ARGS FOR THE PROGRAM]

Runs the program with --continue-missing, which logs "missing: <name>" the first time the game
calls each function that has no C and then returns 0 from it, until it exits, crashes or has run
N seconds (default 60). Each logged name is the program's name for the function (a binary's
prefix, port/tools/ff8link.py); it is mapped back to the binary and the function through
missing.txt, or, for one the game reached through a data pointer (which missing.txt doesn't list),
through the link's native index (linkinfo.json). An SDK function the port's glue doesn't do yet
(port/sdk/, logged with its file) is left out: it is never the loop's to do. tools/agent/pick.py puts
the functions of host_boot.txt first, in file order, so the agent loop works on what stops the port
next.

A func_XXXXXXXX that no binary in config/ff8.yaml has is code of an overlay that isn't split yet.
The loop can't write its C, so pick.py must not offer it, but it does stop the port: the trace has it
as a comment, in its place in the order, with the binaries that call it.

The first missing function is where the program would stop without --continue-missing; the
ones after it ran with an earlier function returning 0, so they are a guess at what comes next,
not the real path. The trace keeps the order so the guess matters less the further down it is.

A run that entered the game, reached no missing function and didn't stop on an error writes a trace
with no functions. Otherwise, if the program didn't start or reached no missing function it could
name, writes nothing and exits 1. Prints how the run ended and the first lines of the trace.
"""
import argparse
import json
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from ff8link import qualified  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
MISSING_RE = re.compile(r"^missing: (\S+)")
UNSPLIT_RE = re.compile(r"func_[0-9A-F]{8}$")  # a call into an overlay no binary of ours covers


def names(missing_txt, linkinfo):
    """The program's name for each line of missing.txt, then for each function of the native index
    -> (binary, function)."""
    out = {}
    for line in open(missing_txt):
        parts = line.split()
        if len(parts) == 3:
            out.setdefault(qualified(parts[0], parts[1]), (parts[0], parts[1]))
    if os.path.exists(linkinfo):
        for b, fs in json.load(open(linkinfo))["funcs"].items():
            for f in (fs if isinstance(fs, dict) else dict(fs)):
                out.setdefault(qualified(b, f), (b, f))
    return out


def unsplit_callers(path):
    """The function names no binary has -> the binaries that call them, from link_report.py's list."""
    out = {}
    if os.path.exists(path):
        for line in open(path):
            parts = line.split()
            if len(parts) == 2 and UNSPLIT_RE.match(parts[1]):
                out.setdefault(parts[1], []).append(parts[0])
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--disc", required=True)
    ap.add_argument("--seconds", type=int, default=60)
    ap.add_argument("--out", default=os.path.join(ROOT, "agent", "traces", "host_boot.txt"))
    ap.add_argument("--missing", default=os.path.join(ROOT, "build", "port", "host", "missing.txt"))
    ap.add_argument("--program", default=os.path.join(ROOT, "build", "port", "host", "ff8"))
    ap.add_argument("--linkinfo", default=os.path.join(ROOT, "build", "port", "host", "gen", "linkinfo.json"))
    ap.add_argument("--log", help="read this log instead of running the program")
    ap.add_argument("extra", nargs="*")
    args = ap.parse_args()

    if args.log:
        log, ended = open(args.log, errors="replace").read(), "read from %s" % args.log
    else:
        cmd = [args.program, "--disc", args.disc, "--continue-missing"] + args.extra
        try:
            r = subprocess.run(cmd, cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                               timeout=args.seconds)
            log = r.stdout.decode(errors="replace")
            ended = "exited with status %d" % r.returncode
        except subprocess.TimeoutExpired as e:
            log = (e.stdout or b"").decode(errors="replace")
            ended = "still running after %d seconds" % args.seconds
        except OSError as e:
            sys.exit("host_trace.py: can't run %s: %s" % (args.program, e))

    known = names(args.missing, args.linkinfo)
    callers = unsplit_callers(args.missing + ".other.txt")
    order, unknown = [], []
    for line in log.splitlines():
        m = MISSING_RE.match(line)
        if not m:
            continue
        hit = known.get(m.group(1))
        if hit is None and m.group(1) in callers:
            hit = (None, m.group(1))
        if hit is None or "(port/sdk/" in line:
            unknown.append(m.group(1))
        elif hit not in order:
            order.append(hit)

    print("the program %s; it reached %d functions with no C" % (ended, len(order) + len(unknown)))
    unsplit = [f for b, f in order if b is None]
    if unsplit:
        print("in an overlay that config/ff8.yaml doesn't split yet: " + ", ".join(unsplit))
    if unknown:
        # SDK functions PSY-Z doesn't supply yet, or data: not the loop's to do.
        print("not in missing.txt (SDK or data, not the agent loop's): " + ", ".join(unknown[:20]))
    clean = "ff8main: entering the game" in log and "fatal:" not in log and not ended.startswith("exited")
    if not order and not clean:
        print("\n".join(log.splitlines()[-15:]))
        sys.exit(1)
    lines = ["# Functions with no C that the host program reached, in the order it reached them",
             "# (port/tools/host_trace.py; the program %s). Only the first is certain: the" % ended,
             "# rest ran after earlier ones returned 0.",
             "# binary function calls"]
    for b, f in order:
        if b:
            lines.append("%s %s 1" % (b, f))
        else:
            lines.append("# %s: in an overlay that isn't split yet (called from %s)" % (
                f, ", ".join(callers[f])))
    os.makedirs(os.path.dirname(os.path.abspath(args.out)), exist_ok=True)
    with open(args.out, "w") as f:
        f.write("\n".join(lines) + "\n")
    print("wrote %s:" % os.path.relpath(args.out, ROOT))
    print("\n".join(lines[4:14]))


if __name__ == "__main__":
    main()
