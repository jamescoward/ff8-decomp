#!/usr/bin/env python3
"""Pilot: match one function with a cheap model run through pi, reviewed by Opus.

pi does the matching (agent/worker.md is its instructions). Everything after that is
checked here, not trusted: the diff may only touch src/, include/ and the EFFECTS line of
the Makefile, tools/agent/lint.py must pass, and make verify-<binary> must report a match.
A reviewer command (default: Opus through the claude CLI) then reads the diff against
agent/review.md. If review or a check fails, the reasons go back to pi for another round.

Nothing is committed. A function that passes is left in the working tree for a person or
the orchestrator to commit. A function that doesn't pass is reverted, and if the worker
re-split asm/ along the way, asm/ is split again to match the reverted tree. Uncommitted
changes to agent/state.json and agent/pilot.md are allowed and left alone, so the
orchestrator can keep its records between functions.

Usage:
    python3 tools/agent/pi_pilot.py [--key KEY] [--model M] [--rounds N] [--hint TEXT]
                                    [--timeout SECONDS] [--review-cmd CMD | --no-review]
                                    [--record] [--dry-run]

A function pick.py marks "gp_scratch" can't match. For one of those the worker writes a
guarded NON_MATCHING block instead (agent/worker.md, "A $gp scratchpad function"), and
the driver accepts it when the normal build still matches and the NON_MATCHING=1 build
compiles and links.

Exit status: 0 matched (or, for gp_scratch, an accepted NON_MATCHING block), 1 not matched,
2 pi itself failed (its log says why), 3 pi changed git state (moved HEAD or added a
stash). After 3 nothing is reverted: a person, or the orchestrator, has to put the
repository back.

A round also fails if it raises the number of compiler warnings in the function's file.

Each round leaves permuter/_pi/<name>-round<N>.jsonl (pi's whole session),
<name>-round<N>.log (pi's final reply) and, when review ran, <name>-round<N>-review.log.
It also prints what the run cost, as pi and the reviewer report it.

pi comes from npm: npm install -g @earendil-works/pi-coding-agent. It reads the model's
API key from the environment (OPENCODE_API_KEY for the opencode provider).
"""
import argparse
import json
import os
import re
import shlex
import shutil
import subprocess
import sys
import time

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
LOG_DIR = os.path.join(ROOT, "permuter", "_pi")
DEFAULT_MODEL = "opencode/deepseek-v4.1-flash"
DEFAULT_REVIEW_CMD = "claude -p --model opus --output-format json"
ALLOWED_PREFIXES = ("src/", "include/")
AGENT_FILES = ("agent/state.json", "agent/pilot.md")
DIFF_RUNS = 30


def run(cmd, **kw):
    return subprocess.run(cmd, cwd=ROOT, text=True, **kw)


def git_changes():
    """Tracked changes and untracked, non-ignored files, as (status, path)."""
    out = run(["git", "status", "--porcelain", "--untracked-files=all"],
              capture_output=True, check=True).stdout
    return [(line[:2], line[3:]) for line in out.splitlines()]


def read_agent_files():
    """The current contents of AGENT_FILES, None for a missing file."""
    contents = {}
    for path in AGENT_FILES:
        full = os.path.join(ROOT, path)
        contents[path] = open(full, "rb").read() if os.path.exists(full) else None
    return contents


def git_state():
    """HEAD and the stash list, which pi must leave alone."""
    head = run(["git", "rev-parse", "HEAD"], capture_output=True).stdout.strip()
    stash = run(["git", "stash", "list"], capture_output=True).stdout
    return head, stash


def build_binary(item):
    """Rebuild the function's file and verify its binary. Returns (exit status, output)."""
    os.utime(os.path.join(ROOT, item["file"]))
    r = run(["make", "verify-" + item["binary"]], stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT)
    return r.returncode, r.stdout


def count_warnings(item, output):
    return len(re.findall(r"^%s:\d+: warning" % re.escape(item["file"]), output, re.M))


def asm_stamp():
    """Changes whenever make split deletes and rewrites asm/."""
    try:
        st = os.stat(os.path.join(ROOT, "asm"))
    except FileNotFoundError:
        return None
    return (st.st_ino, st.st_mtime_ns)


def pick_function(key):
    out = run(["python3", "tools/agent/pick.py", "next", "--count", "50"],
              capture_output=True, check=True).stdout
    items = json.loads(out)
    if key:
        for item in items:
            if item["key"] == key:
                return item
        sys.exit("pi_pilot: %s is not in the next 50 candidates" % key)
    for item in items:
        if not item["needs_split"]:
            return item
    sys.exit("pi_pilot: no function with split asm available")


def base_c_path(item):
    return os.path.join(ROOT, "permuter", item["name"], "base.c")


def worker_prompt(item, feedback, hint):
    worker_md = open(os.path.join(ROOT, "agent", "worker.md")).read()
    parts = [
        worker_md,
        "## Your function",
        "```json\n%s\n```" % json.dumps(item, indent=1),
        "Budget: at most %d runs of diff.sh. Do not run the permuter." % DIFF_RUNS,
        "Work in the repository you are in. Do not commit. Do not touch agent/, config/ or "
        "tools/, and do not run make split. Finish with the report from the Report section.",
    ]
    if item.get("gp_scratch"):
        parts.append("## This function is gp_scratch\n\nIt reaches the scratchpad through "
                     "`$gp`, so it can't match. Don't try: follow \"A `$gp` scratchpad "
                     "function\" in the worker instructions above and write the guarded "
                     "NON_MATCHING block.")
    if os.path.exists(base_c_path(item)):
        parts.append("## Earlier attempt\n\n`permuter/%s/` already exists from an earlier attempt, "
                     "and its `base.c` holds that attempt's C. Carry on from it: run `diff.sh` on "
                     "it first. Don't run `permute.sh` again, because that replaces `base.c` "
                     "with an empty stub." % item["name"])
    if hint:
        parts.append("## Hint from the orchestrator\n\n" + hint)
    if feedback:
        parts.append("## Feedback from the previous round\n\nAny change you made to src/ or "
                     "include/ is still in the working tree. Fix these problems, then report "
                     "again:\n\n" + feedback)
    return "\n\n".join(parts)


def run_pi(prompt, model, timeout, log_path):
    """Run one pi round. Returns (exit status or None on timeout, cost in dollars).

    pi's JSON events go to a .jsonl next to log_path; log_path gets its final reply, or
    whatever it printed that wasn't JSON when there is no reply.
    """
    cmd = ["pi", "-p", prompt, "--model", model, "--mode", "json", "--no-session"]
    jsonl_path = os.path.splitext(log_path)[0] + ".jsonl"
    with open(jsonl_path, "w") as out:
        try:
            code = run(cmd, stdout=out, stderr=subprocess.STDOUT, timeout=timeout).returncode
        except subprocess.TimeoutExpired:
            code = None
    cost, reply, other = 0.0, "", []
    for line in open(jsonl_path, errors="replace"):
        try:
            event = json.loads(line)
        except ValueError:
            other.append(line.rstrip("\n"))
            continue
        message = event.get("message") if isinstance(event, dict) else None
        if event.get("type") != "message_end" or not isinstance(message, dict):
            continue
        if message.get("role") != "assistant":
            continue
        cost += (message.get("usage") or {}).get("cost", {}).get("total") or 0.0
        text = "".join(c.get("text", "") for c in message.get("content") or []
                       if isinstance(c, dict) and c.get("type") == "text")
        if text.strip():
            reply = text
    with open(log_path, "w") as log:
        log.write((reply or "\n".join(other)) + "\n")
        if code is None:
            log.write("\n[pi_pilot] timed out after %d seconds\n" % timeout)
    return code, cost


def check_scope(agent_files):
    """Return problems with which files changed. Undoes writes outside the allowed set.

    agent_files holds what AGENT_FILES contained before pi ran; they may differ from HEAD,
    but pi must not change them.
    """
    problems = []
    for path, content in agent_files.items():
        full = os.path.join(ROOT, path)
        current = open(full, "rb").read() if os.path.exists(full) else None
        if current == content:
            continue
        problems.append("changed a file outside src/, include/ or the EFFECTS line: " + path)
        if content is None:
            os.remove(full)
        else:
            with open(full, "wb") as f:
                f.write(content)
    for status, path in git_changes():
        if path.startswith(ALLOWED_PREFIXES) or path in AGENT_FILES:
            continue
        if path == "Makefile":
            diff = run(["git", "diff", "-U0", "--", "Makefile"], capture_output=True).stdout
            changed = [l for l in diff.splitlines()
                       if l[:1] in "+-" and not l.startswith(("+++", "---"))]
            if all(re.match(r"[+-]EFFECTS\b", l) for l in changed):
                continue
        problems.append("changed a file outside src/, include/ or the EFFECTS line: " + path)
        if status.strip() == "??":
            os.remove(os.path.join(ROOT, path))
        else:
            run(["git", "checkout", "--", path])
    return problems


def check_match(item, warnings_before):
    """Mechanical checks. Returns a list of problems, empty when everything passes."""
    problems = []
    src = os.path.join(ROOT, item["file"])
    text = open(src, errors="replace").read()
    still_asm = re.search(r'INCLUDE_ASM\([^)]*\b%s\s*\)' % re.escape(item["name"]), text)
    guarded = re.search(r"#ifdef NON_MATCHING", text)
    defined = re.search(r"\b%s\s*\([^;]*\)\s*\{" % re.escape(item["name"]), text)
    if item.get("gp_scratch"):
        if not (still_asm and guarded and defined):
            return ["%s is gp_scratch: write its C in the guarded NON_MATCHING form, with the "
                    "INCLUDE_ASM kept in the #else, in %s" % (item["name"], item["file"])]
    elif still_asm and not guarded:
        return ["%s still has its INCLUDE_ASM in %s; put the matching C there" %
                (item["name"], item["file"])]
    elif still_asm:
        problems.append("the function is only inside a NON_MATCHING block; the pilot wants "
                        "a real match, so keep trying or report stuck")

    lint = run(["python3", "tools/agent/lint.py", "--base", "HEAD"],
               stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    if lint.returncode:
        problems.append("lint errors:\n" + lint.stdout)

    if item.get("gp_scratch"):
        os.utime(src)
        nm = run(["make", "build-" + item["binary"], "NON_MATCHING=1"], stdout=subprocess.PIPE,
                 stderr=subprocess.STDOUT)
        if nm.returncode:
            problems.append("make build-%s NON_MATCHING=1 failed; the C must compile and "
                            "link:\n%s" % (item["binary"],
                                            "\n".join(nm.stdout.splitlines()[-25:])))

    # build_binary touches the file again, so the normal build doesn't reuse an object
    # built with NON_MATCHING.
    code, output = build_binary(item)
    if code:
        problems.append("make verify-%s did not match:\n%s" %
                        (item["binary"], "\n".join(output.splitlines()[-25:])))
    warnings_after = count_warnings(item, output)
    if warnings_after > warnings_before:
        problems.append("compiler warnings in %s went from %d to %d; a warning almost always "
                        "means a wrong type (AGENTS.md, Compiler warnings):\n%s" %
                        (item["file"], warnings_before, warnings_after, "\n".join(
                            l for l in output.splitlines()
                            if l.startswith(item["file"] + ":") and ": warning" in l)))
    return problems


def review(item, review_cmd, log_path):
    """Ask the reviewer to judge the diff. Returns (accepted, reasons, cost in dollars)."""
    diff = run(["git", "diff", "HEAD", "--", "src", "include", "Makefile"],
               capture_output=True).stdout
    lint = run(["python3", "tools/agent/lint.py", "--base", "HEAD"],
               stdout=subprocess.PIPE, stderr=subprocess.STDOUT).stdout
    review_md = open(os.path.join(ROOT, "agent", "review.md")).read()
    prompt = "\n\n".join([
        "You are reviewing a matching decompilation change. The byte match and lint already "
        "passed. Apply the Judgement section of the review rules below, plus AGENTS.md and "
        "CONTRIBUTING.md rules you know of. Do not run commands.",
        review_md,
        "## Function\n\n" + item["key"] + (
            "\n\nThis function is gp_scratch, so the change is a NON_MATCHING block. Judge "
            "it by the NON_MATCHING and `$gp` rules above instead of as a match."
            if item.get("gp_scratch") else ""),
        "## Lint output\n\n" + lint,
        "## Diff\n\n```diff\n" + diff + "\n```",
        "Reply with a first line of exactly `VERDICT: accept` or `VERDICT: reject`. For a "
        "reject, follow with a short list of concrete problems for the worker to fix.",
    ])
    r = run(shlex.split(review_cmd), input=prompt, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    out, cost = r.stdout.strip(), 0.0
    try:
        result = json.loads(out)
        if isinstance(result, dict) and "result" in result:
            out, cost = str(result["result"]).strip(), result.get("total_cost_usd") or 0.0
    except ValueError:
        pass
    with open(log_path, "w") as log:
        log.write(out + "\n")
    m = re.search(r"VERDICT:\s*(accept|reject)", out, re.I)
    if r.returncode or not m:
        return False, "reviewer gave no verdict:\n" + out[-1500:], cost
    return m.group(1).lower() == "accept", out, cost


def revert(stamp):
    """Undo the worker's change. Re-split if asm/ was rewritten from the changed tree."""
    run(["git", "checkout", "--", "src", "include", "Makefile"])
    for status, path in git_changes():
        if status.strip() == "??" and path.startswith(ALLOWED_PREFIXES):
            os.remove(os.path.join(ROOT, path))
    if asm_stamp() != stamp:
        print("asm/ was re-split during the run; splitting again for the reverted tree")
        run(["make", "split"], stdout=subprocess.DEVNULL, stderr=subprocess.STDOUT)


def report_tail(log_path, lines=15):
    if not os.path.exists(log_path):
        return ""
    return "\n".join(open(log_path, errors="replace").read().splitlines()[-lines:])


def record(item, status, model, note):
    run(["python3", "tools/agent/pick.py", "record", item["key"], "--status", status,
         "--model", model.split("/")[-1], "--attempts", "1", "--note", note[:300]],
        stdout=subprocess.DEVNULL)


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--key")
    p.add_argument("--model", default=DEFAULT_MODEL)
    p.add_argument("--rounds", type=int, default=3, help="worker rounds, feedback included")
    p.add_argument("--hint", default="", help="extra guidance added to every round's prompt")
    p.add_argument("--timeout", type=int, default=3600, help="seconds per pi round")
    p.add_argument("--review-cmd", default=DEFAULT_REVIEW_CMD,
                   help="reads the review prompt on stdin, prints a verdict")
    p.add_argument("--no-review", action="store_true")
    p.add_argument("--record", action="store_true", help="write the result to agent/state.json")
    p.add_argument("--dry-run", action="store_true", help="print the prompt and stop")
    args = p.parse_args()

    if not args.dry_run and not shutil.which("pi"):
        sys.exit("pi_pilot: pi is not on PATH")
    if not args.dry_run and [c for c in git_changes() if c[1] not in AGENT_FILES]:
        sys.exit("pi_pilot: the working tree has changes; commit or stash them first")

    item = pick_function(args.key)
    print("function: %s (%s bytes, %s)" % (item["key"], item["size"], item["binary"]))
    if args.dry_run:
        print(worker_prompt(item, "", args.hint))
        return 0

    os.makedirs(LOG_DIR, exist_ok=True)
    agent_files = read_agent_files()
    stamp = asm_stamp()
    git_before = git_state()
    code, output = build_binary(item)
    if code:
        sys.exit("pi_pilot: make verify-%s doesn't match before pi starts" % item["binary"])
    warnings_before = count_warnings(item, output)
    start = time.time()
    feedback, outcome, note = "", "stuck", "no round produced a passing change"
    log = None
    pi_cost = review_cost = 0.0
    for n in range(1, args.rounds + 1):
        log = os.path.join(LOG_DIR, "%s-round%d.log" % (item["name"], n))
        print("round %d: pi %s (log %s)" % (n, args.model, log))
        code, cost = run_pi(worker_prompt(item, feedback, args.hint), args.model, args.timeout,
                            log)
        pi_cost += cost
        if code is None:
            feedback, note = "The last round timed out. Be quicker and report.", "pi timed out"
            continue
        if code != 0:
            outcome, note = "error", "pi exited with status %d in round %d" % (code, n)
            break
        if git_state() != git_before:
            outcome, note = "git", "pi changed HEAD or the stash in round %d" % n
            break

        problems = check_scope(agent_files) + check_match(item, warnings_before)
        if problems:
            feedback = "\n\n".join(problems + ["Your report from that round:\n\n" +
                                                report_tail(log, 40)])
            note = "round %d: %s" % (n, problems[0].splitlines()[0])
            print("  checks failed: " + note)
            continue

        if args.no_review:
            outcome, note = "matched", "matched in round %d, not reviewed" % n
            break
        review_log = os.path.join(LOG_DIR, "%s-round%d-review.log" % (item["name"], n))
        accepted, reasons, cost = review(item, args.review_cmd, review_log)
        review_cost += cost
        if accepted:
            outcome, note = "matched", "matched in round %d" % n
            break
        feedback, note = reasons, "round %d: review rejected" % n
        print("  review rejected")

    elapsed = int(time.time() - start)
    if outcome not in ("matched", "git"):
        revert(stamp)
    if outcome == "matched" and item.get("gp_scratch"):
        outcome, note = "nonmatching", note.replace("matched", "NON_MATCHING block passed")
    print("result: %s after %ds. %s" % (outcome, elapsed, note))
    if log:
        print("last pi output:\n" + report_tail(log))
    print("cost: pi $%.4f, review $%.4f" % (pi_cost, review_cost))
    if outcome == "error":
        print("pi failed, not the function: nothing is recorded.")
        return 2
    if outcome == "git":
        print("pi changed git state, so nothing was reverted. Before the run HEAD was %s and "
              "the stash list was:\n%s" % (git_before[0], git_before[1] or "(empty)"))
        return 3
    if outcome in ("matched", "nonmatching"):
        print("The change is in the working tree, not committed. Review `git diff`.")
    if args.record:
        record(item, outcome, args.model, note)
    return 0 if outcome in ("matched", "nonmatching") else 1


if __name__ == "__main__":
    sys.exit(main())
