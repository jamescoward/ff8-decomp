#!/usr/bin/env python3
"""Tests for what pi_pilot.py's review fixer may edit. Needs no game data, model or build.

    python3 tools/agent/test_pi_pilot.py
"""
import os
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pi_pilot  # noqa: E402

EFFECT = {"binary": "effect_007", "file": "src/effect/effect_007_9694.c", "name": "func_801AA188"}
WORLD = {"binary": "world", "file": "src/world/wm_object1.c", "name": "func_800A0000"}
MAIN = {"binary": "main", "file": "src/main.c", "name": "func_80010000"}


class FixScope(unittest.TestCase):
    def test_effect_overlay(self):
        for path in ("src/effect/effect_007.c", "src/effect/effect_007_9694.c",
                     "include/effect/effect_007_9694.h"):
            self.assertTrue(pi_pilot.in_fix_scope(EFFECT, path), path)
        for path in ("include/effect.h", "include/battle.h", "src/effect/effect_020_2830.c",
                     "include/effect/lib/pose.h", "src/battle/bc_object9.c", "Makefile"):
            self.assertFalse(pi_pilot.in_fix_scope(EFFECT, path), path)

    def test_other_binaries(self):
        self.assertTrue(pi_pilot.in_fix_scope(WORLD, "include/world/wm_object1.h"))
        self.assertFalse(pi_pilot.in_fix_scope(WORLD, "include/battle.h"))
        self.assertTrue(pi_pilot.in_fix_scope(MAIN, "include/main.h"))
        self.assertFalse(pi_pilot.in_fix_scope(MAIN, "src/world/wm_object1.c"))

    def test_edit_rules(self):
        self.assertEqual(pi_pilot.fix_edits(EFFECT),
                         "Edit(src/effect/effect_007*) Edit(include/effect/effect_007*) "
                         "Write(src/effect/effect_007*) Write(include/effect/effect_007*)")
        self.assertIn("{edits}", pi_pilot.DEFAULT_FIX_CMD)


class OutsideProblem(unittest.TestCase):
    OWN = "src/effect/effect_007_9694.c"

    def problem(self, before, after, report="Fixed the cast."):
        with tempfile.TemporaryDirectory() as tmp:
            log = os.path.join(tmp, "fix.log")
            with open(log, "w") as f:
                f.write(report + "\n")
            return pi_pilot.outside_problem(EFFECT, before, after, log)

    def test_own_files(self):
        self.assertEqual(self.problem({self.OWN: b"a"}, {self.OWN: b"b"}), "")

    def test_shared_file_the_worker_changed(self):
        before = {self.OWN: b"a", "include/effect.h": b"x"}
        self.assertEqual(self.problem(before, dict(before)), "")
        for after in ({**before, "include/effect.h": b"y"}, {self.OWN: b"a"}):
            self.assertIn("include/effect.h", self.problem(before, after))

    def test_new_and_deleted_files(self):
        self.assertIn("effect_020.c", self.problem({}, {"src/effect/effect_020.c": b""}))
        self.assertIn("effect_020.c", self.problem({}, {"src/effect/effect_020.c": None}))

    def test_reported_finding(self):
        self.assertEqual(self.problem({}, {}, "Left the cast.\noutside_scope: include/effect.h, "
                                              "unk060 as s16"), "include/effect.h, unk060 as s16")


class Attempt(unittest.TestCase):
    """attempt() and do_function() with every step that needs a model or a build faked."""

    def run_function(self, tmp, after):
        files = {"src/effect/effect_007_9694.c": b"match"}
        log = os.path.join(tmp, "func_801AA188-round1-fix.log")

        def fix(*_):
            with open(log, "w") as f:
                f.write("Done.\n")
            return 0, 0.5

        args = mock.Mock(rounds=3, timeout=60, fixes=1, fix_timeout=60, no_review=False, hint="",
                         model="claude/opus", large_model=None)
        item = dict(EFFECT, key="k/func_801AA188", size=100)
        fakes = {
            "LOG_DIR": tmp, "read_agent_files": lambda: {}, "asm_stamp": lambda: None,
            "git_state": lambda: ("head", ""), "originals_stamp": lambda: None,
            "build_binary": lambda i: (0, ""), "warning_counts": lambda o: {},
            "run_pi": mock.Mock(return_value=(0, 1.0, "")),
            "parse_report": lambda path: {"purpose": "It does one small thing.", "best_diff": "0",
                                          "where_stuck": "Not stuck."},
            "worker_prompt": lambda *a: "", "check_scope": lambda f: [],
            "check_match": lambda i, b: ([], False),
            "review": mock.Mock(side_effect=[(False, "a cast", 0.1), (True, "fine", 0.1)]),
            "snapshot": mock.Mock(side_effect=[files, after]), "fix": fix,
            "restore": mock.Mock(), "revert": mock.Mock(), "change_diff": lambda: "the diff",
            "record": mock.Mock(), "log_row": mock.Mock(),
            "commit": mock.Mock(return_value=("abc1234", False)),
        }
        with mock.patch.multiple(pi_pilot, **fakes), mock.patch("builtins.print"):
            summary = pi_pilot.do_function(item, args, 3, pi_pilot.time.time() + 3600, True)
        return summary, files, fakes

    def test_stops_and_records(self):
        with tempfile.TemporaryDirectory() as tmp:
            after = {"src/effect/effect_007_9694.c": b"fixed", "include/effect.h": b"retyped"}
            summary, files, fakes = self.run_function(tmp, after)
            with open(os.path.join(tmp, "func_801AA188-outside.diff")) as f:
                self.assertEqual(f.read(), "the diff")
        self.assertEqual((summary["outcome"], summary["tries"]), ("stuck", 1))
        fakes["restore"].assert_called_once_with(files)
        fakes["revert"].assert_called_once()
        fakes["run_pi"].assert_called_once()
        fakes["commit"].assert_not_called()
        status, note = fakes["record"].call_args[0][1], fakes["record"].call_args[0][5]
        self.assertEqual(status, "stuck")
        self.assertTrue(note.startswith(pi_pilot.OUTSIDE_NOTE), note)
        self.assertIn("include/effect.h", note)

    def test_own_fix_goes_on(self):
        with tempfile.TemporaryDirectory() as tmp:
            summary, _, fakes = self.run_function(tmp, {"src/effect/effect_007_9694.c": b"fixed"})
        self.assertEqual(summary["outcome"], "matched")
        fakes["commit"].assert_called_once()


if __name__ == "__main__":
    unittest.main()
