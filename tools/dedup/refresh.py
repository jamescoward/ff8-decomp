#!/usr/bin/env python3
"""Bring overlays that share most of their code with another one up to date with it.

propagate.py copies one function at a time, which stops working once the struct types of the
source overlay have changed in ways the types of a target can't follow field by field. This
tool takes an effect overlay as the source and rewrites each target from it as a whole: the
includes, defines, types, externs and prototypes, and every function that is byte-identical
in both and has C in the source. Every name is changed to the target's own, paired from the
two functions' asm. What only the target has (other functions, declarations of its own) stays.

    python3 tools/dedup/fingerprint.py
    python3 tools/dedup/refresh.py effect_243            # every overlay of its family
    python3 tools/dedup/refresh.py effect_243 effect_254 # one of them

Each overlay is built with `make verify-effect_NNN`. A function that doesn't compile or match
goes back to what the target had. An overlay that can't be brought to a match, or that would
get more compiler warnings, is put back as it was. An overlay that changed is added to EFFECTS
in the Makefile. Only overlays with one source file are handled.
"""

import argparse
import collections
import json
import multiprocessing
import os
import re
import subprocess

import propagate as P

SYMBOL = re.compile(r"\b(func|FUNC|D)_([0-9A-F]{8})(?=\b|_[A-Za-z])")
# Fewer shared functions than this is not the same family.
FAMILY = 100


def split_items(text):
    """The top-level items of a C file: directives, declarations, functions, comments."""
    items, cur, depth = [], [], 0
    for line in text.split("\n"):
        if not cur and not line.strip():
            continue
        cur.append(line)
        code = re.sub(r"//.*|/\*.*?\*/|\"(?:\\.|[^\"])*\"|'(?:\\.|[^'])'", "", line)
        depth += code.count("{") - code.count("}")
        if depth:
            continue
        if line.startswith("#"):
            done = not line.endswith("\\")
        elif cur[0].startswith("/*"):
            done = "*/" in line
        else:
            done = code.rstrip().endswith((";", "}")) or line.startswith("//")
        if done:
            items.append("\n".join(cur))
            cur = []
    if cur:
        items.append("\n".join(cur))
    return items


def kind_of(item):
    """(kind, name) of a top-level item."""
    code = P.strip_comments(item).strip()
    m = re.match(r"#include\s+([<\"][^>\"]+[>\"])", code)
    if m:
        return "include", m.group(1)
    m = re.match(r"#\s*define\s+(\w+)", code)
    if m:
        return "define", m.group(1)
    if code.startswith("#"):
        return "directive", code
    m = re.match(r'INCLUDE_ASM\("[^"]+",\s*(\w+)\)', code)
    if m:
        return "asm", m.group(1)
    if code.startswith("typedef"):
        m = re.search(r"(\w+)\s*;$", code)
        return "type", m.group(1) if m else code
    m = re.match(r"extern\b[^;(]*?\b(\w+)\s*(?:\[[^\]]*\]\s*)*;$", code)
    if m:
        return "extern", m.group(1)
    m = re.match(r"(?:extern\s+)?[A-Za-z_][\w\s*]*?\b(\w+)\s*\([^{]*\)\s*(;|\{)", code)
    if m:
        return ("proto" if m.group(2) == ";" else "function"), m.group(1)
    return "other", code


def pair_names(groups, src, dst):
    """The target's name for each of the source's symbols, and the functions the two share."""
    votes = collections.defaultdict(collections.Counter)
    shared = {}
    for grp in groups:
        a = sorted((m for m in grp["members"] if m["binary"] == src), key=lambda m: int(m["addr"], 16))
        b = sorted((m for m in grp["members"] if m["binary"] == dst), key=lambda m: int(m["addr"], 16))
        if not a or len(a) != len(b):
            continue
        for x, y in zip(a, b):
            shared[x["name"]] = y["name"]
            votes[x["name"]][y["name"]] += 1
            for rodata in (False, True):
                old, new = P.asm_names(x["asm"], rodata), P.asm_names(y["asm"], rodata)
                if len(old) == len(new):
                    for p, q in zip(old, new):
                        votes[p][q] += 1
    names = {}
    for old, found in votes.items():
        names[old] = found.most_common(1)[0][0]
    names.update(shared)
    return names, shared


def renamer(names, limit):
    """A function that renames text in one pass, or returns None when a symbol of the source
    overlay itself (at limit or above) has no counterpart."""
    def run(text):
        missing = []

        def one(m):
            kind, addr = m.groups()
            old = "%s_%s" % (kind.lower() if kind == "FUNC" else kind, addr)
            if old not in names:
                if int(addr, 16) >= limit:
                    missing.append(old)
                return m.group(0)
            new = names[old]
            return new.upper() if kind == "FUNC" else new
        out = SYMBOL.sub(one, text)
        return None if missing else out
    return run


def plain(text):
    """The text without comments and spacing, to tell a real change from a cosmetic one."""
    return re.sub(r"\s+", " ", P.strip_comments(text)).strip()


def merge_head(src_items, dst_items, rename, src, dst, drop):
    """The declarations of the target: the source's, renamed and in the source's order, then
    what only the target has. drop holds names declared elsewhere."""
    out, have = [], set()
    for item in src_items:
        kind, name = kind_of(item)
        if kind in ("directive", "other"):
            continue
        if kind == "include":
            new = item.replace(src, dst)
        else:
            new = rename(item)
        if new is None:
            continue
        have.add(kind_of(new))
        out.append((kind, new))
    known = {n for _, n in have}
    for item in dst_items:
        kind, name = kind_of(item)
        if kind == "directive" or name in known or name in drop:
            continue
        if kind == "include":
            at = max([i for i, (k, _) in enumerate(out) if k == "include"] + [-1])
            out.insert(at + 1, (kind, item))
        else:
            out.append((kind, item))
    return out


def join(items):
    """Items with a blank line between them, apart from runs of one-line declarations."""
    out = []
    for i, (kind, text) in enumerate(items):
        if i and not (kind == items[i - 1][0] and kind in ("include", "define", "extern", "proto")
                      or items[i - 1][0] == "define" and kind == "extern"):
            out.append("")
        out.append(text)
    return "\n".join(out)


def split_head(items):
    """The items ahead of the first function, and the rest."""
    for i, item in enumerate(items):
        if kind_of(item)[0] in ("asm", "function"):
            return items[:i], items[i:]
    return items, []


def read(path):
    with open(path) as f:
        return f.read()


def write(path, text):
    with open(path, "w") as f:
        f.write(text)


class Overlay:
    def __init__(self, groups, src, dst):
        self.src, self.dst = src, dst
        self.c = os.path.join(P.ROOT, "src", "effect", dst + ".c")
        self.h = os.path.join(P.ROOT, "include", "effect", dst + ".h")
        names, self.shared = pair_names(groups, src, dst)
        self.rename = renamer(names, 0x80190000 if src != dst else 0)
        base = lambda d, e: os.path.join(P.ROOT, d, "effect", src + e)
        self.src_h = split_items(read(base("include", ".h")))
        self.src_c = split_items(read(base("src", ".c")))
        self.old_h, self.old_c = read(self.h) if os.path.exists(self.h) else "", read(self.c)

    def bodies(self):
        """The source's functions that the target shares, renamed: {target name: text}."""
        out = {}
        for item in self.src_c:
            kind, name = kind_of(item)
            if kind != "function" or name not in self.shared:
                continue
            new = self.rename(item)
            if new is not None:
                out[self.shared[name]] = new
        return out

    def write(self, bodies):
        src_head, _ = split_head(self.src_c)
        dst_head, dst_rest = split_head(split_items(self.old_c))
        head_h = merge_head(self.src_h, split_items(self.old_h), self.rename, self.src, self.dst, set())
        in_c = {kind_of(self.rename(i) or i)[1] for i in src_head if kind_of(i)[0] != "include"}
        head_h = [(k, t) for k, t in head_h if k == "include" or kind_of(t)[1] not in in_c]
        in_h = {kind_of(t)[1] for k, t in head_h if k != "include"}
        # The comment that describes the file stays at its top.
        banner = [i for i in dst_head[:1] if i.startswith("/*")]
        src_head = [i for i in src_head if not i.startswith("/*")]
        dst_head = dst_head[len(banner):]
        head_c = merge_head(src_head, dst_head, self.rename, self.src, self.dst, in_h)
        rest = []
        static = {}
        for item in dst_rest:
            kind, name = kind_of(item)
            if kind in ("asm", "function"):
                if name in bodies and not (kind == "function" and plain(item) == plain(bodies[name])):
                    item, kind = bodies[name], "function"
                static[name] = kind == "function" and item.startswith("static ")
            rest.append((kind, item))
        head_c = [(k, re.sub(r"^static ", "", t) if k == "proto" and not static.get(kind_of(t)[1], True) else t)
                  for k, t in head_c]
        # A static prototype needs its function in this file.
        head_c = [(k, t) for k, t in head_c if k != "proto" or not t.startswith("static ") or kind_of(t)[1] in static]
        # What only the target declares goes when the functions that used it have.
        ours = {plain(self.rename(i) or i) for i in self.src_h + src_head}
        while True:
            text = P.strip_comments("\n".join(t for _, t in head_h + head_c + rest))
            count = collections.Counter(re.findall(r"\w+", text))
            unused = [t for k, t in head_h + head_c if k in ("type", "define", "extern", "proto")
                      and plain(t) not in ours and count[kind_of(t)[1]] == 1
                      and not kind_of(t)[1].endswith("_H")]
            if not unused:
                break
            head_h = [i for i in head_h if i[1] not in unused]
            head_c = [i for i in head_c if i[1] not in unused]
        guard = "EFFECT_%s_H" % self.dst.upper()
        head_h = [(k, t) for k, t in head_h if not (k == "define" and kind_of(t)[1].endswith("_H"))]
        write(self.h, "#ifndef %s\n#define %s\n\n%s\n\n#endif\n" % (guard, guard, join(head_h)))
        write(self.c, "".join(b + "\n" for b in banner) + join(head_c) + "\n\n" + join(rest) + "\n")

    def restore(self):
        write(self.c, self.old_c)
        if self.old_h:
            write(self.h, self.old_h)
        elif os.path.exists(self.h):
            os.remove(self.h)

    def build(self):
        """(matches, warnings, functions with errors, other errors)"""
        rel = os.path.relpath(self.c, P.ROOT)
        os.utime(self.c)
        for _ in range(5):
            r = subprocess.run(["make", "verify-" + self.dst], cwd=P.ROOT, capture_output=True, text=True)
            text = r.stdout + r.stderr
            # make reads every overlay's .dep file, and another job may be half way through one.
            if not re.search(r"\.dep:\d+: \*\*\*", text):
                break
        lines = read(self.c).split("\n")
        bad, other = set(), []
        for m in re.finditer(r"^(\S+?):(\d+): (?!warning)(.*)$", text, re.M):
            name = None
            if m.group(1) == rel:
                for i in range(min(int(m.group(2)), len(lines)) - 1, -1, -1):
                    f = re.match(r"[A-Za-z_][^;=]*?\b(\w+)\([^;]*\)\s*\{", lines[i])
                    if f:
                        name = f.group(1)
                        break
            if name:
                bad.add(name)
            else:
                other.append(m.group(0))
        other += re.findall(r"^.*undefined reference.*$", text, re.M)
        warnings = re.findall(r"^%s:\d+: warning: .*$" % re.escape(rel), text, re.M)
        return r.returncode == 0 and "MATCH!" in text, warnings, bad, other


def first_difference(overlay, addrs):
    """The function the first differing byte of a built overlay belongs to."""
    new = os.path.join(P.ROOT, "build", "ovl", overlay.dst)
    built = [f for f in os.listdir(new) if f.endswith(".ovl")]
    if not built:
        return None
    a = open(os.path.join(new, built[0]), "rb").read()
    b = open(os.path.join(P.ROOT, "original", "bin", "battle", "mag", built[0]), "rb").read()
    at = next((i for i in range(min(len(a), len(b))) if a[i] != b[i]), None)
    if at is None:
        return None
    base = min(addrs.values())
    owner = [n for n, v in addrs.items() if v - base <= at]
    return max(owner, key=addrs.get)


def refresh(job):
    src, dst = job
    with open(P.GROUPS) as f:
        groups = json.load(f)
    overlay = Overlay(groups, src, dst)
    addrs = {m["name"]: int(m["addr"], 16) for g in groups for m in g["members"] if m["binary"] == dst}
    ok, before, _, _ = overlay.build()
    if not ok:
        return {"effect": dst, "status": "failed", "reason": "didn't match before"}
    bodies = overlay.bodies()
    left = []
    for _ in range(80):
        overlay.write(bodies)
        ok, warnings, bad, other = overlay.build()
        if ok:
            break
        bad &= set(bodies)
        if not bad and not other:
            name = first_difference(overlay, addrs)
            bad = {name} & set(bodies)
        if not bad:
            overlay.restore()
            return {"effect": dst, "status": "failed", "reason": other[:5] or "no function to blame", "left": left}
        left += sorted(bad)
        for name in bad:
            del bodies[name]
    if not ok or len(warnings) > len(before):
        overlay.restore()
        return {"effect": dst, "status": "failed", "left": left,
                "reason": ["%d warnings, %d before" % (len(warnings), len(before))] + warnings[:5]}
    was = {kind_of(i)[1] for i in split_items(overlay.old_c) if kind_of(i)[0] == "asm"}
    now = {kind_of(i)[1] for i in split_items(read(overlay.c)) if kind_of(i)[0] == "asm"}
    return {"effect": dst, "status": "matched", "new": len(was - now), "left": left}


def family(groups, src):
    count = collections.Counter()
    for grp in groups:
        members = collections.Counter(m["binary"] for m in grp["members"] if m["tier"] == "effects")
        if members[src]:
            for effect, n in members.items():
                if n == members[src]:
                    count[effect] += n
    return sorted(e for e, n in count.items() if n >= FAMILY and e != src
                  and len(P.overlay_sources(e)) == 1)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("source")
    ap.add_argument("targets", nargs="*")
    ap.add_argument("-j", "--jobs", type=int, default=2)
    args = ap.parse_args()
    with open(P.GROUPS) as f:
        groups = json.load(f)
    targets = args.targets or family(groups, args.source)
    done = []
    with multiprocessing.Pool(args.jobs) as pool:
        for row in pool.imap_unordered(refresh, [(args.source, t) for t in targets]):
            print(json.dumps(row), flush=True)
            if row["status"] == "matched":
                done.append(row["effect"])
    P.add_to_effects(done)
    print("%d of %d overlays match" % (len(done), len(targets)))


if __name__ == "__main__":
    main()
