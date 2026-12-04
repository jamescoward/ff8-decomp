#!/usr/bin/env python3
"""Run every portability check against its baseline.

    python3 tools/portability/run.py [--source-only] [--all]

Each check finds C that matches the PS1 binary but breaks a native build (see each script's
docstring). A finding fails the run unless its check's baseline, config/portability/<check>.txt,
lists it with the reason it can't be fixed without breaking the match. Fix new findings at the
source instead of adding them to the baseline.

The checks that read the asm need a built tree. --source-only skips them, for runs without the
disc; they are skipped anyway when nothing is built. --all lists every finding, baselined or not,
and doesn't fail.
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
]


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--source-only", action="store_true", help="skip the checks that need a built tree")
    ap.add_argument("--all", action="store_true", help="list every finding, ignoring the baselines")
    args = ap.parse_args()

    built = bool(common.built_binaries())
    failed = []
    for name, needs_build in CHECKS:
        if needs_build and (args.source_only or not built):
            print("%s: skipped, needs a built tree" % name)
            continue
        if importlib.import_module(name).main([] if args.all else ["--baseline"]) and not args.all:
            failed.append(name)
    if failed:
        print("portability checks failed: %s. Fix the new findings in the C (see each check's "
              "docstring in tools/portability/)." % ", ".join(failed))
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
