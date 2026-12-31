#!/usr/bin/env python3
"""The nightly integration check (.github/workflows/nightly.yml): the whole game with every
NON_MATCHING function in it at once, and the native port, against the original.

    python3 tools/nightly.py --disc rom/DISC.cue [--previous OLD.json] [--json nightly.json]
                             [--summary SUMMARY.md] [--jobs N] [--only CHECK ...]

The checks and what each one means are in config/nightly.yaml. For every fixture there:
  - tools/emu/nonmatching.py --together plays it in the emulator with the original code and
    with all the NON_MATCHING C swapped in, and compares screenshots and RAM at fixed frames;
  - port/tools/ram_compare.py compares the port's RAM with the emulator's (field, world and
    battle).
Then make build NON_MATCHING=1 has to compile and link.

Needs a verified build, the port's host program (make -f port/Makefile port-host) and the
emulator (tools/emu/setup.sh). The RAM dumps and screenshots stay in build/nightly/. The JSON
and the summary hold only counts, frames, addresses, symbol and function names, so they can be
uploaded.

--previous is the JSON of the last nightly run. From it each check carries the commit of the
last run where it was clean; where a check differs, the NON_MATCHING blocks added or changed
since that commit are listed as suspects.

Exits 1 only when a check whose `required` is on in config/nightly.yaml doesn't come out clean.
"""
import argparse
import concurrent.futures
import datetime
import json
import os
import re
import subprocess
import sys
import time

import yaml

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
OUT = os.path.join(ROOT, "build", "nightly")
PROGRAM = os.path.join(ROOT, "build", "port", "host", "ff8")
STATUS_MARK = {"same": "clean", "differs": "DIFFERS", "error": "ERROR", "not-run": "not run"}


def git(*args):
    return subprocess.run(["git"] + list(args), cwd=ROOT, check=True, capture_output=True,
                          text=True).stdout


def log_tail(path, lines=15):
    try:
        return "\n".join(open(path, errors="replace").read().splitlines()[-lines:])
    except OSError:
        return ""


def timed(what, run, *args):
    """Run a step, and say when it starts and how long it took, so that a slow night shows where."""
    started = time.time()
    print("%s: started\n" % what, end="", flush=True)
    try:
        return run(*args)
    finally:
        print("%s: ended after %.1f minutes\n" % (what, (time.time() - started) / 60), end="", flush=True)


# Emulator checks

def scenario_pokes(name, fixture, disc):
    """Have the host program write the variables a fixture sets, for the emulator to set too."""
    pokes = os.path.join(OUT, name, "fixture.pokes")
    log = os.path.join(OUT, name, "pokes.log")
    if os.path.exists(pokes):
        os.remove(pokes)
    with open(log, "wb") as f:
        try:
            subprocess.run([PROGRAM, "--disc", disc, "--scenario", os.path.join(ROOT, fixture),
                            "--scenario-pokes", pokes, "--frames", "1"], cwd=ROOT, stdout=f,
                           stderr=subprocess.STDOUT, timeout=300)
        except subprocess.TimeoutExpired:
            pass
    # The file is written when the fixture starts, whatever the program does afterwards.
    if not os.path.exists(pokes) or not re.search(r"^scenario: \w+ started", open(log, errors="replace").read(), re.M):
        raise RuntimeError("the host program didn't start the fixture: " + log_tail(log, 1))
    return pokes


def mark_of(binary, func):
    line = subprocess.check_output([sys.executable, os.path.join(ROOT, "tools", "emu", "sigs.py"), binary,
                                    "--only", func], cwd=ROOT, text=True).strip()
    if not line:
        raise RuntimeError("tools/emu/sigs.py doesn't know %s in %s" % (func, binary))
    return " ".join(line.split()[:2])


def build_replacements():
    """Build every NON_MATCHING function once, for all the fixtures to swap in."""
    work = os.path.join(OUT, "replacements")
    log = os.path.join(OUT, "replacements.log")
    with open(log, "wb") as f:
        status = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "emu", "nonmatching.py"), "--together",
                                 "--build-only", "--card", "-", "--out", work], cwd=ROOT, stdout=f,
                                stderr=subprocess.STDOUT).returncode
    if status:
        raise RuntimeError("tools/emu/nonmatching.py couldn't build the replacements: " + log_tail(log, 1))
    return os.path.join(work, "build", "replace.txt")


def emulator_fixture(name, spec, disc, listing):
    """Play one fixture with the original code and with all the NON_MATCHING C at once."""
    work = os.path.join(OUT, name)
    os.makedirs(work, exist_ok=True)
    result = os.path.join(work, "together.json")
    card = os.path.join(work, "card.mcd")
    cmd = [sys.executable, os.path.join(ROOT, "tools", "emu", "nonmatching.py"), "--together",
           "--card", card, "--out", os.path.join(work, "emu"), "--json", result, "--listing", listing]
    if "schedule" in spec:
        cmd.insert(2, os.path.join(ROOT, spec["schedule"]))
        cmd += ["--names", "main"]
    else:
        cmd += ["--scenario", scenario_pokes(name, spec["fixture"], disc),
                "--mark", mark_of(spec["binary"], spec["mark"]),
                "--frames", ",".join(str(f) for f in spec["frames"]), "--names", spec["binary"]]
    log = os.path.join(work, "together.log")
    with open(log, "wb") as f:
        status = subprocess.run(cmd, cwd=ROOT, stdout=f, stderr=subprocess.STDOUT, timeout=3600).returncode
    if status != 0 or not os.path.exists(result):
        raise RuntimeError("tools/emu/nonmatching.py failed: " + log_tail(log, 1))
    return json.load(open(result))


def screens_check(together):
    shots = together["shots"]
    if not shots:
        return "error", {"why": "the runs took no screenshots"}
    differ = [s for s in shots if s.get("missing") or s.get("pixels")]
    detail = {"screenshots": len(shots), "differ": differ, "ran": together["called"]}
    return ("differs" if differ else "same"), detail


def ram_check(together, ignore):
    dumps = together["ram"]
    if not dumps:
        return "error", {"why": "the runs wrote no RAM dumps"}
    differ = []
    for d in dumps:
        if d.get("missing"):
            differ.append(d)
            continue
        counted = [r for r in d["largest"] if r["at"].split("+")[0] not in ignore]
        if d["bytes"] and (counted or len(d["largest"]) < d["ranges"]):
            differ.append(d)
    return ("differs" if differ else "same"), {"dumps": len(dumps), "differ": differ, "ran": together["called"]}


# Port check

def port_check(name, spec, disc):
    out = os.path.join(OUT, name, "port")
    cmd = [sys.executable, os.path.join(ROOT, "port", "tools", "ram_compare.py"), "--disc", disc,
           "--out", out, os.path.join(ROOT, spec["fixture"])]
    proc = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, timeout=1800)
    text = proc.stdout + proc.stderr
    m = re.search(r"(\d+) bytes differ in (\d+) ranges; (\d+) bytes in (\d+) ranges are not explained", text)
    if not m:
        why = text.strip().splitlines()[-1] if text.strip() else "status %d" % proc.returncode
        # ram_compare.py says so when the mode has no frame to count in the port yet.
        status = "not-run" if "no frame to count" in why else "error"
        return status, {"why": why}
    differ_bytes, differ_ranges, unexplained, unexplained_ranges = (int(g) for g in m.groups())
    ranges = re.findall(r"^\s+unexplained (.*)$", text, re.M)[:20]
    detail = {"frame": int(re.search(r"frame (\d+)", text).group(1)) if re.search(r"frame (\d+)", text) else None,
              "bytes": differ_bytes, "ranges": differ_ranges, "unexplained_bytes": unexplained,
              "unexplained_ranges": unexplained_ranges, "largest": ranges}
    return ("differs" if unexplained or proc.returncode else "same"), detail


def nonmatching_build():
    log = os.path.join(OUT, "nonmatching-build.log")
    with open(log, "wb") as f:
        status = subprocess.run(["make", "-j%d" % os.cpu_count(), "build", "NON_MATCHING=1"], cwd=ROOT,
                                stdout=f, stderr=subprocess.STDOUT).returncode
    errors = [l for l in open(log, errors="replace").read().splitlines() if "error" in l.lower()][:10]
    # Put the matching build back, which everything else here reads as the original.
    with open(log, "ab") as f:
        restored = subprocess.run(["make", "-j%d" % os.cpu_count(), "verify"], cwd=ROOT, stdout=f,
                                  stderr=subprocess.STDOUT).returncode
    if restored:
        print("make verify failed after the NON_MATCHING build: build/ isn't the original any more", flush=True)
    if status:
        return "differs", {"why": "make build NON_MATCHING=1 failed", "errors": errors}
    return "same", {"why": "compiles and links"}


# Suspects

def nonmatching_blocks(rev):
    """{function: (file, text of its #ifdef NON_MATCHING block)} at a commit."""
    try:
        files = git("grep", "-l", "#ifdef NON_MATCHING", rev, "--", "src").split()
    except subprocess.CalledProcessError:
        return {}
    blocks = {}
    for entry in files:
        path = entry.split(":", 1)[1]
        text = git("show", "%s:%s" % (rev, path))
        for m in re.finditer(r"^\s*#\s*ifdef\s+NON_MATCHING\b(.*?)^\s*#\s*(?:else|endif)\b", text, re.M | re.S):
            body = m.group(1)
            for d in re.finditer(r"^[A-Za-z_][\w\s\*]*?\b(\w+)\s*\([^;]*\)\s*\{\s*$", body, re.M):
                blocks[d.group(1)] = (path, body)
    return blocks


def suspects_since(rev, now_blocks):
    """The NON_MATCHING blocks added or changed since rev, with the last commit that touched
    their file."""
    try:
        git("cat-file", "-e", rev + "^{commit}")
    except subprocess.CalledProcessError:
        return None
    then = nonmatching_blocks(rev)
    found = []
    for name, (path, body) in sorted(now_blocks.items()):
        if name in then and then[name][1] == body:
            continue
        commit = git("log", "-1", "--format=%h %s", rev + "..HEAD", "--", path).strip()
        found.append({"function": name, "file": path, "change": "changed" if name in then else "added",
                      "commit": commit})
    return found


# Report

def markdown(report):
    lines = ["# Nightly integration check", "",
             "Commit `%s`, %s, %d NON_MATCHING functions in src/, %d swapped together in the emulator, "
             "took %d minutes." % (report["commit"][:10], report["date"], report["nonmatching"]["total"],
                                   report["nonmatching"]["swapped"], report["minutes"]), "",
             "Report only: a check fails the job only when its `required` is on in `config/nightly.yaml`.", "",
             "| Check | Result | Required | Detail |", "|---|---|---|---|"]
    for name, c in report["checks"].items():
        lines.append("| %s | %s | %s | %s |" % (name, STATUS_MARK[c["status"]], "yes" if c["required"] else "no",
                                               one_line(c)))
    covered = [(n[4:-8], c["detail"]["ran"]) for n, c in report["checks"].items()
               if n.startswith("emu-") and n.endswith("-screens") and "ran" in c["detail"]]
    if covered:
        lines += ["", "The swapped functions each emulator fixture ran, which are all its emu checks cover:", ""]
        lines += ["- %s: %s" % (n, ", ".join("`%s`" % f for f in ran) if ran else "none") for n, ran in covered]
    left_out = report["nonmatching"]["left_out"]
    if left_out:
        lines += ["", "Not swapped in the emulator, so not covered by the emu checks:", ""]
        lines += ["- `%s`: %s" % (n, why) for n, why in sorted(left_out.items())]
    for name, c in report["checks"].items():
        if c["status"] in ("same", "not-run") or c.get("suspects") is None:
            continue
        lines += ["", "**%s**: %s. %s" % (name, STATUS_MARK[c["status"]], c["suspects_note"])]
        if c.get("baseline"):
            lines += [""] + (["- `%s` in %s, %s; the file last changed in %s" % (s["function"], s["file"], s["change"], s["commit"] or "no commit")
                              for s in c["suspects"]] or ["- none: no NON_MATCHING block changed in that time"])
    lines += ["", "How to read this: docs/port-plan.md, \"The nightly integration check\"."]
    return "\n".join(lines) + "\n"


def one_line(c):
    d = c["detail"]
    if "why" in d:
        return d["why"].replace("|", "/")
    ran = "; %d swapped functions ran" % len(d["ran"]) if "ran" in d else ""
    if "screenshots" in d:
        if not d["differ"]:
            return "%d screenshots identical%s" % (d["screenshots"], ran)
        return "%d of %d differ: %s%s" % (len(d["differ"]), d["screenshots"], ", ".join(
            "frame %d %s" % (s["frame"], "missing in %s run" % s["missing"] if s.get("missing")
                             else "%d px in %s" % (s["pixels"], s["box"])) for s in d["differ"]), ran)
    if "dumps" in d:
        if not d["differ"]:
            return "%d dumps identical%s" % (d["dumps"], ran)
        return ran[2:] + ": " + "; ".join("frame %d %s" % (r["frame"], "missing in %s run" % r["missing"] if r.get("missing") else
                                          "%d bytes in %d ranges, largest at %s" % (
                                              r["bytes"], r["ranges"], ", ".join(x["at"] for x in r["largest"][:3])))
                         for r in d["differ"])
    if "unexplained_bytes" in d:
        return "frame %s: %d bytes differ, %d unexplained in %d ranges%s" % (
            d["frame"], d["bytes"], d["unexplained_bytes"], d["unexplained_ranges"],
            (": " + ", ".join(d["largest"][:3])) if d["largest"] else "")
    return ""


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--disc", required=True)
    ap.add_argument("--previous")
    ap.add_argument("--json", default=os.path.join(OUT, "nightly.json"))
    ap.add_argument("--summary")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--only", nargs="*", help="run only these checks")
    args = ap.parse_args()
    started = time.time()
    config = yaml.safe_load(open(os.path.join(ROOT, "config", "nightly.yaml")))
    disc = os.path.abspath(args.disc)
    os.makedirs(OUT, exist_ok=True)
    wanted = lambda check: not args.only or check in args.only  # noqa: E731

    results = {}

    def record(check, status, detail):
        results[check] = (status, detail)
        print("%s: %s %s" % (check, STATUS_MARK[status], one_line({"detail": detail})), flush=True)

    swapped, left_out = 0, {}
    emu_wanted = [name for name in config["fixtures"] if wanted("emu-%s-screens" % name) or wanted("emu-%s-ram" % name)]
    listing, listing_error = None, None
    if emu_wanted:
        try:
            listing = timed("building the NON_MATCHING C", build_replacements)
        except RuntimeError as e:
            listing_error = str(e)
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        emu = {}
        for name in emu_wanted:
            if listing_error:
                record("emu-%s-screens" % name, "error", {"why": listing_error})
                record("emu-%s-ram" % name, "error", {"why": listing_error})
            else:
                emu[name] = pool.submit(timed, "emu-" + name, emulator_fixture, name, config["fixtures"][name], disc, listing)
        port = {}
        for name, spec in config["fixtures"].items():
            if "fixture" in spec and wanted("port-%s-ram" % name):
                port[name] = pool.submit(timed, "port-" + name, port_check, name, spec, disc)
        for name, future in emu.items():
            try:
                together = future.result()
            except Exception as e:  # noqa: BLE001
                record("emu-%s-screens" % name, "error", {"why": str(e).splitlines()[0]})
                record("emu-%s-ram" % name, "error", {"why": str(e).splitlines()[0]})
                print(e, flush=True)
                continue
            swapped = max(swapped, together["swapped"])
            left_out.update(together["left_out"])
            record("emu-%s-screens" % name, *screens_check(together))
            ignore = set(config["checks"].get("emu-%s-ram" % name, {}).get("ignore") or [])
            record("emu-%s-ram" % name, *ram_check(together, ignore))
        for name, future in port.items():
            try:
                record("port-%s-ram" % name, *future.result())
            except Exception as e:  # noqa: BLE001
                record("port-%s-ram" % name, "error", {"why": str(e).splitlines()[0]})
    # Last, since the checks above read build/ as the original.
    if wanted("nonmatching-build"):
        record("nonmatching-build", *timed("nonmatching-build", nonmatching_build))

    commit = git("rev-parse", "HEAD").strip()
    previous = json.load(open(args.previous)) if args.previous and os.path.exists(args.previous) else None
    now_blocks = nonmatching_blocks("HEAD")
    report = {"commit": commit, "date": datetime.datetime.now(datetime.timezone.utc).strftime("%Y-%m-%d %H:%M UTC"),
              "run": os.environ.get("GITHUB_SERVER_URL", "") and "%s/%s/actions/runs/%s" % (
                  os.environ["GITHUB_SERVER_URL"], os.environ.get("GITHUB_REPOSITORY"), os.environ.get("GITHUB_RUN_ID")),
              "minutes": 0, "nonmatching": {"total": len(now_blocks), "swapped": swapped, "left_out": left_out},
              "checks": {}, "last_clean": dict(previous.get("last_clean", {})) if previous else {}}
    failed = []
    for check in config["checks"]:
        if check not in results:
            continue
        status, detail = results[check]
        required = bool(config["checks"][check].get("required"))
        entry = {"status": status, "required": required, "detail": detail}
        if status == "same":
            report["last_clean"][check] = commit
        elif status in ("differs", "error"):
            base = report["last_clean"].get(check)
            if base:
                entry["suspects_note"] = "NON_MATCHING blocks added or changed since %s, the last run where it was clean:" % base[:10]
            elif previous:
                base = previous["commit"]
                entry["suspects_note"] = ("It has never been clean, so these are the NON_MATCHING blocks added or "
                                          "changed since the previous nightly run (%s):" % base[:10])
            if base:
                entry["baseline"] = base
                entry["suspects"] = suspects_since(base, now_blocks)
                if entry["suspects"] is None:
                    entry["suspects_note"] += " (that commit isn't in this clone)"
                    entry["suspects"] = []
                elif "ran" in detail:
                    # A function that didn't run in the fixture can't have made the difference.
                    entry["suspects"] = [x for x in entry["suspects"] if x["function"] in detail["ran"]]
                    entry["suspects_note"] = entry["suspects_note"].replace(
                        "NON_MATCHING blocks", "NON_MATCHING blocks that ran in this fixture and were", 1)
            else:
                entry["suspects_note"] = "This is the first nightly run, so there is nothing to compare with."
                entry["suspects"] = []
        if required and status != "same":
            failed.append(check)
        report["checks"][check] = entry
    report["minutes"] = round((time.time() - started) / 60)
    report["failed"] = failed

    os.makedirs(os.path.dirname(os.path.abspath(args.json)), exist_ok=True)
    with open(args.json, "w") as f:
        json.dump(report, f, indent=1)
    text = markdown(report)
    print(text)
    if args.summary:
        with open(args.summary, "a") as f:
            f.write(text)
    if failed:
        print("required checks that didn't come out clean: " + ", ".join(failed))
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
