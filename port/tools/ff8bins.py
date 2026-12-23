# SPDX-License-Identifier: GPL-3.0-or-later
"""The game's binaries as the port's link sees them, from config/ff8.yaml and the symbol files.

Shared by port/tools/gen_link.py, which needs no disc, and port/tools/gen_relocs.py, which reads
the disc's binaries and the decompilation's split of them (asm/). Only gen_relocs.py touches a
Binary's bytes.
"""
import fnmatch
import os
import re
import subprocess

import yaml

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
MAIN = "SLUS_008.92"

RAM_LO, RAM_HI = 0x80000000, 0x80200000
SPAD_LO, SPAD_HI = 0x1F800000, 0x1F800400
ADDR_NAME = re.compile(r"^(?:func|D|jtbl|jpt)_([0-9A-F]{8})$")
SYMBOL_LINE = re.compile(r"^\s*(\w+)\s*=\s*(0x[0-9A-Fa-f]+)\s*;(.*)$")
INCLUDE_ASM = re.compile(r'INCLUDE_ASM\(\s*"([^"]+)"\s*,\s*(\w+)\s*\)')

# Subsegment types whose bytes are code. Everything else in a binary is data.
TEXT_TYPES = {"c", "asm", "hasm", "textbin"}

# Each load address's slot (docs/port-design.md section 6): the overlays loaded at the
# addresses of one slot replace each other.
SLOTS = {
    0x80098000: 0,                                  # mode overlays
    0x80190000: 1, 0x801A0000: 1, 0x801B0000: 1,    # battle effects
    0x801E2800: 2,                                  # menu screens
    0x801EF800: 3,                                  # menumain
    0x801E8000: 4,                                  # movie
    0x801E5800: 5,                                  # menu screens loaded beside one at 0x801E2800
    0x8013E000: 6,                                  # battle stages
}
SLOT_COUNT = 7


def short(name):
    return "main" if name == MAIN else name


class NotSplit(Exception):
    """A binary config/ff8.yaml has as one raw block: an effect overlay nobody has split yet."""


class Binary:
    def __init__(self, conf, defaults):
        self.full = conf["name"]
        self.name = short(self.full)
        opts = dict(defaults)
        opts.update(conf.get("options", {}))
        opts = {k: v.format(name=self.full) if isinstance(v, str) else v for k, v in opts.items()}
        self.target = opts["target_path"]
        self.asm_path = opts["asm_path"]
        self.src_path = opts["src_path"]
        self.symbol_files = list(opts.get("symbol_addrs_path", []))
        self.under = []
        for f in self.symbol_files:
            m = re.match(r"config/symbols\.(\w+?)(?:\.private)?\.txt$", f)
            if m and m.group(1) != self.name and m.group(1) not in self.under:
                self.under.append(m.group(1))
        code = [s for s in conf["segments"] if isinstance(s, dict) and s.get("type") == "code"]
        if len(code) != 1:
            raise NotSplit(self.full)
        seg = code[0]
        self.start = seg["start"]
        self.vram = seg["vram"]
        self.bss_size = seg.get("bss_size", 0)
        self.end = [s for s in conf["segments"] if isinstance(s, list)][-1][0]
        # (file offset, type, name) of each subsegment, then spans [lo, hi) with their kind
        subs = []
        for s in seg.get("subsegments", []):
            if isinstance(s, list):
                subs.append((s[0], s[1] if len(s) > 1 else "bin", s[2] if len(s) > 2 else ""))
            elif isinstance(s, dict):
                subs.append((s["start"], s["type"], s.get("name", "")))
        subs.sort(key=lambda s: s[0])
        self.spans = []
        self.types = {off: kind for off, kind, _ in subs}
        bss = [off for off, kind, _ in subs if kind in ("bss", ".bss")]
        self.bss_start = bss[0] if bss else self.end
        for i, (off, kind, name) in enumerate(subs):
            hi = subs[i + 1][0] if i + 1 < len(subs) else self.end
            if kind in ("bss", ".bss"):
                continue
            if hi > off:
                self.spans.append((off, hi, "text" if kind in TEXT_TYPES else "data", name))
        self.slot = SLOTS.get(self.vram) if self.name != "main" else None
        self._bytes = None
        self._text = None

    def vram_of(self, off):
        return self.vram + off - self.start

    def off_of(self, vram):
        return vram - self.vram + self.start

    def ram_range(self):
        """[lo, hi) of the RAM the loaded binary covers, .bss included."""
        return self.vram_of(self.start), self.vram_of(self.end) + self.bss_size

    def bss_range(self):
        """[lo, hi) of the binary's .bss: from its first bss subsegment, or the end of its file
        when it has none, for bss_size bytes."""
        lo = self.vram_of(self.bss_start)
        return lo, lo + self.bss_size

    def text_ranges(self):
        return [(self.vram_of(lo), self.vram_of(hi)) for lo, hi, kind, _ in self.spans if kind == "text"]

    def data_spans(self):
        """File offset ranges of the binary's data."""
        return [(lo, hi) for lo, hi, kind, _ in self.spans if kind == "data"]

    def in_code(self, vram):
        """Whether vram is in a subsegment of C or handwritten asm."""
        return any(self.vram_of(lo) <= vram < self.vram_of(hi)
                   for lo, hi, kind, _ in self.spans if kind == "text" and self.types[lo] in ("c", "hasm"))

    def in_text(self, vram):
        if self._text is None:
            self._text = self.text_ranges()
        return any(lo <= vram < hi for lo, hi in self._text)

    @property
    def bytes(self):
        if self._bytes is None:
            with open(os.path.join(ROOT, self.target), "rb") as f:
                self._bytes = f.read()
        return self._bytes


_CACHE = {}


def binaries():
    """name -> Binary for every split binary in config/ff8.yaml (main is "main")."""
    if "bins" not in _CACHE:
        conf = yaml.safe_load(open(os.path.join(ROOT, "config", "ff8.yaml")))
        defaults = conf["defaults"]["options"]
        out = {}
        for b in conf["binaries"]:
            try:
                bi = Binary(b, defaults)
            except NotSplit:
                continue
            out[bi.name] = bi
        _CACHE["bins"] = out
    return _CACHE["bins"]


# How the build's targets come from the disc (tools/extract/extractdisc.py): each overlay is a
# file in FF8DISC1.IMG, at the sector and size its lock file gives, LZS-packed or not.
BIN_CONFIG = "config/original_bin.yaml"
IMG_LOCK = "config/SLUS_008.92_FF8DISC1.IMG.lock.yaml"
BIN_DIR = "original/bin/"


def disc_file(bi):
    """(sector in FF8DISC1.IMG, size there, LZS-packed) of a binary's file, or None (main)."""
    if "disc" not in _CACHE:
        entries = yaml.safe_load(open(os.path.join(ROOT, BIN_CONFIG)))["files"]
        lock = yaml.safe_load(open(os.path.join(ROOT, IMG_LOCK)))["entries"]
        out = {}
        for e in entries:
            dst = os.path.normpath(e["dst"])
            for f in lock:
                if fnmatch.fnmatchcase(f["path"], e["src"]):
                    rel = os.path.normpath(os.path.join(dst, os.path.basename(f["path"])))
                    out[BIN_DIR + rel] = (f["sector"], f["size"], bool(e["lzs"]))
        _CACHE["disc"] = out
    return _CACHE["disc"].get(bi.target)


def read_symbols(path):
    """name -> (address, type) of a symbol file; the type is that of its type: comment, or ""."""
    out = {}
    full = os.path.join(ROOT, path)
    if not os.path.exists(full):
        return out
    for line in open(full):
        m = SYMBOL_LINE.match(line)
        if m:
            t = re.search(r"type:(\w+)", m.group(3))
            out[m.group(1)] = (int(m.group(2), 16), t.group(1) if t else "")
    return out


def own_symbol_files(bi):
    """The symbol files that belong to a binary itself (not those of the binaries under it)."""
    own = []
    for f in bi.symbol_files:
        m = re.match(r"config/symbols\.(\w+?)(?:\.private)?\.txt$", f)
        if m and m.group(1) == bi.name:
            own.append(f)
    priv = "config/symbols.%s.private.txt" % bi.name
    if os.path.exists(os.path.join(ROOT, priv)) and priv not in own:
        own.append(priv)
    return own


def symbols_of(bi):
    """name -> (address, type) of the symbols a binary's own symbol files define."""
    out = {}
    for f in own_symbol_files(bi):
        out.update(read_symbols(f))
    return out


def tracked_sources(bi):
    """The C files of a binary that git tracks, from its segments' subsegment names."""
    if "tracked" not in _CACHE:
        _CACHE["tracked"] = set(subprocess.run(["git", "ls-files", "src/*.c"], cwd=ROOT, capture_output=True,
                                               text=True, check=True).stdout.split())
    out = []
    for _, _, _, name in bi.spans:
        path = "%s/%s.c" % (bi.src_path, name)
        if path in _CACHE["tracked"] and path not in out:
            out.append(path)
    return out


def is_function(bi, name, addr, t):
    """Whether a symbol file entry is a function: typed so, named so, or untyped in the binary's
    compiled code (a textbin or asm block in .text can be data)."""
    return t == "func" or name.startswith("func_") or (t == "" and bi.in_code(addr))


def named_address(bi, name):
    """The address in a placeholder name (func_XXXXXXXX), when it is in the binary's code."""
    m = ADDR_NAME.match(name)
    addr = int(m.group(1), 16) if m and name.startswith("func_") else None
    return addr if addr is not None and bi.in_text(addr) else None


def functions(bins):
    """binary -> {function name: address} from the symbol files (type:func) and the asm functions
    named by address. A function C names whose address no file gives isn't listed; gen_link.py
    adds those from the objects with no address."""
    out = {b: {} for b in bins}
    for b, bi in bins.items():
        for name, (addr, t) in symbols_of(bi).items():
            # main's file also names the overlays' entry points it calls (FieldMain, ...): a
            # function belongs to the binary whose code holds it.
            if is_function(bi, name, addr, t) and bi.in_text(addr):
                out[b][name] = addr
    files = subprocess.run(["git", "ls-files", "src/*.c"], cwd=ROOT, capture_output=True, text=True,
                           check=True).stdout.split()
    for path in files:
        if "/psxsdk/" in path:
            continue
        text = open(os.path.join(ROOT, path), errors="replace").read()
        for folder, name in INCLUDE_ASM.findall(text):
            parts = folder.split("/")
            b = parts[2] if len(parts) > 2 and parts[1] == "ovl" else "main"
            m = ADDR_NAME.match(name)
            if b in out and m and name.startswith("func_"):
                out[b].setdefault(name, int(m.group(1), 16))
    return out


def data_symbols(bins):
    """binary -> {data symbol name: address} from the binaries' own symbol files."""
    out = {}
    for b, bi in bins.items():
        out[b] = {n: a for n, (a, t) in symbols_of(bi).items()
                  if not is_function(bi, n, a, t) and not ADDR_NAME.match(n) or n.startswith(("D_", "jtbl_", "jpt_"))}
    return out
