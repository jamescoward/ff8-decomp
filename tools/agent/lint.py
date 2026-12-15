#!/usr/bin/env python3
"""Reject matches that cheat, or that would get in the way of a port.

Looks only at lines the change adds (git diff against BASE, default origin/main)
under src/, include/ and config/. Errors fail the run; warnings go to the
reviewer, who decides.

Usage:
    python3 tools/agent/lint.py [--base REF]
"""
import argparse
import os
import re
import subprocess
import sys

# Raw PSX RAM, scratchpad or hardware register addresses instead of symbols. An address inside
# PSX_RAM(type, addr) is allowed: it marks a site where a symbol would change the output.
RAW_ADDRESS_RE = re.compile(r"\b0x(80|A0|1[fF]80)[0-9A-Fa-f]{4,6}\b")
PSX_RAM_RE = re.compile(r"\bPSX_RAM\s*\([^(),]*(\([^()]*\)[^(),]*)*,\s*0x80[0-9A-Fa-f]{6}\s*\)")

ERRORS = [
    (RAW_ADDRESS_RE, "raw PSX address; use a symbol, or PSX_RAM where a symbol can't match"),
    (re.compile(r"\b(__asm__|asm)\s*(volatile\s*)?\("), "inline asm"),
    (re.compile(r"\bregister\b.*\b(asm|__asm__)\s*\("), "register pinning"),
    (re.compile(r"\bNONMATCHING\b"), "use the guarded NON_MATCHING form (see AGENTS.md)"),
    (re.compile(r"for\s*\(\s*;\s*;\s*\)"), "write endless loops as while (1)"),
    (re.compile(r"^\s+extern\b"), "extern inside a function body; include the owner's header"),
    (re.compile(r"Co-Authored-By|Generated with", re.I), "AI attribution"),
]

WARNINGS = [
    (re.compile(r"\bvolatile\b"), "volatile: needed, or forcing a match?"),
    (re.compile(r"\bregister\b"), "register keyword"),
    (re.compile(r"\(\s*(u8|s8|u16|s16|u32|s32|char|short|int|long)\s*\*\s*\)\s*\(?\s*\w+\s*\+\s*0x"),
     "pointer arithmetic with a raw offset; use a struct field"),
    (re.compile(r"—|→"), "em dash or arrow in a comment"),
    (re.compile(r"\bdo\s*\{\s*\}\s*while\s*\(\s*0\s*\)"), "empty do-while, a match trick?"),
]

GOTO_LIMIT = 2

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
INCLUDE_ASM_RE = re.compile(r'INCLUDE_ASM\(\s*"([^"]+)"\s*,\s*(\w+)\s*\)')
# A function definition at file scope with its brace on the same line, as the style puts it.
DEFINITION_RE = re.compile(r"^(?!static\b|typedef\b|struct\b|union\b|enum\b)"
                           r"[A-Za-z_][\w\s\*]*?\b(\w+)\s*\([^;]*\)\s*\{\s*$")


def added_lines(base):
    diff = subprocess.run(
        ["git", "diff", "-U0", base, "--", "src", "include", "config"],
        capture_output=True, text=True, check=True).stdout
    path, lineno = None, 0
    for line in diff.splitlines():
        if line.startswith("+++ "):
            path = line[6:] if line.startswith("+++ b/") else None
        elif line.startswith("@@"):
            lineno = int(re.search(r"\+(\d+)", line).group(1))
        elif line.startswith("+") and path:
            yield path, lineno, line[1:]
            lineno += 1
        elif line.startswith("-") and not line.startswith("--- ") and path and path.startswith("config/symbols"):
            yield path, 0, "\0REMOVED " + line[1:]


def strip_comment(code):
    code = re.sub(r"/\*.*?\*/", "", code)
    return code.split("//")[0]


def check_guards(path):
    """Every #ifdef NON_MATCHING must keep the INCLUDE_ASM in its #else."""
    problems = []
    try:
        lines = open(path, errors="replace").read().splitlines()
    except OSError:
        return problems
    i = 0
    while i < len(lines):
        if re.match(r"\s*#\s*ifdef\s+NON_MATCHING\b", lines[i]):
            start, depth, saw_else, saw_asm = i, 1, False, False
            i += 1
            while i < len(lines) and depth:
                l = lines[i]
                if re.match(r"\s*#\s*if", l):
                    depth += 1
                elif re.match(r"\s*#\s*endif", l):
                    depth -= 1
                elif depth == 1 and re.match(r"\s*#\s*else", l):
                    saw_else = True
                elif saw_else and "INCLUDE_ASM" in l:
                    saw_asm = True
                i += 1
            if not (saw_else and saw_asm):
                problems.append((path, start + 1, "NON_MATCHING block without #else INCLUDE_ASM"))
            continue
        i += 1
    return problems


def asm_layout(folder):
    """Split an INCLUDE_ASM folder into (binary root, unit), e.g. ("asm/ovl/battle", "bc_object15")."""
    parts = folder.rstrip("/").split("/")
    if "nonmatchings" not in parts:
        return None, None
    i = parts.index("nonmatchings")
    return "/".join(parts[:i]), "/".join(parts[i + 1:])


def unit_of(src_path):
    """The binary root and unit of a source file, from the INCLUDE_ASM folders it uses."""
    for text in (git_show("HEAD", src_path), read(src_path)):
        for m in INCLUDE_ASM_RE.finditer(text or ""):
            root, unit = asm_layout(m.group(1))
            if root is not None:
                return root, unit
    return None, None


def git_show(ref, path):
    r = subprocess.run(["git", "show", "%s:%s" % (ref, path)], cwd=ROOT,
                       capture_output=True, text=True)
    return r.stdout if r.returncode == 0 else None


def read(path):
    try:
        return open(os.path.join(ROOT, path), errors="replace").read()
    except OSError:
        return None


def library_names(base, cache={}):
    """Names of the shared effect library that some effect overlay's symbols file had at base.

    src/effect/lib is one source linked into many effect overlays, and its C refers to its
    functions and globals by name. An overlay that starts to link a library file needs those
    names at its own addresses, so there they are the library's existing names, not new ones.
    """
    if base not in cache:
        r = subprocess.run(["git", "grep", "-h", "-o", "-E", r"^\s*\w+\s*=", base, "--",
                            "config/symbols.effect_*.txt"], cwd=ROOT, capture_output=True, text=True)
        had = {line.split("=")[0].strip() for line in r.stdout.splitlines()}
        used = set()
        for d in ("src/effect/lib", "include/effect/lib"):
            full = os.path.join(ROOT, d)
            for fn in os.listdir(full) if os.path.isdir(full) else []:
                used |= set(re.findall(r"\b[A-Za-z_]\w*\b", read(os.path.join(d, fn)) or ""))
        cache[base] = had & used
    return cache[base]


def binary_root(path):
    parts = path.split("/")
    for marker in ("data", "matchings", "nonmatchings"):
        if marker in parts:
            return "/".join(parts[:parts.index(marker)])
    return None


def users_outside(name, root, unit, src_path):
    """Places outside src_path's own unit that call or point at function `name`."""
    asm_hits, defined_in = [], set()
    use = re.compile(r"\b(jal|\.word)\s+%s\b" % re.escape(name))
    for dirpath, _, filenames in os.walk(os.path.join(ROOT, "asm")):
        for fn in filenames:
            if not fn.endswith(".s"):
                continue
            rel = os.path.relpath(os.path.join(dirpath, fn), ROOT)
            text = read(rel) or ""
            if name not in text:
                continue
            here = binary_root(rel)
            own_unit = here == root and (
                "/%s/" % unit in rel or os.path.basename(rel).startswith(unit + "."))
            if re.search(r"\bglabel\s+%s\b" % re.escape(name), text) and not own_unit:
                defined_in.add(here)
            if use.search(text) and not own_unit:
                asm_hits.append((here, rel))
    users = [rel for here, rel in asm_hits if here == root or here not in defined_in]
    word = re.compile(r"\b%s\b" % re.escape(name))
    for dirpath, _, filenames in os.walk(os.path.join(ROOT, "src")):
        for fn in filenames:
            rel = os.path.relpath(os.path.join(dirpath, fn), ROOT)
            if not fn.endswith(".c") or rel == src_path:
                continue
            text = read(rel) or ""
            if not word.search(text):
                continue
            if any(m.group(2) == name for m in INCLUDE_ASM_RE.finditer(text)):
                continue
            if any(DEFINITION_RE.match(l) and DEFINITION_RE.match(l).group(1) == name
                   for l in text.splitlines()):
                continue
            # A static function of the same name is that file's own (another binary's placeholder).
            if re.search(r"^static\b[^;{(]*\b%s\s*\(" % re.escape(name), text, re.M):
                continue
            users.append(rel)
    return users


def check_public_prototypes(defined):
    """A function the change defines that other units use needs a prototype in its header."""
    problems = []
    for path, n, name in defined:
        root, unit = unit_of(path)
        if root is None:
            continue
        users = users_outside(name, root, unit, path)
        if not users:
            continue
        header = "include/" + path[len("src/"):-len(".c")] + ".h"
        text = read(header)
        if text and re.search(r"\b%s\s*\([^;{]*\)\s*;" % re.escape(name), text, re.S):
            continue
        problems.append((path, n, "%s is used outside its file (%s) but has no prototype in %s"
                         % (name, users[0], header)))
    return problems


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--base", default="origin/main")
    args = p.parse_args()

    errors, warnings, gotos, touched, defined = [], [], {}, set(), []
    for path, n, text in added_lines(args.base):
        if path.startswith("config/symbols"):
            # Names need a human to verify them in the running game.
            if text.startswith("\0REMOVED "):
                old = text[len("\0REMOVED "):]
                if not re.match(r"\s*((func|D|jtbl|L)_[0-9A-Fa-f]+\b|//|$)", old):
                    errors.append((path, n, "verified name removed or changed: " + old.strip()))
            elif not re.match(r"\s*((func|D|jtbl|L)_[0-9A-Fa-f]+\s*=|//|$)", text) and not (
                    re.match(r"config/symbols\.effect_\d+\.txt$", path)
                    and text.split("=")[0].strip() in library_names(args.base)):
                errors.append((path, n, "new name in symbols file; names need human verification"))
            continue
        touched.add(path)
        code = strip_comment(text)
        if path.startswith("src/") and path.endswith(".c") and "/psxsdk/" not in path:
            m = DEFINITION_RE.match(code)
            if m:
                defined.append((path, n, m.group(1)))
        for rx, msg in ERRORS:
            target = text if "attribution" in msg or "dash" in msg else code
            if rx is RAW_ADDRESS_RE:
                target = PSX_RAM_RE.sub("PSX_RAM()", target)
            if rx.search(target):
                errors.append((path, n, msg))
        for rx, msg in WARNINGS:
            target = text if "dash" in msg else code
            if rx.search(target):
                warnings.append((path, n, msg))
        if re.search(r"\bgoto\b", code):
            gotos[path] = gotos.get(path, 0) + 1

    for path, count in gotos.items():
        if count > GOTO_LIMIT:
            warnings.append((path, 0, f"{count} new gotos"))
    for path in touched:
        if path.endswith((".c", ".h")):
            errors.extend(check_guards(path))
    errors.extend(check_public_prototypes(defined))

    for kind, items in (("error", errors), ("warning", warnings)):
        for path, n, msg in items:
            print(f"{kind}: {path}:{n}: {msg}")
    print(f"lint: {len(errors)} errors, {len(warnings)} warnings")
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
