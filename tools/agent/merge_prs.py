#!/usr/bin/env python3
"""Squash-merge the agents' pull requests that are ready. .github/workflows/merge.yml runs it.

    python3 tools/agent/merge_prs.py            only say what it would do
    python3 tools/agent/merge_prs.py --merge    merge

A pull request is ready when all of these hold:
- its branch is in this repository, starts with claude/ or agent-, and isn't a sync with upstream;
- its base is main, it isn't a draft, and it doesn't have the label "hold";
- every pull request its text names in a line "Depends on #123" has been merged;
- its newest commit was made at least 20 minutes ago;
- the four required checks passed on that commit, and no other check failed;
- GitHub finds no conflict with main;
- it doesn't change what decides about merging: .github/ or this script. Those are the owner's.
"""

import argparse
import datetime
import json
import re
import subprocess
import sys
import time

REPO = "jamescoward/ff8-decomp"
REQUIRED = ["Checks (no disc)", "Verify (disc)", "Port (32-bit Linux)", "Port (devkitARM)"]
ACTIONS_APP = "github-actions"
QUIET_MINUTES = 20
OWNERS_FILES = (".github/", "tools/agent/merge_prs.py")
DEPENDS = re.compile(r"^[\s>*-]*depends on:?\s+(.*)$", re.I | re.M)
ATTRIBUTION = re.compile(r"claude|anthropic|co-authored-by|generated (with|by)", re.I)


def api(path, method="GET", **fields):
    cmd = ["gh", "api", "-X", method, "repos/%s/%s" % (REPO, path)]
    for k, v in fields.items():
        cmd += ["-f", "%s=%s" % (k, v)]
    p = subprocess.run(cmd, capture_output=True, text=True)
    if p.returncode:
        raise RuntimeError((p.stderr or p.stdout).strip())
    return json.loads(p.stdout) if p.stdout.strip() else None


def pages(path, key=None):
    out, page = [], 1
    while True:
        got = api("%s%sper_page=100&page=%d" % (path, "&" if "?" in path else "?", page))
        got = got[key] if key else got
        out += got
        if len(got) < 100:
            return out
        page += 1


def dependencies(body):
    """The numbers in the text's "Depends on #123" lines."""
    return sorted({int(n) for line in DEPENDS.findall(body or "") for n in re.findall(r"#(\d+)", line)})


def check_problem(runs):
    """Why these check runs don't allow a merge, or None. A check that ran again counts by its newest run."""
    newest = {}
    for r in sorted(runs, key=lambda r: r["id"]):
        newest[(r["app"]["slug"], r["name"])] = r
    for name in REQUIRED:
        r = newest.get((ACTIONS_APP, name))
        if r is None or r["status"] != "completed":
            return "%s hasn't finished" % name
        if r["conclusion"] != "success":
            return "%s: %s" % (name, r["conclusion"])
    for (_, name), r in newest.items():
        if r["status"] == "completed" and r["conclusion"] not in ("success", "neutral", "skipped"):
            return "%s: %s" % (name, r["conclusion"])
    return None


def problem(pr, now):
    """Why this pull request can't be merged now, or None."""
    ref = pr["head"]["ref"]
    if (pr["head"]["repo"] or {}).get("full_name") != REPO:
        return "from a fork"
    if not ref.startswith(("claude/", "agent-")):
        return "not an agent's branch"
    if re.search(r"upstream|sync", ref, re.I):
        return "a sync with upstream is the owner's"
    if pr["base"]["ref"] != "main":
        return "its base is %s" % pr["base"]["ref"]
    if pr["draft"]:
        return "a draft"
    if any(label["name"] == "hold" for label in pr["labels"]):
        return "has the label hold"
    for n in dependencies(pr["body"]):
        if not api("pulls/%d" % n)["merged"]:
            return "waits for #%d" % n
    sha = pr["head"]["sha"]
    made = api("commits/%s" % sha)["commit"]["committer"]["date"]
    age = now - datetime.datetime.fromisoformat(made.replace("Z", "+00:00"))
    if age < datetime.timedelta(minutes=QUIET_MINUTES):
        return "its newest commit is less than %d minutes old" % QUIET_MINUTES
    why = check_problem(pages("commits/%s/check-runs" % sha, "check_runs"))
    if why:
        return why
    for f in pages("pulls/%d/files" % pr["number"]):
        for name in (f["filename"], f.get("previous_filename") or ""):
            if name.startswith(OWNERS_FILES):
                return "changes %s, which is the owner's to merge" % name
    # GitHub works this out after main moves, and says null until it has.
    for _ in range(10):
        full = api("pulls/%d" % pr["number"])
        if full["mergeable"] is not None:
            break
        time.sleep(3)
    if not full["mergeable"]:
        return "conflicts with main"
    if full["head"]["sha"] != sha:
        return "has a new commit"
    return None


def message(body):
    """The first paragraph of the pull request's text, when it is short and plain."""
    for part in re.split(r"\n\s*\n", (body or "").replace("\r", "")):
        part = " ".join(part.split())
        if part:
            plain = part[0] not in "#|-*<>`!" and len(part) <= 400
            return part if plain and not ATTRIBUTION.search(part) else ""
    return ""


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--merge", action="store_true", help="merge, and start Build on main afterwards")
    args = ap.parse_args()

    merged = failed = 0
    for pr in sorted(pages("pulls?state=open"), key=lambda p: p["number"]):
        name = "#%d %s" % (pr["number"], pr["title"])
        try:
            why = problem(pr, datetime.datetime.now(datetime.timezone.utc))
            if why:
                print("wait   %s: %s" % (name, why))
                continue
            if not args.merge:
                print("ready  %s" % name)
                continue
            api("pulls/%d/merge" % pr["number"], "PUT", merge_method="squash", sha=pr["head"]["sha"],
                commit_title="%s (#%d)" % (pr["title"], pr["number"]), commit_message=message(pr["body"]))
            print("MERGED %s" % name)
            merged += 1
        except RuntimeError as e:
            print("FAILED %s: %s" % (name, e))
            failed = 1
    if merged:
        api("actions/workflows/build.yml/dispatches", "POST", ref="main")
    return failed


if __name__ == "__main__":
    sys.exit(main())
