#!/usr/bin/env python3
"""Pilot: match one function with a cheap model run through pi, reviewed by Opus.

pi does the matching (agent/worker.md is its instructions). Everything after that is
checked here, not trusted: the diff may only touch src/, include/ and the EFFECTS line of
the Makefile, tools/agent/lint.py must pass, make verify-<binary> must report a match, and
tools/portability/run.py must find nothing outside its baselines.
A reviewer command (default: Opus through the claude CLI) then reads the diff against
agent/review.md. If review or a check fails, the reasons go back to pi for another round.
When review rejects a change that already matches, a fixer (default: Opus through the
claude CLI, allowed to edit src/ and include/ and to build, lint and diff) first tries to
apply the findings itself, once per driver run (--fixes). Its version goes through the
same checks and review; if it fails the checks, the worker's version is put back.

By default nothing is committed: a function that passes is left in the working tree. With
--commit, a pass is committed (staged by name, no attribution lines) and the result goes
into agent/state/<binary>.json and a row of the run's log, agent/runs/<branch>.md, which
are left uncommitted. --batch N
does that for up to N functions in a row, picked by pick.py (from one lane with --lane),
with two driver runs each by
default (the second carries on from pi's base.c). A function that doesn't pass is reverted,
and if the worker re-split asm/ along the way, asm/ is split again to match the reverted
tree. Uncommitted changes under agent/state/ and agent/runs/ are allowed, so the
orchestrator can keep its records between functions.

Usage:
    python3 tools/agent/pi_pilot.py [--key KEY] [--model M] [--rounds N] [--tries N]
                                    [--hint TEXT] [--timeout SECONDS] [--function-minutes M]
                                    [--review-cmd CMD | --no-review] [--fixes N]
                                    [--fix-timeout SECONDS] [--fix-cmd CMD]
                                    [--commit | --record]
                                    [--dry-run]
    python3 tools/agent/pi_pilot.py --batch N [--lane L] [--max-minutes M] [same options, no --key]

A batch prints a table of results and writes permuter/_pi/batch-<time>.json. A commit that
touches a header every effect overlay includes is marked "shared header": the run then needs
make verify EFFECTS=all before it ends.

A function pick.py marks "gp_scratch" can't match. For one of those the worker writes a
guarded NON_MATCHING block instead (agent/worker.md, "A $gp scratchpad function"), and
the driver accepts it when the normal build still matches and the NON_MATCHING=1 build
compiles and links.

A function pick.py marks "port_c" is on the native port's path and large, or stuck before.
The worker tries a short match and, failing that, writes the same guarded NON_MATCHING block
(agent/worker.md, "A port_c function"). The driver accepts either: a match as usual, or a
block under the same checks as a gp_scratch one, tools/portability/equiv.py included.

Exit status: 0 matched (or, for gp_scratch and port_c, an accepted NON_MATCHING block), 1 not matched,
2 pi or a request to the model failed (its log says why), 3 pi changed git state (moved
HEAD or added a stash). After 3 nothing is reverted: a person, or the orchestrator, has to
put the repository back.

A round also fails if it raises the number of compiler warnings in the function's file.

Each round leaves permuter/_pi/<name>-round<N>.jsonl (pi's whole session),
<name>-round<N>.log (pi's final reply) and, when review ran, <name>-round<N>-review.log.
It also prints what the run cost, as pi and the reviewer report it.

pi comes from npm: npm install -g @earendil-works/pi-coding-agent. It reads the model's
API key from the environment (OPENCODE_API_KEY for the opencode-go provider).
"""
import argparse
import json
import os
import re
import shlex
import shutil
import signal
import subprocess
import sys
import time

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
LOG_DIR = os.path.join(ROOT, "permuter", "_pi")
DEFAULT_MODEL = "opencode-go/deepseek-v4.1-flash"
# No tools, MCP servers or Claude Code system prompt: the reviewer only reads the diff, and
# its instructions come from the file the driver writes ({system}).
DEFAULT_REVIEW_CMD = ("claude -p --model opus --output-format json --tools '' "
                      "--strict-mcp-config --no-session-persistence --system-prompt-file {system}")
# The fixer edits src/ and include/ and may build, lint and diff, nothing else.
DEFAULT_FIX_CMD = ("claude -p --model opus --output-format json --strict-mcp-config "
                   "--no-session-persistence --tools Read,Edit,Write,Grep,Glob,Bash "
                   "--permission-mode dontAsk --allowedTools 'Read Grep Glob "
                   "Edit(src/**) Edit(include/**) Write(src/**) Write(include/**) "
                   "Bash(make verify-*) Bash(python3 tools/agent/lint.py*) "
                   "Bash(python3 tools/portability/run.py*) "
                   "Bash(python3 tools/diff_func.py*) Bash(git diff*)' "
                   "--system-prompt-file {system}")
ALLOWED_PREFIXES = ("src/", "include/")
# The driver writes records here; pi must not.
AGENT_DIRS = ("agent/state/", "agent/runs/")
DIFF_RUNS = 30
# A port_c function tries for a match with this many diff.sh runs before writing NON_MATCHING C.
PORT_C_DIFF_RUNS = 12


def run(cmd, **kw):
    return subprocess.run(cmd, cwd=ROOT, text=True, **kw)


def descendants(pid):
    """Every process started under pid, children first, from /proc."""
    children = {}
    for entry in os.listdir("/proc"):
        if not entry.isdigit():
            continue
        try:
            stat = open("/proc/%s/stat" % entry).read()
        except OSError:
            continue
        # The command name in field 2 can hold spaces, so split after its closing bracket.
        ppid = int(stat[stat.rindex(")") + 2:].split()[1])
        children.setdefault(ppid, []).append(int(entry))
    out, todo = [], [pid]
    while todo:
        for child in children.get(todo.pop(), []):
            out.append(child)
            todo.append(child)
    return out


def run_tree(cmd, timeout, input=None, **kw):
    """Run cmd, with input on its stdin if given. Returns its exit status, or None when
    it ran out of time and it and every process it started were killed."""
    if input is not None:
        kw["stdin"] = subprocess.PIPE
    proc = subprocess.Popen(cmd, cwd=ROOT, text=True, **kw)
    try:
        if input is not None:
            proc.stdin.write(input)
            proc.stdin.close()
        return proc.wait(timeout=timeout)
    except subprocess.TimeoutExpired:
        # Agents run their tools in shells of their own, so killing the agent alone would
        # leave a build it started (a make full, say) rewriting asm/ and build/.
        for pid in [proc.pid] + descendants(proc.pid):
            try:
                os.kill(pid, signal.SIGKILL)
            except ProcessLookupError:
                pass
        proc.wait()
        return None


def git_changes():
    """Tracked changes and untracked, non-ignored files, as (status, path)."""
    out = run(["git", "status", "--porcelain", "--untracked-files=all"],
              capture_output=True, check=True).stdout
    return [(line[:2], line[3:]) for line in out.splitlines()]


def is_agent_file(path):
    return path.startswith(AGENT_DIRS)


def read_agent_files():
    """The current contents of every file under AGENT_DIRS."""
    contents = {}
    for d in AGENT_DIRS:
        full = os.path.join(ROOT, d)
        if not os.path.isdir(full):
            continue
        for fn in sorted(os.listdir(full)):
            path = d + fn
            contents[path] = open(os.path.join(ROOT, path), "rb").read()
    return contents


def run_log_path():
    """agent/runs/<branch>.md: one log per run, so runs in different lanes don't edit
    the same file."""
    branch = run(["git", "rev-parse", "--abbrev-ref", "HEAD"], capture_output=True).stdout.strip()
    name = re.sub(r"[^A-Za-z0-9._-]", "-", branch) or "detached"
    return os.path.join(ROOT, "agent", "runs", name + ".md")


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
    cmd = ["python3", "tools/agent/pick.py", "next", "--count", "50"]
    if key:
        cmd += ["--key", key, "--include-suspects"]
    items = json.loads(run(cmd, capture_output=True, check=True).stdout)
    if key:
        if not items:
            sys.exit("pi_pilot: %s is not in the backlog, or is already matched or in progress" % key)
        return items[0]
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
    elif item.get("port_c"):
        parts.append("## This function is port_c\n\nThe native port is waiting for its C. "
                     "Follow \"A port_c function\" in the worker instructions above: try for "
                     "a match with at most %d runs of diff.sh, and if it doesn't match, write "
                     "complete C that behaves the same as the guarded NON_MATCHING block."
                     % PORT_C_DIFF_RUNS)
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


def read_session(jsonl_path):
    """Read pi's JSON events. Returns (cost in dollars, final reply, lines that weren't JSON,
    the model's error message if pi's last answer from the model was an error, else "")."""
    cost, reply, other, error = 0.0, "", [], ""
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
        # pi exits with status 0 when a request to the model fails (no credit, a usage
        # limit, an unknown model), so the failure only shows here.
        if message.get("stopReason") == "error":
            error = message.get("errorMessage") or "unknown error"
        else:
            error = ""
        text = "".join(c.get("text", "") for c in message.get("content") or []
                       if isinstance(c, dict) and c.get("type") == "text")
        if text.strip():
            reply = text
    return cost, reply, other, error


def run_pi(prompt, model, timeout, log_path):
    """Run one pi round. Returns (exit status or None on timeout, cost in dollars, the
    model's error message or "").

    pi's JSON events go to a .jsonl next to log_path; log_path gets its final reply, or
    whatever it printed that wasn't JSON when there is no reply.
    """
    cmd = ["pi", "-p", prompt, "--model", model, "--mode", "json", "--no-session"]
    jsonl_path = os.path.splitext(log_path)[0] + ".jsonl"
    with open(jsonl_path, "w") as out:
        # pi reads stdin to the end before it starts, so an inherited stdin that never
        # closes would leave it waiting until the timeout.
        code = run_tree(cmd, timeout, stdin=subprocess.DEVNULL, stdout=out,
                        stderr=subprocess.STDOUT)
    cost, reply, other, error = read_session(jsonl_path)
    with open(log_path, "w") as log:
        log.write((reply or "\n".join(other)) + "\n")
        if code is None:
            log.write("\n[pi_pilot] timed out after %d seconds\n" % timeout)
        if error:
            log.write("\n[pi_pilot] the model request failed: %s\n" % error)
    return code, cost, error


def check_scope(agent_files):
    """Return problems with which files changed. Undoes writes outside the allowed set.

    agent_files holds what the files under AGENT_DIRS contained before pi ran; they may
    differ from HEAD, but pi must not change them.
    """
    problems = []
    for path in set(read_agent_files()) - set(agent_files):
        problems.append("changed a file outside src/, include/ or the EFFECTS line: " + path)
        os.remove(os.path.join(ROOT, path))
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
        if path.startswith(ALLOWED_PREFIXES) or is_agent_file(path):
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


def nonmatching_block(item):
    """Whether the function's file has its C in a guarded NON_MATCHING block, with the
    INCLUDE_ASM kept for the normal build."""
    text = open(os.path.join(ROOT, item["file"]), errors="replace").read()
    still_asm = re.search(r'INCLUDE_ASM\([^)]*\b%s\s*\)' % re.escape(item["name"]), text)
    guarded = re.search(r"#ifdef NON_MATCHING", text)
    defined = re.search(r"\b%s\s*\([^;]*\)\s*\{" % re.escape(item["name"]), text)
    return bool(still_asm and guarded and defined), bool(still_asm), bool(defined)


def check_match(item, warnings_before):
    """Mechanical checks. Returns a list of problems, empty when everything passes."""
    problems = []
    src = os.path.join(ROOT, item["file"])
    block, still_asm, defined = nonmatching_block(item)
    if item.get("gp_scratch"):
        if not block:
            return ["%s is gp_scratch: write its C in the guarded NON_MATCHING form, with the "
                    "INCLUDE_ASM kept in the #else, in %s" % (item["name"], item["file"])]
    elif still_asm and not defined:
        return ["%s still has its INCLUDE_ASM in %s; put the matching C there%s" %
                (item["name"], item["file"],
                 ", or the guarded NON_MATCHING block" if item.get("port_c") else "")]
    elif still_asm and not (item.get("port_c") and block):
        problems.append("the function is only inside a NON_MATCHING block; the pilot wants "
                        "a real match, so keep trying or report stuck")

    lint = run(["python3", "tools/agent/lint.py", "--base", "HEAD"],
               stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    if lint.returncode:
        problems.append("lint errors:\n" + lint.stdout)

    if block:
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
    elif block:
        # Needs the normal build: it takes the original from the built ELF.
        eq = run(["python3", "tools/portability/equiv.py", item["file"], "--func", item["name"],
                  "--bin", item["binary"], "-v"], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        if eq.returncode:
            problems.append("tools/portability/equiv.py finds the C behaving differently from "
                            "the asm, or its trials too thin to say (`weak`: see its docstring, "
                            "Evidence):\n%s" % eq.stdout)
    port = run(["python3", "tools/portability/run.py", "--bin", item["binary"]],
               stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    if port.returncode:
        problems.append("the portability checks found new problems; fix them in the C, as each "
                        "check's docstring in tools/portability/ says:\n%s" %
                        "\n".join(l for l in port.stdout.splitlines() if not l.startswith("not found")))
    warnings_after = count_warnings(item, output)
    if warnings_after > warnings_before:
        problems.append("compiler warnings in %s went from %d to %d; a warning almost always "
                        "means a wrong type (AGENTS.md, Compiler warnings):\n%s" %
                        (item["file"], warnings_before, warnings_after, "\n".join(
                            l for l in output.splitlines()
                            if l.startswith(item["file"] + ":") and ": warning" in l)))
    return problems


def review_system_prompt():
    """The reviewer's fixed instructions, written to a file. They are the same text every
    time, so reviews close together reuse the prompt cache."""
    parts = ["You review changes to a matching decompilation of Final Fantasy VIII. The byte "
             "match, lint and the warning count are checked before you see a change. Judge "
             "it against the project rules below: AGENTS.md, CONTRIBUTING.md and "
             "agent/review.md, which has the Judgement list. You can't run commands, so "
             "judge from the diff."]
    for path in ("AGENTS.md", "CONTRIBUTING.md", "agent/review.md"):
        parts.append("# %s\n\n%s" % (path, open(os.path.join(ROOT, path)).read()))
    parts.append("Reply with a first line of exactly `VERDICT: accept` or `VERDICT: reject`. "
                 "Keep the rest short. After an accept, write nothing more unless a person "
                 "really needs to look at something, and then at most three lines; don't list "
                 "checks for someone else to make. After a reject, list at most eight "
                 "concrete problems for the worker to fix.")
    path = os.path.join(LOG_DIR, "review-system.txt")
    with open(path, "w") as f:
        f.write("\n\n".join(parts))
    return path


def review(item, review_cmd, log_path):
    """Ask the reviewer to judge the diff. Returns (accepted, reasons, cost in dollars)."""
    diff = run(["git", "diff", "HEAD", "--", "src", "include", "Makefile"],
               capture_output=True).stdout
    block = nonmatching_block(item)[0]
    lint = run(["python3", "tools/agent/lint.py", "--base", "HEAD"],
               stdout=subprocess.PIPE, stderr=subprocess.STDOUT).stdout
    prompt = "\n\n".join([
        "## Function\n\n" + item["key"] + (
            "\n\nThis function is gp_scratch, so the change is a NON_MATCHING block. Judge "
            "it by the NON_MATCHING and `$gp` rules instead of as a match."
            if item.get("gp_scratch") else
            "\n\nThis function is port_c (on the native port's path), and the change is a "
            "NON_MATCHING block: tools/portability/equiv.py has already agreed. Judge it by "
            "the NON_MATCHING rules for port_c functions instead of as a match."
            if block else ""),
        "## Lint output\n\n" + lint,
        "## Diff\n\n```diff\n" + diff + "\n```",
    ])
    cmd = [a.replace("{system}", review_system_prompt()) for a in shlex.split(review_cmd)]
    r = run(cmd, input=prompt, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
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


def fix_system_prompt():
    parts = ["You fix review findings in a matching decompilation of Final Fantasy VIII. A "
             "worker wrote C that compiles to exactly the original bytes, and a reviewer "
             "rejected it for breaking project rules. Change the C so that it keeps every "
             "rule below and still matches. The project rules are AGENTS.md, "
             "CONTRIBUTING.md and agent/review.md:"]
    for path in ("AGENTS.md", "CONTRIBUTING.md", "agent/review.md"):
        parts.append("# %s\n\n%s" % (path, open(os.path.join(ROOT, path)).read()))
    parts.append(
        "How to work:\n"
        "- Edit only files under src/ and include/. Keep the change to what the findings "
        "ask for.\n"
        "- After each change run `make verify-<binary>`; it must report Match for that "
        "binary. Run `python3 tools/agent/lint.py --base HEAD`; it must report no errors. "
        "Run `python3 tools/portability/run.py --bin <binary>`; it must report no new "
        "findings.\n"
        "- Don't run git commands other than `git diff`, and don't run make full or make "
        "split.\n"
        "- If a finding can't be fixed without losing the match, leave it as it is and "
        "say why.\n"
        "- Finish with a short report: each finding, and whether you fixed it.")
    path = os.path.join(LOG_DIR, "fix-system.txt")
    with open(path, "w") as f:
        f.write("\n\n".join(parts))
    return path


def snapshot():
    """The worker's change under src/, include/ and the Makefile, to put back later."""
    files = {}
    for status, path in git_changes():
        if path.startswith(ALLOWED_PREFIXES) or path == "Makefile":
            full = os.path.join(ROOT, path)
            files[path] = open(full, "rb").read() if os.path.exists(full) else None
    return files


def restore(files):
    run(["git", "checkout", "--", "src", "include", "Makefile"])
    for status, path in git_changes():
        if status.strip() == "??" and path.startswith(ALLOWED_PREFIXES):
            os.remove(os.path.join(ROOT, path))
    for path, content in files.items():
        full = os.path.join(ROOT, path)
        if content is None:
            if os.path.exists(full):
                os.remove(full)
            continue
        os.makedirs(os.path.dirname(full), exist_ok=True)
        with open(full, "wb") as f:
            f.write(content)


def fix(item, findings, fix_cmd, timeout, log_path):
    """Have the fixer apply a reviewer's findings to a change that matches. Returns
    (exit status or None on timeout, cost in dollars). The caller checks the result."""
    prompt = "\n\n".join([
        "## Function\n\n%s in %s (binary %s, so run `make verify-%s` and "
        "`python3 tools/portability/run.py --bin %s`)" % (
            item["name"], item["file"], item["binary"], item["binary"], item["binary"]),
        "## Review findings\n\n" + findings,
        "## The change so far\n\n```diff\n" + run(
            ["git", "diff", "HEAD", "--", "src", "include", "Makefile"],
            capture_output=True).stdout + "\n```",
    ])
    cmd = [a.replace("{system}", fix_system_prompt()) for a in shlex.split(fix_cmd)]
    out_path = os.path.splitext(log_path)[0] + ".json"
    with open(out_path, "w") as out:
        code = run_tree(cmd, timeout, input=prompt, stdout=out, stderr=subprocess.STDOUT)
    text, cost = open(out_path, errors="replace").read().strip(), 0.0
    try:
        result = json.loads(text)
        if isinstance(result, dict) and "result" in result:
            text, cost = str(result["result"]).strip(), result.get("total_cost_usd") or 0.0
    except ValueError:
        pass
    with open(log_path, "w") as log:
        log.write(text + "\n")
        if code is None:
            log.write("\n[pi_pilot] the fixer timed out after %d seconds\n" % timeout)
    return code, cost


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


def parse_report(log_path):
    """The fields of pi's report (agent/worker.md, Report), as a dict of strings."""
    fields = {}
    for line in report_tail(log_path, 60).splitlines():
        m = re.match(r"\s*(key|result|diff_runs|best_diff|complete_c|where_stuck|purpose|"
                     r"files|shared_headers):\s*(.*)", line)
        if m:
            fields[m.group(1)] = m.group(2).strip()
    return fields


def attempt(item, args, model, hint, deadline):
    """One driver run on one function: up to args.rounds pi rounds, each checked and, if it
    passes, reviewed. Reverts a change that doesn't pass, except after a git change.

    Returns a dict: outcome (matched, nonmatching, stuck, error or git), note, costs, the
    number of review rejections and lint failures, pi's last report, and git state before.
    """
    os.makedirs(LOG_DIR, exist_ok=True)
    agent_files = read_agent_files()
    stamp = asm_stamp()
    git_before = git_state()
    code, output = build_binary(item)
    if code:
        sys.exit("pi_pilot: make verify-%s doesn't match before pi starts" % item["binary"])
    warnings_before = count_warnings(item, output)
    res = {"outcome": "stuck", "note": "no round produced a passing change", "pi_cost": 0.0,
           "review_cost": 0.0, "rejections": 0, "lint_failures": 0, "diff_runs": [], "fixes": 0,
           "report": {}, "log": None, "git_before": git_before, "model": model, "hint": hint}
    feedback = ""
    for n in range(1, args.rounds + 1):
        left = deadline - time.time()
        if left < 120:
            res["note"] = "out of time before round %d" % n
            break
        log = os.path.join(LOG_DIR, "%s-round%d.log" % (item["name"], n))
        res["log"] = log
        print("round %d: pi %s (log %s)" % (n, model, log), flush=True)
        code, cost, error = run_pi(worker_prompt(item, feedback, hint), model,
                                   int(min(args.timeout, left)), log)
        res["pi_cost"] += cost
        report = parse_report(log)
        if report:
            res["report"] = report
            res["diff_runs"].append(report.get("diff_runs", "?"))
        if error and code is not None:
            res["outcome"] = "error"
            res["note"] = "the model request failed in round %d: %s" % (n, error[:300])
            break
        if code is None:
            feedback = "The last round timed out. Be quicker and report."
            res["note"] = "pi timed out in round %d" % n
            continue
        if code != 0:
            res["outcome"], res["note"] = "error", "pi exited with status %d in round %d" % (code, n)
            break
        if git_state() != git_before:
            res["outcome"], res["note"] = "git", "pi changed HEAD or the stash in round %d" % n
            break

        problems = check_scope(agent_files) + check_match(item, warnings_before)
        if problems:
            if any(p.startswith("lint errors") for p in problems):
                res["lint_failures"] += 1
            feedback = "\n\n".join(problems + ["Your report from that round:\n\n" +
                                                report_tail(log, 40)])
            res["note"] = "round %d: %s" % (n, problems[0].splitlines()[0])
            print("  checks failed: " + res["note"], flush=True)
            continue

        if args.no_review:
            res["outcome"], res["note"] = "matched", "matched in round %d, not reviewed" % n
            break
        review_log = os.path.join(LOG_DIR, "%s-round%d-review.log" % (item["name"], n))
        accepted, reasons, cost = review(item, args.review_cmd, review_log)
        res["review_cost"] += cost
        if accepted:
            res["outcome"], res["note"] = "matched", "matched in round %d" % n
            res["review"] = reasons
            break
        res["rejections"] += 1
        feedback, res["note"] = reasons, "round %d: review rejected" % n
        print("  review rejected", flush=True)

        # The bytes already match, and review often rejects such a change for rules a
        # worker this size keeps missing (a prototype in the wrong header, a union instead
        # of casts). Opus fixes those in a few lines, so let it try before pi does.
        left = deadline - time.time()
        if (item.get("gp_scratch") or nonmatching_block(item)[0] or res["fixes"] >= args.fixes
                or left < 300):
            continue
        res["fixes"] += 1
        before = snapshot()
        fix_log = os.path.join(LOG_DIR, "%s-round%d-fix.log" % (item["name"], n))
        print("  Opus fixing the review findings (log %s)" % fix_log, flush=True)
        code, cost = fix(item, reasons, args.fix_cmd, int(min(args.fix_timeout, left)), fix_log)
        res["review_cost"] += cost
        if git_state() != git_before:
            res["outcome"], res["note"] = "git", "the fixer changed HEAD or the stash in round %d" % n
            break
        problems = (check_scope(agent_files) + check_match(item, warnings_before) if code == 0
                    else ["the fixer %s" % ("timed out" if code is None else
                                            "exited with status %d" % code)])
        if problems:
            print("  fix failed the checks: " + problems[0].splitlines()[0], flush=True)
            restore(before)
            continue
        review_log = os.path.join(LOG_DIR, "%s-round%d-fix-review.log" % (item["name"], n))
        accepted, reasons, cost = review(item, args.review_cmd, review_log)
        res["review_cost"] += cost
        if accepted:
            res["outcome"] = "matched"
            res["note"] = "matched in round %d after Opus fixed the review findings" % n
            res["review"], res["fixed"] = reasons, fix_log
            break
        res["rejections"] += 1
        print("  review rejected the fix too", flush=True)
        feedback = ("Opus has already applied some of the review findings; the working tree "
                    "has its version. The review of that version found:\n\n" + reasons)

    if res["outcome"] not in ("matched", "git"):
        revert(stamp)
    if res["outcome"] == "matched" and nonmatching_block(item)[0]:
        res["outcome"] = "nonmatching"
        res["note"] = res["note"].replace("matched", "NON_MATCHING block passed")
    return res


def unit_of(item):
    return os.path.splitext(os.path.basename(item["file"]))[0]


SHARED_HEADERS = re.compile(r"include/(battle\.h|effect\.h|common\.h|battle/[^/]+\.h|"
                            r"effect/lib/[^/]+\.h)$")


def commit(item, outcome):
    """Commit the passing change, staged by name. Returns (sha, touches a shared header)."""
    paths = [path for status, path in git_changes()
             if path.startswith(ALLOWED_PREFIXES) or path == "Makefile"]
    if outcome == "nonmatching":
        subject = "Add NON_MATCHING C for %s" % item["name"]
    else:
        subject = "Decompile %s in %s" % (item["name"], unit_of(item))
    run(["git", "add", "--"] + paths, check=True)
    run(["git", "commit", "-q", "-m", subject], check=True)
    sha = run(["git", "rev-parse", "--short", "HEAD"], capture_output=True).stdout.strip()
    return sha, any(SHARED_HEADERS.search(p) for p in paths)


def record(item, status, model, attempts, best, note, hint):
    cmd = ["python3", "tools/agent/pick.py", "record", item["key"], "--status", status,
           "--model", model.split("/")[-1], "--attempts", str(attempts), "--note", note[:300]]
    if hint:
        cmd.append("--hint")
    if best is not None:
        cmd += ["--best", str(best)]
    run(cmd, stdout=subprocess.DEVNULL, check=True)


LOG_HEADER = ("| date | key | tier | size | model(s) | diff runs | hint given | best diff | "
              "result | review rejections | lint errors | notes |\n"
              "|------|-----|------|------|----------|-----------|------------|-----------|"
              "--------|-------------------|-------------|-------|\n")


def log_row(item, results, outcome, note):
    """Add a row for the function at the end of the table in the run's log."""
    tier = "%s %s" % (item.get("tier", "?"),
                      "effect" if item["binary"].startswith("effect_") else item["binary"])
    models = ", ".join(sorted(set(r["model"].split("/")[-1] for r in results)))
    diff_runs = "+".join(str(sum(int(d) for d in r["diff_runs"] if d.isdigit()))
                         for r in results)
    best = results[-1]["report"].get("best_diff", "-")
    hint = "yes" if any(r["hint"] for r in results) else "no"
    row = "| %s | %s | %s | 0x%x | %s | %s | %s | %s | %s | %d | %d | %s |\n" % (
        time.strftime("%Y-%m-%d"), item["key"], tier, item["size"] or 0, models, diff_runs,
        hint, best, outcome, sum(r["rejections"] for r in results),
        sum(r["lint_failures"] for r in results), note.replace("|", "/").replace("\n", " "))
    path = run_log_path()
    os.makedirs(os.path.dirname(path), exist_ok=True)
    title = "# Agent run %s\n" % os.path.splitext(os.path.basename(path))[0]
    lines = open(path).readlines() if os.path.exists(path) else [title]
    try:
        i = next(n for n, l in enumerate(lines) if l.startswith("| date |"))
    except StopIteration:
        lines += ["\n"] + LOG_HEADER.splitlines(True)
        i = len(lines) - 2
    while i < len(lines) and lines[i].startswith("|"):
        i += 1
    lines.insert(i, row)
    with open(path, "w") as f:
        f.writelines(lines)


def best_diff(results):
    for r in reversed(results):
        value = r["report"].get("best_diff", "")
        if value.isdigit():
            return int(value)
    return None


def do_function(item, args, tries, deadline, save):
    """Run the driver up to `tries` times on one function. With save, commit a pass and
    record the result in agent/state/ and the run's log. Returns a summary dict."""
    print("function: %s (%s bytes, %s%s)" % (item["key"], item["size"], item["binary"],
                                             ", gp_scratch" if item.get("gp_scratch") else
                                             ", port_c" if item.get("port_c") else ""),
          flush=True)
    start, results = time.time(), []
    for n in range(tries):
        if results and time.time() > deadline - 120:
            break
        if n:
            print("try %d on %s, carrying on from permuter/%s/base.c" %
                  (n + 1, item["name"], item["name"]), flush=True)
        res = attempt(item, args, args.model, args.hint, deadline)
        results.append(res)
        if res["outcome"] != "stuck":
            break
    last = results[-1]
    summary = {"key": item["key"], "outcome": last["outcome"], "note": last["note"],
               "seconds": int(time.time() - start), "tries": len(results),
               "pi_cost": sum(r["pi_cost"] for r in results),
               "review_cost": sum(r["review_cost"] for r in results),
               "best_diff": best_diff(results), "report": last["report"],
               "review": last.get("review", ""), "sha": None, "shared_header": False}
    if last["outcome"] == "git":
        head, stash = last["git_before"]
        print("pi changed git state, so nothing was reverted. Before the function HEAD was "
              "%s and the stash list was:\n%s" % (head, stash or "(empty)"), flush=True)
    print("result: %s after %ds. %s" % (last["outcome"], summary["seconds"], last["note"]))
    if last["log"]:
        print("last pi output:\n" + report_tail(last["log"]))
    print("cost: pi $%.4f, review $%.4f" % (summary["pi_cost"], summary["review_cost"]),
          flush=True)
    if not save or last["outcome"] in ("error", "git"):
        return summary

    report = last["report"]
    if last["outcome"] in ("matched", "nonmatching"):
        summary["sha"], summary["shared_header"] = commit(item, last["outcome"])
        note = report.get("purpose", "") or last["note"]
    else:
        note = report.get("where_stuck", "") or last["note"]
    record(item, last["outcome"], args.model, len(results), summary["best_diff"], note,
           bool(args.hint))
    cost = "cost: pi $%.4f, review $%.4f" % (summary["pi_cost"], summary["review_cost"])
    extra = []
    if summary["sha"]:
        extra.append("commit %s" % summary["sha"])
    if last.get("fixed"):
        extra.append("Opus fixed review findings before review accepted it (%s)" %
                     os.path.relpath(last["fixed"], ROOT))
    if last.get("review"):
        lines = last["review"].splitlines()[1:]
        if any(l.strip() for l in lines):
            extra.append("review: " + " ".join(l.strip() for l in lines if l.strip()))
    log_row(item, results, last["outcome"], ". ".join([note.rstrip(".")] + extra + [cost]))
    return summary


def batch_candidates(seen, lane):
    cmd = ["python3", "tools/agent/pick.py", "next", "--count", "50"]
    if lane:
        cmd += ["--lane", lane]
    out = run(cmd, capture_output=True, check=True).stdout
    for item in json.loads(out):
        if item["key"] not in seen and not item["needs_split"]:
            return item
    return None


def print_batch(summaries, path):
    counts = {}
    for s in summaries:
        counts[s["outcome"]] = counts.get(s["outcome"], 0) + 1
    print("\nbatch: %d functions, %s" % (len(summaries), ", ".join(
        "%d %s" % (n, o) for o, n in sorted(counts.items()))))
    for s in summaries:
        print("  %-60s %-11s %-8s best %-4s $%.4f + $%.4f%s" % (
            s["key"], s["outcome"], s["sha"] or "-",
            "-" if s["best_diff"] is None else s["best_diff"], s["pi_cost"], s["review_cost"],
            ", shared header" if s["shared_header"] else ""))
    print("cost: pi $%.4f, review $%.4f" % (sum(s["pi_cost"] for s in summaries),
                                            sum(s["review_cost"] for s in summaries)))
    with open(path, "w") as f:
        json.dump(summaries, f, indent=1)
    print("details: " + os.path.relpath(path, ROOT))


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--key")
    p.add_argument("--model", default=DEFAULT_MODEL)
    p.add_argument("--rounds", type=int, default=3, help="worker rounds per driver run")
    p.add_argument("--tries", type=int, help="driver runs per function (default 1, batch 2)")
    p.add_argument("--hint", default="", help="extra guidance added to every round's prompt")
    p.add_argument("--timeout", type=int, default=1200, help="seconds per pi round")
    p.add_argument("--function-minutes", type=float, default=25,
                   help="time for one function, all tries included")
    p.add_argument("--review-cmd", default=DEFAULT_REVIEW_CMD,
                   help="reads the review prompt on stdin, prints a verdict; {system} becomes "
                        "the path of the reviewer's instructions")
    p.add_argument("--no-review", action="store_true")
    p.add_argument("--fixes", type=int, default=1,
                   help="times per driver run Opus may fix the findings when review rejects "
                        "a change that matches (0: never)")
    p.add_argument("--fix-timeout", type=int, default=900, help="seconds per fix")
    p.add_argument("--fix-cmd", default=DEFAULT_FIX_CMD,
                   help="reads the findings on stdin and edits the tree; {system} becomes the "
                        "path of the fixer's instructions")
    p.add_argument("--commit", action="store_true",
                   help="commit a pass and record the result in agent/state/ and the "
                        "run's log in agent/runs/")
    p.add_argument("--batch", type=int, metavar="N",
                   help="work through up to N functions from pick.py, with --commit")
    p.add_argument("--lane", help="with --batch, pick only from this lane (pick.py LANES)")
    p.add_argument("--max-minutes", type=float, default=75,
                   help="with --batch, start no new function after this long")
    p.add_argument("--record", action="store_true", help="write the result to agent/state/")
    p.add_argument("--dry-run", action="store_true", help="print the prompt and stop")
    args = p.parse_args()

    if not args.dry_run and not shutil.which("pi"):
        sys.exit("pi_pilot: pi is not on PATH")
    if not args.dry_run and [c for c in git_changes() if not is_agent_file(c[1])]:
        sys.exit("pi_pilot: the working tree has changes; commit or stash them first")

    if args.batch:
        if args.key or args.hint:
            sys.exit("pi_pilot: --batch picks its own functions; use --key and --hint alone")
        tries = args.tries or 2
        start, seen, summaries, errors = time.time(), set(), [], 0
        path = os.path.join(LOG_DIR, "batch-%s.json" % time.strftime("%Y%m%d-%H%M%S"))
        os.makedirs(LOG_DIR, exist_ok=True)
        while len(summaries) < args.batch and time.time() - start < args.max_minutes * 60:
            item = batch_candidates(seen, args.lane)
            if item is None:
                print("no more candidates with split asm")
                break
            seen.add(item["key"])
            s = do_function(item, args, tries, time.time() + args.function_minutes * 60, True)
            summaries.append(s)
            if s["outcome"] == "git":
                print_batch(summaries, path)
                return 3
            errors = errors + 1 if s["outcome"] == "error" else 0
            if errors >= 2:
                print("pi failed twice in a row; stopping the batch")
                print_batch(summaries, path)
                return 2
        print_batch(summaries, path)
        return 0

    item = pick_function(args.key)
    if args.dry_run:
        print("function: %s (%s bytes, %s)" % (item["key"], item["size"], item["binary"]))
        print(worker_prompt(item, "", args.hint))
        return 0
    s = do_function(item, args, args.tries or 1, time.time() + args.function_minutes * 60,
                    args.commit)
    if s["outcome"] == "error":
        print("pi failed, not the function: nothing is recorded.")
        return 2
    if s["outcome"] == "git":
        return 3
    if s["sha"]:
        print("Committed as %s." % s["sha"])
    if s["shared_header"]:
        print("The commit touches a header every effect overlay includes: run "
              "make split EFFECTS=all && make verify EFFECTS=all before the run ends.")
    elif s["outcome"] in ("matched", "nonmatching"):
        print("The change is in the working tree, not committed. Review `git diff`.")
    if args.record and not args.commit:
        record(item, s["outcome"], args.model, s["tries"], s["best_diff"], s["note"],
               bool(args.hint))
    return 0 if s["outcome"] in ("matched", "nonmatching") else 1


if __name__ == "__main__":
    sys.exit(main())
