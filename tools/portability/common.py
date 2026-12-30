"""Shared helpers for the portability checks in this directory.

Each check finds C that matches the PS1 binary but breaks a native build. A finding that
isn't fixed goes in the check's baseline file, config/portability/<check>.txt, one per line:
the finding's key, then `#` and the reason (see run.py).
"""
import bisect
import multiprocessing
import os
import re
import sys

import yaml

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
MAIN = "SLUS_008.92"
SOURCE_TYPES = ("c", ".data", ".rodata", ".bss")


def _binaries():
    conf = yaml.safe_load(open(os.path.join(ROOT, "config", "ff8.yaml")))
    defaults = conf["defaults"]["options"]
    out = {}
    for b in conf["binaries"]:
        name = b["name"]
        opts = dict(defaults)
        opts.update(b.get("options", {}))
        opts = {k: v.format(name=name) if isinstance(v, str) else v for k, v in opts.items()}
        sources, hasm_sources, layout = [], [], []
        for seg in b["segments"]:
            if not isinstance(seg, dict):
                continue
            for sub in seg.get("subsegments", []):
                if isinstance(sub, list) and len(sub) >= 3 and sub[1] in SOURCE_TYPES + ("hasm",):
                    path = "%s/%s.c" % (opts["src_path"], sub[2])
                    which = hasm_sources if sub[1] == "hasm" else sources
                    if path not in which and os.path.exists(os.path.join(ROOT, path)):
                        which.append(path)
                if isinstance(sub, list) and "vram" in seg:
                    layout.append((seg["vram"] + sub[0] - seg["start"],
                                   "%s/%s.c" % (opts["src_path"], sub[2]) if sub[1:2] == ["c"] else None))
        under = []
        for f in opts.get("symbol_addrs_path", []):
            m = re.match(r"config/symbols\.(\w+?)(?:\.private)?\.txt$", f)
            if m:
                other = MAIN if m.group(1) == "main" else m.group(1)
                if other != name and other not in under:
                    under.append(other)
        params = os.path.join("include", "effect", "params", name)
        out[name] = {
            "sources": sources,
            # C for handwritten asm (src/lzs.c next to src/lzs.s): the PS1 build assembles the
            # .s and never sees the .c; the native port builds the .c.
            "hasm_sources": hasm_sources,
            "elf": opts["elf_path"],
            # where each subsegment starts: (address, its C file, or None for anything else)
            "layout": sorted(layout, key=lambda x: x[0]),
            "under": under,
            "includes": [params] if os.path.isdir(os.path.join(ROOT, params)) else [],
        }
    return out


_CACHE = {}


def binaries():
    """name -> {sources, elf, layout, under, includes}. `under` lists the binaries that stay loaded
    below this one (main first), from its symbol_addrs_path."""
    if "b" not in _CACHE:
        _CACHE["b"] = _binaries()
    return _CACHE["b"]


def source_at(name, address):
    """The C file whose code is at the address in the binary, None when it isn't C's."""
    layout = binaries()[name]["layout"]
    i = bisect.bisect_right(layout, address, key=lambda x: x[0])
    return layout[i - 1][1] if i else None


def built_binaries():
    """The binaries whose ELF exists, main first."""
    b = binaries()
    names = [n for n in b if os.path.exists(os.path.join(ROOT, b[n]["elf"]))]
    return sorted(names, key=lambda n: (n != MAIN, n.startswith("effect_"), n))


def each(func, items, jobs):
    """[func(item) for item in items] in up to `jobs` processes, in the items' order. They are
    forked, so func sees the module's globals as they are now, and only its result is sent back."""
    items = list(items)
    if jobs < 2 or len(items) < 2:
        return [func(item) for item in items]
    with multiprocessing.get_context("fork").Pool(min(jobs, len(items))) as pool:
        return pool.map(func, items, chunksize=1)


def short(name):
    return "main" if name == MAIN else name


def full(name):
    """A binary's name as binaries() keys it, from its name or short name ("main")."""
    return MAIN if name == "main" else name


def group(name):
    """A binary's name for baseline keys: every effect overlay is `effect`, since they share code
    and a finding in shared code shows up in each one built."""
    return "effect" if name.startswith("effect_") else short(name)


def is_sdk(path):
    return "/psxsdk/" in path or path.startswith("include/psxsdk")


def baseline_path(check):
    return os.path.join(ROOT, "config", "portability", check + ".txt")


def load_baseline(check):
    """key -> reason."""
    out = {}
    path = baseline_path(check)
    if not os.path.exists(path):
        return out
    for line in open(path):
        line = line.rstrip("\n")
        if not line.strip() or line.lstrip().startswith("#"):
            continue
        key, _, reason = line.partition(" # ")
        out[" ".join(key.split())] = reason.strip()
    return out


def report(check, findings, argv=None, in_scope=None):
    """Print the findings (key, detail) and exit.

    With --baseline, only findings missing from the baseline count, and baseline entries that
    no longer match anything are listed so they can be removed (a check that reads built ELFs
    can't see the effect overlays that weren't built, so these don't fail). Exit status 1 on
    any finding that counts. in_scope(key), when given, says which baseline entries the run
    could have found, for a run limited to some binaries."""
    argv = sys.argv[1:] if argv is None else argv
    seen = {}
    for key, detail in findings:
        seen.setdefault(" ".join(key.split()), detail)
    if "--baseline" not in argv:
        for key, detail in sorted(seen.items()):
            print(detail)
        print("%s: %d findings" % (check, len(seen)))
        return 1 if seen else 0
    base = load_baseline(check)
    new = sorted(k for k in seen if k not in base)
    stale = sorted(k for k in base if k not in seen and (in_scope is None or in_scope(k)))
    for k in new:
        print("new: " + seen[k])
        print("     baseline key: " + k)
    for k in stale:
        print("not found, remove from %s if fixed: %s" % (os.path.relpath(baseline_path(check), ROOT), k))
    print("%s: %d findings, %d in the baseline, %d new" % (check, len(seen), len(seen) - len(new), len(new)))
    return 1 if new else 0
