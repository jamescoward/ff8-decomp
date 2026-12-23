#!/usr/bin/env python3
"""Pick the next function for the agent loop and keep track of attempts.

The backlog is every INCLUDE_ASM in src/ (the vendored Psy-Q SDK is skipped).
State lives in agent/state/<binary>.json, one file per binary, keyed by
"<asm folder>/<function>", because the same func_XXXXXXXX name can exist in
several overlays. One file per binary keeps runs in different lanes from
editing the same file.

Lanes let several runs work at once without picking the same function. Each
lane owns a set of binaries (LANES below), and "next", "stuck" and "stats"
with --lane only look at that lane's binaries. Without --lane they look at
every binary, as before.

--only limits "next", "stuck", "stats" and "person" further, to the binaries it names, so two
runs can share a lane: --only effect_006,effect_228-250 is effect_006 and every overlay from
effect_228 to effect_250. "copies" then counts only the copies in those binaries. Each of two
runs whose sets don't overlap may be offered its own copy of the same function.

Order follows the port: getting the native port running comes before
everything else. Functions on the port's path come first, wherever they are:
those seen running in the game (every file in agent/traces/ lists functions a
traced run called: the emulator's runs from tools/emu, and the host program's
own runs, host_boot.txt and one for each scenario fixture, which
port/tools/host_trace.py writes), then those
the native port's link needs (build/port/host/missing.txt, which `make
port-host` writes, lists every asm function that C calls; see
port/README.md; those in effect overlays count only when traced, since the port
can run without spell animations at first). host_boot.txt's functions go first, in its order (the
first is where the host program stops now), then the other traced ones,
those the emulator saw called more often first, then the rest of the link's
list. A function that already has a NON_MATCHING block
gives the port its C, so it isn't on the port's path any more.

After the port's path, everything outside the effect overlays comes, since a
port can run battles without their spell animations but not without the
battle, world and menu code. Within each part, functions never tried go
before ones tried before, and functions of LARGE bytes or more go after every
smaller one: the loop's workers match about two thirds of the functions under
0x200 bytes and few of those over 0x240, which use a worker's whole time and
stop a batch from getting to the rest. After those, the core game goes first. Inside a tier, a function with more byte-identical copies goes first,
since matching it covers all of them, then an overlay that is nearly finished
goes before one that has barely started, and functions are taken smallest
first.

Only the effect overlays listed in EFFECTS in the Makefile are split, so the
rest have no asm yet. Their functions come out with "needs_split": true and
go after every function whose asm already exists in the same tier.

A function on the port's path that is LARGE or has been stuck before comes
out with "port_c": true. The port only needs C that behaves like the asm, so
the worker tries a short match and otherwise writes a guarded NON_MATCHING
block, which the driver accepts when tools/portability/equiv.py agrees (see
agent/worker.md, "A port_c function"). It is recorded as nonmatching, so a
later run can still try for a real match.

Functions whose asm doesn't look like a whole function are left out of
"next" and listed by "suspects": it reads saved registers it never set, has
an epilogue without a prologue (or the reverse), or doesn't end in a jump.
gcc can move code in front of the prologue, a division most often, so a late
stack adjustment still counts when nothing before it could belong to another
function.
These are usually a piece of a larger function that splat cut wrongly, or
hand-written asm. Either way no worker can match them as they stand. A battle
function that sets $gp is listed there too: C can't express that.

Two kinds of function only a person can take on are left out of "next" too, and
"person" lists them with why (--record marks them skipped, the reason in the note):
hand-written assembly (splat marks it handwritten and it uses a trapping add or sub,
which gcc never emits), and functions whose C can't go in until config/ff8.yaml changes
(a jump table outside the function's own .rodata, or a table it copies like a local array
initialiser that lies in a `bin`). Neither check fires on any function that is matched.

Battle threads point $gp at the scratchpad (0x1F800390, getScratchAddr(0xE4)),
so battle code reads and writes the scratchpad as $gp + offset. No C under the
project's rules compiles to that, so these functions can't match. They come out
of "next" with "gp_scratch": true, and the loop writes them as a NON_MATCHING
block straight away (see agent/orchestrator.md). Earlier runs skipped them;
an entry skipped for $gp is offered again.

Effect overlays are mostly copies of each other, so "next" stops with an error
when it would offer one of their functions and build/dedup/groups.json
(tools/dedup/fingerprint.py) doesn't exist; --no-survey offers them anyway.
With that file, "next" offers one function per group of byte-identical
copies and says how many copies are still asm ("copies"). A group one of
whose copies got C after the survey is left out until the next survey:
tools/dedup/propagate.py gives its other copies the same C. A function whose
copy already has C comes with "copy_of" naming that copy (a matched one when
there is one, marked
"(NON_MATCHING)" when its only C is a NON_MATCHING block), and with
"copy_note" saying why tools/dedup/propagate.py couldn't just copy it when
its results (build/dedup/propagate.json) say so. A function with no such copy
comes with "near_copy_of" when a matched function in another group differs
from it only in immediate values: a close draft.

"stuck" lists every function left stuck by any run that is still asm, for
the orchestrator to choose hint rounds from. Functions on the port's path come
first ("port_path": true). Then functions whose C already matched
the bytes but failed review (best diff 0) come first, then those with fewer
hint rounds so far, then the smallest best diff, then the smallest function.

"record --hint" marks the attempt as a hint round. Each one is kept in the
entry's "hint_rounds" with the best diff before and after it and the result,
so a function nobody has retried can be told apart from one that resisted
several targeted rounds.

Usage:
    python3 tools/agent/pick.py next [--lane L] [--only SET] [--count N] [--max-attempts N]
                                     [--key KEY] [--no-survey]
    python3 tools/agent/pick.py stuck [--lane L] [--only SET] [--count N]
    python3 tools/agent/pick.py record KEY --status STATUS [--model M] [--hint]
                                       [--attempts N] [--best N] [--note TEXT]
    python3 tools/agent/pick.py stats [--lane L] [--only SET]
    python3 tools/agent/pick.py lane BINARY
    python3 tools/agent/pick.py migrate

"migrate" folds an agent/state.json from before lanes (brought in by merging a branch from
then) into agent/state/ and deletes it. Where both have an entry for a function, the one
updated later wins.
    python3 tools/agent/pick.py suspects
    python3 tools/agent/pick.py person [--lane L] [--only SET] [--record]

STATUS is one of: matched, nonmatching, stuck, skipped, in_progress.
"""
import argparse
import datetime
import json
import os
import re
import sys
from collections import Counter

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
STATE_DIR = os.path.join(ROOT, "agent", "state")
TRACES = os.path.join(ROOT, "agent", "traces")
HOST_TRACE = os.path.join(TRACES, "host_boot.txt")
DEDUP = os.path.join(ROOT, "build", "dedup", "groups.json")
PROPAGATED = os.path.join(ROOT, "build", "dedup", "propagate.json")
PORT_MISSING = os.path.join(ROOT, "build", "port", "host", "missing.txt")
INCLUDE_RE = re.compile(r'INCLUDE_ASM\(\s*"([^"]+)"\s*,\s*([A-Za-z0-9_]+)\s*\)')
SIZE_RE = r"nonmatching\s+{name}\s*,\s*(0x[0-9A-Fa-f]+)"

# Lower number is picked first.
TIERS = [
    ("main", 0),
    ("ovl/field", 1),
    ("ovl/battle", 2),
    ("ovl/world", 3),
    ("ovl/menu", 4),
    ("ovl/", 5),
    ("ovl/effect_", 9),
]
EFFECT_TIER = 9

# Functions this size or bigger are offered after all smaller ones (see above).
LARGE = 0x240

STATUSES = ("matched", "nonmatching", "stuck", "skipped", "in_progress")

# Each lane owns the binaries whose name starts with one of its prefixes. "core" owns
# every binary no other lane claims: main, field, battle, the battle stages and the rest.
LANES = {
    "core": None,
    "world": ("world",),
    "menu": ("menu",),
    "effects": ("effect_",),
}


def lane_of(binary):
    for lane, prefixes in LANES.items():
        if prefixes and binary.startswith(prefixes):
            return lane
    return "core"


def in_lane(binary, lane):
    return lane is None or lane_of(binary) == lane


def only_set(spec):
    """The binaries a --only value names: names and number ranges (effect_228-250), separated by
    commas. A name or a range that no binary in config/ff8.yaml has is an error."""
    with open(os.path.join(ROOT, "config", "ff8.yaml")) as f:
        known = {"main" if n == "SLUS_008.92" else n for n in re.findall(r"^- name: (\S+)", f.read(), re.M)}
    out = set()
    for part in spec.split(","):
        part = part.strip()
        m = re.fullmatch(r"(\w*_)(\d+)-(\d+)", part)
        if m:
            low, high = int(m.group(2)), int(m.group(3))
            found = {n for n in known if n.startswith(m.group(1)) and n[len(m.group(1)):].isdigit()
                     and low <= int(n[len(m.group(1)):]) <= high}
        else:
            found = known & {part}
        if not found:
            raise argparse.ArgumentTypeError("no binary in config/ff8.yaml is '%s'" % part)
        out |= found
    return out


def in_scope(binary, args):
    return in_lane(binary, args.lane) and (args.only is None or binary in args.only)


def binary_of(folder):
    parts = folder.split("/")
    if len(parts) > 2 and parts[1] == "ovl":
        return parts[2]
    return "main"


def binary_of_key(key):
    return binary_of(os.path.dirname(key))


def load_state():
    state = {}
    if not os.path.isdir(STATE_DIR):
        return state
    for fn in sorted(os.listdir(STATE_DIR)):
        if fn.endswith(".json"):
            with open(os.path.join(STATE_DIR, fn)) as f:
                state.update(json.load(f))
    return state


def save_entry(key, entry):
    """Write one function's entry into its binary's state file."""
    os.makedirs(STATE_DIR, exist_ok=True)
    path = os.path.join(STATE_DIR, binary_of_key(key) + ".json")
    state = {}
    if os.path.exists(path):
        with open(path) as f:
            state = json.load(f)
    state[key] = entry
    with open(path, "w") as f:
        json.dump(state, f, indent=1, sort_keys=True)
        f.write("\n")


def tier_of(folder):
    rel = folder[len("asm/"):] if folder.startswith("asm/") else folder
    if not rel.startswith("ovl/"):
        return 0
    # Longest matching prefix wins, so "ovl/effect_" beats "ovl/".
    for prefix, tier in sorted(TIERS, key=lambda t: -len(t[0])):
        if rel.startswith(prefix):
            return tier
    return 5


def size_of(folder, name):
    path = os.path.join(ROOT, folder, name + ".s")
    if not os.path.exists(path):
        return None
    with open(path, errors="replace") as f:
        text = f.read()
    m = re.search(SIZE_RE.format(name=re.escape(name)), text)
    if m:
        return int(m.group(1), 16)
    # Fall back to counting instruction lines (4 bytes each).
    return 4 * sum(1 for line in text.splitlines() if re.match(r"\s*/\* [0-9A-F]+ ", line))


INS_RE = re.compile(r"/\* [0-9A-F]+ [0-9A-F]+ [0-9A-F]+ \*/\s+(\S+)\s*(.*)")
SAVED_RE = re.compile(r"\$(s[0-7]|fp)\b")
NO_DEST = ("sw", "sh", "sb", "swl", "swr", "beq", "bne", "beqz", "bnez", "bgez", "bltz",
           "blez", "bgtz", "jr", "jalr")


def late_prologue(ins):
    """Whether the stack adjustment comes later than usual, with only code that gcc can schedule in
    front of it before: no jump, no use of $sp or a saved register, and no branch but the checks
    the assembler adds after a division. A piece cut from a larger function fails this."""
    guard = False
    for op, a in ins:
        if op == "addiu" and a.startswith("$sp, $sp, -"):
            return True
        guard = op in ("div", "divu") or (guard and (op in ("bnez", "bne", "nop", "break") or "$at" in a))
        jump = op[0] in "bj" and op != "break"
        if (jump and not guard) or "$sp" in a or SAVED_RE.search(a):
            return False
    return False


def suspect_reasons(folder, name):
    path = os.path.join(ROOT, folder, name + ".s")
    if not os.path.exists(path):
        return []
    ins = []
    for line in open(path, errors="replace"):
        m = INS_RE.search(line)
        if m and not m.group(1).startswith("."):
            ins.append((m.group(1), m.group(2)))
    if not ins:
        return []
    reasons = []
    if is_battle(folder) and gp_use(folder, name) == "sets":
        reasons.append("sets $gp")
    prologue = any(op == "addiu" and a.startswith("$sp, $sp, -") for op, a in ins[:12]) or late_prologue(ins)
    epilogue = any(op == "addiu" and re.match(r"\$sp, \$sp, 0x", a) for op, a in ins)
    if epilogue and not prologue:
        reasons.append("epilogue without prologue")
    if prologue and not epilogue:
        reasons.append("prologue without epilogue")
    if not prologue:
        written = set()
        for op, a in ins:
            ops = [x.strip() for x in a.split(",")]
            if not any(SAVED_RE.search(o) for o in ops):
                continue
            dest = [] if op in NO_DEST else SAVED_RE.findall(ops[0])
            srcs = [r for o in (ops if op in NO_DEST else ops[1:]) for r in SAVED_RE.findall(o)]
            unset = [r for r in srcs if r not in written]
            if unset:
                reasons.append("reads $%s before setting it" % unset[0])
                break
            written.update(dest)
    if not any(op in ("jr", "j", "b") for op, a in ins[-2:]):
        reasons.append("doesn't end in a jump")
    return reasons


GP_STORES = ("sw", "sh", "sb", "swl", "swr")


def gp_use(folder, name):
    """Return "sets" if the asm writes $gp, "reads" if it only uses it, else None."""
    path = os.path.join(ROOT, folder, name + ".s")
    if not os.path.exists(path):
        return None
    use = None
    for line in open(path, errors="replace"):
        m = INS_RE.search(line)
        if not m or "$gp" not in m.group(2):
            continue
        op, first = m.group(1), m.group(2).split(",")[0].strip()
        if first == "$gp" and op not in GP_STORES:
            return "sets"
        use = "reads"
    return use


def is_battle(folder):
    return folder.startswith("asm/ovl/battle/")


def gp_scratch(folder, name):
    return is_battle(folder) and gp_use(folder, name) == "reads"


def skipped_for_gp(entry):
    return entry.get("status") == "skipped" and "$gp" in " ".join(entry.get("notes", [])[-1:])


TRAPPING_RE = re.compile(r"\s(add|addi|sub)\s+\$(?!gp\b)\w+.*handwritten instruction")


def handwritten(folder, name):
    """Why a function is hand-written assembly no C can become, or None. splat marks a
    function "Handwritten function" for many reasons, among them GTE moves the SDK's macros
    produce, so the mark alone isn't enough: the function must also use a trapping add or sub
    (add, addi, sub), which gcc never emits. The few matched functions with the mark use
    addi only on $gp, which battle code adjusts by hand."""
    path = os.path.join(ROOT, folder, name + ".s")
    if not os.path.exists(path):
        return None
    text = open(path, errors="replace").read()
    if "Handwritten function" not in text:
        return None
    m = TRAPPING_RE.search(text)
    if not m:
        return None
    return ("hand-written assembly: splat marks it handwritten and it uses the trapping `%s`, "
            "which gcc never emits; it needs a hasm subsegment in config/ff8.yaml or a "
            "decision on a NON_MATCHING block" % m.group(1))


def subsegments(binary, cache={}):
    """[(vram start, vram end, type, name)] of a binary's subsegments, from config/ff8.yaml."""
    if binary in cache:
        return cache[binary]
    text = open(os.path.join(ROOT, "config", "ff8.yaml"), errors="replace").read()
    name = "SLUS_008.92" if binary == "main" else binary
    m = re.search(r"^- name: %s\s*\n(.*?)(?=^- name: |\Z)" % re.escape(name), text, re.M | re.S)
    out, last = [], None
    for seg in re.split(r"^  - ", m.group(1) if m else "", flags=re.M)[1:]:
        end = re.match(r"\[(0x[0-9A-Fa-f]+)\]", seg)
        if end and last:
            # The end of the segment before it.
            base, subs = last
            subs.append((end.group(1), None, None))
        start = re.search(r"^\s*start: (0x[0-9A-Fa-f]+)", seg, re.M)
        vram = re.search(r"^\s*vram: (0x[0-9A-Fa-f]+)", seg, re.M)
        if not (start and vram):
            continue
        base = int(vram.group(1), 16) - int(start.group(1), 16)
        subs = re.findall(r"^\s*- \[(0x[0-9A-Fa-f]+),\s*([.\w]+)(?:,\s*([\w/.]+))?", seg, re.M)
        last = (base, subs)
        out.append(last)
    ranges = []
    for base, subs in out:
        for i, (off, kind, sub) in enumerate(subs):
            if kind and i + 1 < len(subs):
                ranges.append((base + int(off, 16), base + int(subs[i + 1][0], 16), kind, sub))
    cache[binary] = ranges
    return ranges


def data_users(folder, cache={}):
    """symbol -> how many functions' asm under the binary's asm root load its address."""
    root = folder.split("/nonmatchings/")[0].split("/matchings/")[0]
    if root not in cache:
        users = Counter()
        for dirpath, _, filenames in os.walk(os.path.join(ROOT, root)):
            for fn in filenames:
                if fn.endswith(".s") and "/data" not in dirpath:
                    text = open(os.path.join(dirpath, fn), errors="replace").read()
                    users.update(set(re.findall(r"%lo\((D_[0-9A-Fa-f]{8})\)", text)))
        cache[root] = users
    return cache[root]


def segment_at(binary, addr):
    for lo, hi, kind, sub in subsegments(binary):
        if lo <= addr < hi:
            return kind, sub
    return None


def needs_config(folder, name, binary):
    """Why C for this function can't go in until config/ff8.yaml changes, or None:
    - its jump table isn't in its own .s (splat puts the file's .rodata there), so the
      table lies in a `bin` or in another file's .rodata, and the C's switch would emit
      a second one;
    - it copies a table of words to the stack, the way a local array initialiser compiles,
      no other function uses the table, and it lies in a `bin` of the same binary: the C
      would put it in the file's .rodata and the binary would grow (effect_029's dispatcher
      before #110)."""
    path = os.path.join(ROOT, folder, name + ".s")
    if not os.path.exists(path):
        return None
    text = open(path, errors="replace").read()
    defined = set(re.findall(r"^\s*(?:dlabel|jlabel|glabel)\s+(\w+)", text, re.M))
    for table in sorted(set(re.findall(r"%hi\((jtbl_\w+)\)", text)) - defined):
        return ("its jump table %s is outside its own .rodata; config/ff8.yaml has to give the "
                "table to the function's file first" % table)
    for m in re.finditer(r"addiu\s+(\$\w+), \$\w+, %lo\((D_([0-9A-Fa-f]{8}))\)", text):
        reg, sym = m.group(1), m.group(2)
        if sym in defined:
            continue
        seg = segment_at(binary, int(m.group(3), 16))
        # A table only this function uses; a global that others use too is a struct copy,
        # which C writes with an extern.
        if not seg or seg[0] != "bin" or data_users(folder)[sym] > 1:
            continue
        after = text[m.end():m.end() + 900]
        loads = re.findall(r"\blw\s+(\$\w+), 0x[0-9A-Fa-f]+\(%s\)" % re.escape(reg), after)
        if len(loads) >= 2 and all(re.search(r"\bsw\s+%s, 0x[0-9A-Fa-f]+\(\$sp\)" % re.escape(r), after)
                                   for r in loads[:2]):
            return ("it copies the table %s to the stack like a local array initialiser, and the "
                    "table lies in the `bin` %s of config/ff8.yaml: the C would put it in its "
                    "file's .rodata, so the yaml has to give it there first" % (sym, seg[1]))
    return None


def for_person(item):
    """Why only a person can take this function on, or None."""
    return (handwritten(item["folder"], item["name"]) or
            needs_config(item["folder"], item["name"], item["binary"]))


def traced():
    """Map (binary, function) to how many calls the traces in agent/traces/ saw."""
    seen = Counter()
    if not os.path.isdir(TRACES):
        return seen
    for fn in sorted(os.listdir(TRACES)):
        if not fn.endswith(".txt"):
            continue
        for line in open(os.path.join(TRACES, fn)):
            parts = line.split()
            if len(parts) == 3 and not line.startswith("#"):
                seen[(parts[0], parts[1])] += int(parts[2])
    return seen


def host_order():
    """Map (binary, function) to its place in the host program's traces, the order it
    reached functions with no C (port/tools/host_trace.py): agent/traces/host_boot.txt,
    then the scenario fixtures' traces (the other host_*.txt), a function from each in turn,
    so each mode's next missing function comes before any mode's second."""
    traces = []
    if os.path.isdir(TRACES):
        names = sorted(fn for fn in os.listdir(TRACES) if fn.startswith("host_") and fn.endswith(".txt"))
        for fn in [os.path.basename(HOST_TRACE)] + [fn for fn in names if fn != os.path.basename(HOST_TRACE)]:
            if fn not in names:
                continue
            rows = []
            for line in open(os.path.join(TRACES, fn)):
                parts = line.split()
                if len(parts) == 3 and not line.startswith("#"):
                    rows.append((parts[0], parts[1]))
            traces.append(rows)
    order = {}
    for i in range(max([len(rows) for rows in traces] + [0])):
        for rows in traces:
            if i < len(rows):
                order.setdefault(rows[i], len(order))
    return order


def port_needed():
    """Map "<asm folder>/<function>" to how many binaries' port links need it, from
    build/port/host/missing.txt (port/tools/link_report.py). Empty without the file."""
    needed = Counter()
    if not os.path.exists(PORT_MISSING):
        return needed
    for line in open(PORT_MISSING):
        parts = line.split()
        if len(parts) == 3:
            needed[parts[2] + "/" + parts[1]] += 1
    return needed


def on_port_path(item, status):
    """Whether the native port is waiting for C for this function: a trace saw it run, or
    the port's link needs it outside the effect overlays (the port can run without spell
    animations at first), and it has no C yet (a NON_MATCHING block already serves the
    port). Expects item["traced_calls"] and item["port_needed"]."""
    needed = item["port_needed"] and not item["binary"].startswith("effect_")
    return bool((item["traced_calls"] or needed) and status != "nonmatching")


def dedup_groups(only=None):
    """Map "<asm folder>/<function>" to (group id, copies still asm, C copy, near copy).

    Uses build/dedup/groups.json from tools/dedup/fingerprint.py when it exists,
    so the loop matches one copy of a function and tools/dedup/propagate.py
    gives the others the same C. The C copy is "<binary>:<address> <name>" of a
    member that already has C, or None. The near copy is the same for a
    function with C in another group whose code differs from this one only in
    immediate values, or None. Without the file every function is offered as
    before. With only (a set of binaries), the copies still asm are counted in those.
    """
    out = {}
    if not os.path.exists(DEDUP):
        return out
    with open(DEDUP) as f:
        groups = json.load(f)
    # One matched function per class of near-duplicates. The empty function
    # is nobody's draft.
    near = {}
    for grp in groups:
        done = [m for m in grp["members"] if m["state"] == "c"]
        if done and grp.get("near") is not None and grp["size"] > 8:
            near.setdefault(grp["near"], "%s:%s %s" % (done[0]["binary"], done[0]["addr"], done[0]["name"]))
    for grp in groups:
        members = grp["members"]
        copies = sum(1 for m in members if m["state"] == "asm"
                     and (only is None or m["binary"] in only))
        # A matched copy first: NON_MATCHING C is only a starting point.
        done = ([m for m in members if m["state"] == "c"]
                or [m for m in members if m["state"] == "nonmatching"])
        copy_of = None
        if done:
            copy_of = "%s:%s %s" % (done[0]["binary"], done[0]["addr"], done[0]["name"])
            if done[0]["state"] == "nonmatching":
                copy_of += " (NON_MATCHING)"
        for m in members:
            key = os.path.dirname(m["asm"]) + "/" + os.path.splitext(os.path.basename(m["asm"]))[0]
            out[key] = (grp["id"], copies, copy_of, None if done else near.get(grp.get("near")))
    return out


def matched_since_survey(still_asm):
    """Ids of the groups with a copy the survey saw as asm that has C now.

    still_asm is the keys that are INCLUDE_ASM now. tools/dedup/propagate.py gives
    the other copies of such a group the same C, so they don't go to a worker.
    """
    out = set()
    if not os.path.exists(DEDUP):
        return out
    with open(DEDUP) as f:
        groups = json.load(f)
    for grp in groups:
        for m in grp["members"]:
            key = os.path.dirname(m["asm"]) + "/" + os.path.splitext(os.path.basename(m["asm"]))[0]
            if m["state"] == "asm" and key not in still_asm:
                out.add(grp["id"])
                break
    return out


def propagated():
    """Keys tools/dedup/propagate.py tried, mapped to its result, or None."""
    if not os.path.exists(PROPAGATED):
        return None
    with open(PROPAGATED) as f:
        return {r["key"]: r for r in json.load(f)}


def backlog():
    items = []
    for dirpath, dirnames, filenames in os.walk(os.path.join(ROOT, "src")):
        if "psxsdk" in dirpath.split(os.sep):
            continue
        for fn in filenames:
            if not fn.endswith(".c"):
                continue
            path = os.path.join(dirpath, fn)
            with open(path, errors="replace") as f:
                text = f.read()
            for m in INCLUDE_RE.finditer(text):
                folder, name = m.group(1), m.group(2)
                if "/psxsdk" in folder or folder.rstrip("/") == "asm/nonmatchings":
                    continue
                items.append({
                    "key": f"{folder}/{name}",
                    "folder": folder,
                    "name": name,
                    "file": os.path.relpath(path, ROOT),
                    "binary": binary_of(folder),
                })
    return items


def cmd_next(args):
    state = load_state()
    items = backlog()
    remaining = Counter(i["binary"] for i in items)
    seen = traced()
    needed = port_needed()
    host = host_order()
    candidates = []
    for item in items:
        if args.key and item["key"] != args.key:
            continue
        if not args.key and not in_lane(item["binary"], args.lane):
            continue
        if args.only is not None and item["binary"] not in args.only:
            continue
        entry = state.get(item["key"], {})
        status = entry.get("status")
        if status in ("in_progress", "matched"):
            continue
        if status == "skipped" and not (skipped_for_gp(entry) and gp_scratch(item["folder"], item["name"])):
            continue
        # A function asked for by key (a hint round) may already be past the limit.
        if not args.key and status in ("stuck", "nonmatching") and entry.get("attempts", 0) >= args.max_attempts:
            continue
        item["size"] = size_of(item["folder"], item["name"])
        item["needs_split"] = item["size"] is None
        if not args.include_suspects and suspect_reasons(item["folder"], item["name"]):
            continue
        # Hand-written asm and functions that need a config change go to a person
        # (`pick.py person`), not a worker.
        if not args.key and for_person(item):
            continue
        item["gp_scratch"] = gp_scratch(item["folder"], item["name"])
        item["tier"] = tier_of(item["folder"])
        item["previous"] = entry or None
        item["traced_calls"] = seen[(item["binary"], item["name"])]
        item["port_needed"] = needed[item["key"]]
        item["host_order"] = host.get((item["binary"], item["name"]))
        item["port_path"] = on_port_path(item, status)
        item["port_c"] = bool(item["port_path"] and not item["gp_scratch"] and (
            status == "stuck" or (item["size"] is not None and item["size"] >= LARGE)))
        candidates.append(item)
    # One function per group of byte-identical copies. A function whose copy
    # already has C says so in "copy_of", and in "copy_note" why
    # tools/dedup/propagate.py couldn't just copy it.
    groups = dedup_groups(args.only)
    if groups:
        tried = propagated() or {}
        if not args.key:
            done = matched_since_survey(set(i["key"] for i in items))
            candidates = [i for i in candidates
                          if groups.get(i["key"], (None,))[0] not in done]
        for item in candidates:
            gid, copies, copy_of, near_copy = groups.get(item["key"], (None, 1, None, None))
            item["copies"] = copies
            item["group"] = gid
            if near_copy:
                item["near_copy_of"] = near_copy
            if copy_of:
                item["copy_of"] = copy_of
                if item["key"] in tried:
                    item["copy_note"] = tried[item["key"]].get("reason", tried[item["key"]]["status"])
    # The port's path first (the host program's trace in order, then other
    # traced functions, most calls first, then the link's list),
    # then everything outside the effect overlays, then never-tried before
    # retried, then smaller than LARGE before larger, then tier, then overlays
    # already split, then more copies, then nearly-finished overlays, then small
    # first. An overlay that isn't split has no size yet, so it counts as small
    # until its asm exists.
    candidates.sort(key=lambda i: (
        not i["port_path"],
        i["host_order"] is None or not i["port_path"],
        i["host_order"] or 0,
        i["port_path"] and i["traced_calls"] == 0,
        -i["traced_calls"] if i["port_path"] else 0,
        i["tier"] == EFFECT_TIER,
        i["previous"] is not None,
        i["size"] is not None and i["size"] >= LARGE,
        i["port_needed"] == 0,
        i["tier"],
        i["needs_split"],
        -i.get("copies", 1),
        remaining[i["binary"]],
        i["size"] if i["size"] is not None else 1 << 30,
        i["key"],
    ))
    if not groups and not args.key and not args.no_survey and any(
            i["tier"] == EFFECT_TIER for i in candidates[:args.count]):
        # Without the survey every copy of a function goes to a worker of its own.
        sys.exit("pick: effect overlay functions are next and build/dedup/groups.json is "
                 "missing (make full deletes it). Split every effect overlay and run "
                 "tools/dedup/fingerprint.py first (agent/orchestrator.md), or "
                 "pass --no-survey if the survey itself fails.")
    if groups and not args.key:
        seen_groups = set()
        unique = []
        for item in candidates:
            if item["group"] is not None and item["group"] in seen_groups:
                continue
            seen_groups.add(item["group"])
            unique.append(item)
        candidates = unique
    print(json.dumps(candidates[:args.count], indent=1))


def cmd_stuck(args):
    state = load_state()
    seen = traced()
    needed = port_needed()
    items = []
    for item in backlog():
        if not in_scope(item["binary"], args):
            continue
        entry = state.get(item["key"], {})
        if entry.get("status") != "stuck":
            continue
        best = entry.get("best_diff")
        rounds = entry.get("hint_rounds", [])
        item["traced_calls"] = seen[(item["binary"], item["name"])]
        item["port_needed"] = needed[item["key"]]
        items.append({
            "key": item["key"],
            "port_path": on_port_path(item, "stuck"),
            "size": size_of(item["folder"], item["name"]),
            "best_diff": best,
            "attempts": entry.get("attempts", 0),
            "hint_rounds": rounds,
            "last_note": (entry.get("notes") or [""])[-1],
            "updated": entry.get("updated"),
        })
    items.sort(key=lambda i: (
        not i["port_path"],
        i["best_diff"] != 0,
        len(i["hint_rounds"]),
        i["best_diff"] if i["best_diff"] is not None else 1 << 30,
        i["size"] if i["size"] is not None else 1 << 30,
        i["key"],
    ))
    print(json.dumps(items[:args.count] if args.count else items, indent=1))


def describes(note):
    """Whether a note says what a function does, rather than only how the run went."""
    note = (note or "").strip()
    return len(note.split()) >= 4 and not re.match(
        r"(matched in round|NON_MATCHING block passed|dedup copy of)\b", note)


def cmd_record(args):
    if args.status in ("matched", "nonmatching") and not describes(args.note):
        sys.exit("pick: a %s function is recorded with a note that says what it does; "
                 "\"%s\" doesn't" % (args.status, args.note or ""))
    state = load_state()
    entry = state.get(args.key, {})
    if args.hint:
        entry.setdefault("hint_rounds", []).append({
            "date": datetime.date.today().isoformat(),
            "best_before": entry.get("best_diff"),
            "best_after": args.best,
            "status": args.status,
        })
    entry["status"] = args.status
    entry["attempts"] = entry.get("attempts", 0) + (args.attempts or 0)
    if args.model:
        entry["model"] = args.model
    if args.best is not None:
        entry["best_diff"] = args.best
    if args.note:
        entry.setdefault("notes", []).append(args.note)
        entry["notes"] = entry["notes"][-5:]
    entry["updated"] = datetime.date.today().isoformat()
    save_entry(args.key, entry)
    print(json.dumps({args.key: entry}, indent=1))


def cmd_suspects(args):
    for item in backlog():
        reasons = suspect_reasons(item["folder"], item["name"])
        if reasons:
            print("%s: %s" % (item["key"], "; ".join(reasons)))


def cmd_person(args):
    """The functions only a person can take on (hand-written asm, a config/ff8.yaml change
    first), with why. --record marks those not yet skipped as skipped, the reason in the note,
    so the run's records and pull request list them."""
    state = load_state()
    found = []
    for item in backlog():
        if not in_scope(item["binary"], args):
            continue
        why = for_person(item)
        if not why:
            continue
        entry = state.get(item["key"], {})
        new = entry.get("status") not in ("skipped", "matched", "nonmatching")
        found.append({"key": item["key"], "why": why, "recorded": not new})
        if args.record and new:
            entry["status"] = "skipped"
            entry.setdefault("notes", []).append("for a person: " + why)
            entry["notes"] = entry["notes"][-5:]
            entry["updated"] = datetime.date.today().isoformat()
            save_entry(item["key"], entry)
    print(json.dumps(found, indent=1))


def cmd_stats(args):
    state = {k: e for k, e in load_state().items() if in_scope(binary_of_key(k), args)}
    items = [i for i in backlog() if in_scope(i["binary"], args)]
    by_tier = Counter(tier_of(i["folder"]) for i in items)
    statuses = Counter(e.get("status") for e in state.values())
    print("backlog by tier (0 core ... 9 effects):", dict(sorted(by_tier.items())))
    print("backlog total:", len(items))
    unsplit = Counter(i["binary"] for i in items
                      if not os.path.exists(os.path.join(ROOT, i["folder"], i["name"] + ".s")))
    print("functions in overlays not split yet: %d (%d overlays)" % (sum(unsplit.values()), len(unsplit)))
    print("agent results:", dict(statuses))
    seen = traced()
    print("functions seen in traces still to do: %d" % sum(1 for i in items if seen[(i["binary"], i["name"])]))
    needed = port_needed()
    if os.path.exists(PORT_MISSING):
        print("functions the port's link needs still to do: %d" % sum(1 for i in items if needed[i["key"]]))
    path = 0
    for i in items:
        i["traced_calls"] = seen[(i["binary"], i["name"])]
        i["port_needed"] = needed[i["key"]]
        path += on_port_path(i, state.get(i["key"], {}).get("status"))
    print("functions on the port's path with no C: %d" % path)
    attempts = [e.get("attempts", 0) for e in state.values() if e.get("status") == "matched"]
    if attempts:
        print("mean attempts per match: %.1f" % (sum(attempts) / len(attempts)))


def cmd_migrate(args):
    old = os.path.join(ROOT, "agent", "state.json")
    if not os.path.exists(old):
        print("no agent/state.json")
        return
    with open(old) as f:
        entries = json.load(f)
    state = load_state()
    moved = 0
    for key, entry in sorted(entries.items()):
        if entry.get("updated", "") >= state.get(key, {}).get("updated", ""):
            save_entry(key, entry)
            moved += 1
    os.remove(old)
    print("moved %d of %d entries into agent/state/ and deleted agent/state.json" %
          (moved, len(entries)))


def cmd_lane(args):
    print(lane_of(args.binary))


def main():
    p = argparse.ArgumentParser()
    sub = p.add_subparsers(dest="cmd", required=True)
    n = sub.add_parser("next")
    n.add_argument("--count", type=int, default=1)
    n.add_argument("--max-attempts", type=int, default=3)
    n.add_argument("--include-suspects", action="store_true")
    n.add_argument("--key", help="only this function, wherever it would sort, in any lane")
    n.add_argument("--lane", choices=LANES, help="only this lane's binaries")
    n.add_argument("--no-survey", action="store_true",
                   help="offer effect overlay functions without build/dedup/groups.json")
    r = sub.add_parser("record")
    r.add_argument("key")
    r.add_argument("--status", required=True, choices=STATUSES)
    r.add_argument("--model")
    r.add_argument("--attempts", type=int)
    r.add_argument("--best", type=int)
    r.add_argument("--note")
    r.add_argument("--hint", action="store_true", help="this attempt was a hint round")
    s = sub.add_parser("stuck")
    s.add_argument("--count", type=int, default=0, help="at most this many (0: all)")
    s.add_argument("--lane", choices=LANES, help="only this lane's binaries")
    st = sub.add_parser("stats")
    st.add_argument("--lane", choices=LANES, help="only this lane's binaries")
    sub.add_parser("suspects")
    pe = sub.add_parser("person", help="functions only a person can take on, and why")
    pe.add_argument("--lane", choices=LANES, help="only this lane's binaries")
    pe.add_argument("--record", action="store_true",
                    help="record those not yet skipped as skipped, with the reason")
    ln = sub.add_parser("lane", help="print the lane a binary belongs to")
    ln.add_argument("binary")
    sub.add_parser("migrate")
    for limited in (n, s, st, pe):
        limited.add_argument("--only", type=only_set, metavar="SET",
                             help="only these binaries, e.g. effect_006,effect_228-250")
    args = p.parse_args()
    {"next": cmd_next, "stuck": cmd_stuck, "record": cmd_record, "stats": cmd_stats,
     "suspects": cmd_suspects, "person": cmd_person, "lane": cmd_lane,
     "migrate": cmd_migrate}[args.cmd](args)


if __name__ == "__main__":
    sys.exit(main())
