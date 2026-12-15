#!/usr/bin/env python3
"""Run every portability check against its baseline.

    python3 tools/portability/run.py [--source-only] [--bin NAME] [--all]

Each check finds C that matches the PS1 binary but breaks a native build (see each script's
docstring). A finding fails the run unless its check's baseline, config/portability/<check>.txt,
lists it with the reason it can't be fixed without losing the match (agent/review.md). A line
whose reason says anything else is older than that rule and still waits for its fix or its
reason. Fix new findings in the C instead of adding them to the baseline, and remove a baseline
line once its finding is fixed.

The checks that read the asm need a built tree. --source-only skips them, for runs without the
disc. Without it, a tree with nothing built fails the run, so a missing build can't pass for
a clean one. --bin limits them to one binary (and the
ones it loads), which is much faster with every effect overlay built; the agent loop uses it for
the binary it works on. --all lists every finding, baselined or not, and doesn't fail.
"""
import argparse
import importlib
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import common  # noqa: E402

# (module, needs built ELFs)
CHECKS = [
    ("arg_order", False),
    ("decl_check", False),
    ("narrow_args", False),
    ("void_returns", True),
    ("arg_check", True),
]


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--source-only", action="store_true", help="skip the checks that need a built tree")
    ap.add_argument("--bin", help="limit the checks that need a built tree to this binary")
    ap.add_argument("--all", action="store_true", help="list every finding, ignoring the baselines")
    args = ap.parse_args()

    if not args.source_only and not common.built_binaries():
        print("portability checks failed: nothing is built, so the checks that read the asm "
              "can't run. Build first (make verify), or pass --source-only.")
        return 1
    failed = []
    for name, needs_build in CHECKS:
        if needs_build and args.source_only:
            print("%s: skipped, needs a built tree" % name)
            continue
        argv = [] if args.all else ["--baseline"]
        if needs_build and args.bin:
            argv += ["--bin", args.bin]
        if importlib.import_module(name).main(argv) and not args.all:
            failed.append(name)
    if failed:
        print("portability checks failed: %s. Fix the new findings in the C (see each check's "
              "docstring in tools/portability/)." % ", ".join(failed))
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
