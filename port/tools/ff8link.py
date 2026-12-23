# SPDX-License-Identifier: GPL-3.0-or-later
#
# Adapted from ff9-3ds tools/psxlink.py (https://github.com/maurizi/ff9-3ds, commit 41c3c74),
# which is CC0. Changed for FF8's binaries: lookups follow the binaries loaded under each one.
"""Which binary's function a name or a PS1 code address means.

Shared by port/tools/gen_link.py (the link, no disc) and port/tools/gen_relocs.py (the relocation
tables, from the disc), which must resolve alike.
"""
import re

TRAMP = "<trampoline>"
ADDEND = re.compile(r"^(\S+) \+ (-?\d+)$")


def prefix(name):
    """A binary's name prefix (docs/port-design.md section 6). main has none."""
    fixed = {"main": "", "battle": "bat_", "debug": "dbg_", "field": "fld_", "field_init": "fli_",
             "intro": "int_", "tripletriad": "tt_", "world": "wld_", "movie": "mvi_", "menumain": "mnu_"}
    if name in fixed:
        return fixed[name]
    if name.startswith("effect_"):
        return "e%s_" % name[len("effect_"):]
    if name.startswith("menu"):
        return "m%s_" % name[len("menu"):]
    return name + "_"


# Names the program gives a binary's symbol other than its prefix and name. main's `main` is the
# game's entry point (ff8main in src/main.c); the host's C runtime calls its own `main`, which is
# the port's (port/runtime/host/main.c), so the game's becomes ff8main.
RENAMES = {("main", "main"): "ff8main"}


def qualified(binary, name):
    """A binary's symbol as the program names it."""
    return RENAMES.get((binary, name), prefix(binary) + name)


class Resolver:
    """bins: name -> ff8bins.Binary; funcs: binary -> {function: address or None};
    defined: binary -> {global names its objects define}. Trampolines it decides on collect in
    .tramps (symbol -> [(binary, target symbol)]), and everything that needed a guess in .report."""

    def __init__(self, bins, funcs, defined):
        self.bins, self.funcs, self.defined = bins, funcs, defined
        self.starts = {b: {a: n for n, a in fs.items() if a is not None} for b, fs in funcs.items()}
        self.tramps = {}
        self.report = []

    def qualified(self, binary, name):
        return qualified(binary, name)

    def has(self, binary, name):
        return name in self.defined.get(binary, ()) or name in self.funcs.get(binary, {})

    def chain(self, src):
        """src, then the binaries loaded under it, nearest first (main last)."""
        return [src] + list(reversed(self.bins[src].under))

    def owner_of_name(self, src, name):
        """Which binary's `name` a reference from `src` means: its own or one under it, else the one
        other binary that has it. In a slot, even a single one goes through a trampoline: what is
        loaded there may be an overlay with no C yet, such as most battle stages."""
        for b in self.chain(src):
            if b in self.bins and self.has(b, name):
                return b
        m = re.match(r"func_([0-9A-F]{8})$", name)
        if m and self._own_code(src, int(m.group(1), 16), name):
            return None
        cands = sorted(b for b in self.bins if b not in self.chain(src) and self.has(b, name))
        return self._pick(src, name, cands, "xt_" + name)

    def _own_code(self, src, vram, what):
        """True, with a report, for an address in the code of src or a binary under it that no
        function of theirs starts at: it can't mean another binary's function."""
        for b in self.chain(src):
            if b in self.bins and self.bins[b].in_text(vram):
                self.report.append("own code: %s uses %s, in %s's code, where no function of it starts"
                                   % (src, what, b))
                return True
        return False

    def owner_of_addr(self, src, vram):
        """Which binary's function a code address used by `src` means (None: no function starts there)."""
        for b in self.chain(src):
            if vram in self.starts.get(b, {}):
                return b
        if self._own_code(src, vram, "0x%08X" % vram):
            return None
        cands = sorted(b for b in self.bins if b not in self.chain(src) and vram in self.starts.get(b, {}))
        return self._pick(src, "0x%08X" % vram, cands, "xt_%08X" % vram,
                          lambda c: self.starts[c][vram])

    def _pick(self, src, what, cands, tramp, name_in=None):
        if not cands:
            return None
        # A pointer in a data word (name_in) can only use the trampolines possible_trampolines() made.
        if len(cands) == 1 and (name_in or self.bins[cands[0]].slot is None):
            return cands[0]
        if any(self.bins[c].slot is None for c in cands):
            self.report.append("ambiguous: %s uses %s, which %s have, and not all of them are in a slot"
                               % (src, what, ", ".join(cands)))
            return None
        name_of = name_in or (lambda c: what)
        self.tramps[tramp] = [(c, self.qualified(c, name_of(c))) for c in cands]
        self.report.append("trampoline: %s uses %s, which %s have: dispatched on the loaded overlay"
                           % (src, what, ", ".join(cands)))
        return TRAMP

    def possible_trampolines(self, extra=()):
        """The trampolines a data word may need, made before the disc is read: one for each load
        address (a slot's entry points), and one for each address in `extra`
        (port/config/trampolines.txt), where several slotted binaries start a function.
        gen_relocs.py stops on a data word that needs one not made here."""
        wanted = {bi.vram for bi in self.bins.values() if bi.slot is not None} | set(extra)
        out = {}
        for v in sorted(wanted):
            cands = sorted(b for b, bi in self.bins.items() if bi.slot is not None and v in self.starts.get(b, {}))
            if len(cands) > 1:
                out["xt_%08X" % v] = [(c, self.qualified(c, self.starts[c][v])) for c in cands]
        return out


def native_index(bins, funcs, tramps):
    """Every native function a data word may point to, in a fixed order: the binaries' functions
    (qualified), then the trampolines. psxrel.bin names a code pointer by its position here."""
    names = set()
    for b in bins:
        for n in funcs.get(b, {}):
            names.add(qualified(b, n))
    return sorted(names) + sorted(set(tramps) - names)
