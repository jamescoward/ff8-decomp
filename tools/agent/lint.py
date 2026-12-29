#!/usr/bin/env python3
"""Reject matches that cheat, or that would get in the way of a port.

Looks only at lines the change adds (git diff against the commit where it left BASE, default
origin/main, plus files git doesn't track yet) under src/, include/ and config/. What BASE has
gained or lost since then isn't the change's. Errors fail the run; warnings go to the reviewer,
who decides.

When the change merges in a commit of upstream's main (UPSTREAM_URL), a line that is identical
in upstream's copy of the same file is upstream's, not ours: such an added line is skipped, and
so is a removed line that upstream's file also lacks.

Usage:
    python3 tools/agent/lint.py [--base REF]
    python3 tools/agent/lint.py --all [-v]

--all runs the rules over every line of every tracked C file and header instead, and prints
how many findings each rule has (-v lists them). It never fails: it is there to measure a rule
against the code that already exists.
"""
import argparse
import bisect
import os
import re
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "tools", "portability"))

PATHS = ("src", "include", "config", "tools")
UPSTREAM_URL = "https://github.com/roengstrom/ff8-decomp"
PRIMITIVES = "u8|s8|u16|s16|u32|s32|char|short|int|long|void"

# An address inside PSX_RAM(type, addr) is allowed: it marks a site where a symbol would
# change the output.
PSX_RAM_RE = re.compile(r"\bPSX_RAM\s*\([^(),]*(\([^()]*\)[^(),]*)*,\s*0[xX]80[0-9A-Fa-f]{6}\s*\)")
# Whole addresses are eight hex digits (or a decimal number just as large); shorter literals
# such as 0x800000 are flags.
HEX8_RE = re.compile(r"\b0[xX]([0-9A-Fa-f]{8})[uUlL]*\b")
DECIMAL_RE = re.compile(r"(?<![\w.])([1-9][0-9]{8,9})[uUlL]*\b")
# The high half of an address, shifted or multiplied into place.
HIGH_HALF_RE = re.compile(r"\b0[xX](80[0-7][0-9A-Fa-f]|[aA]0[0-7][0-9A-Fa-f]|[19bB][fF][8cC]0)[uUlL]*"
                          r"\s*\)*\s*(<<\s*(16|0[xX]10)\b|\*\s*(65536|0[xX]10000)\b)")

ASM_FREE = ("include/include_asm.h", "include/psxsdk/", "src/psxsdk/")
# The inline asm macros the owner allowed outside the SDK (AGENTS.md, "Portable code"): each only in
# its own file, and only word for word.
ALLOWED_ASM = {
    "include/effect/gte_func_801934CC.h": (r'''#define gte_func_801934CC() __asm__ volatile ( \
    "mtc2   $0, $0;" \
    "mtc2   $0, $1")
''',),
    "include/effect/gte_func_8019A970.h": (r'''#define gte_func_8019A970(r0) __asm__ volatile ( \
    "andi   $12, %0, 0xFFFF;" \
    "ctc2   $12, $0;" \
    "ctc2   $12, $2;" \
    "ctc2   $12, $4" \
    : \
    : "r"(r0) \
    : "$12")
''',),
    "include/effect/gte_func_801A00DC.h": (r'''#define gte_func_801A00DC(r0) __asm__ volatile ( \
    "swc2   $9, 0( %0 )" \
    : \
    : "r"(r0) \
    : "memory")
''',),
    "include/effect/gte_func_801A0138.h": (r'''#define gte_func_801A0138_nt(r0, r1, r2, r3) __asm__ volatile ( \
    "lh     $12, 0( %0 );" \
    "lw     $13, 0( %3 );" \
    "lh     $14, 2( %0 );" \
    "lw     $15, 4( %3 );" \
    "sub    $12, $12, $13;" \
    "sub    $14, $14, $15;" \
    "lh     $13, 4( %0 );" \
    "lw     $15, 8( %3 );" \
    "mtc2   $12, $9;" \
    "mtc2   $14, $10;" \
    "sub    $13, $13, $15;" \
    "mtc2   $13, $11;" \
    "sll    $14, $14, 16;" \
    "andi   $12, $12, 0xFFFF;" \
    ".word  0x4AA00428;" \
    "or     $12, $12, $14;" \
    "andi   $13, $13, 0xFFFF;" \
    "ctc2   $12, $8;" \
    "ctc2   $13, $9;" \
    "lh     $12, 0( %1 );" \
    "lw     $13, 0( %3 );" \
    "lh     $14, 2( %1 );" \
    "lw     $15, 4( %3 );" \
    "sub    $12, $12, $13;" \
    "sub    $14, $14, $15;" \
    "lh     $13, 4( %1 );" \
    "lw     $15, 8( %3 );" \
    "mtc2   $12, $9;" \
    "mtc2   $14, $10;" \
    "sub    $13, $13, $15;" \
    "mtc2   $13, $11;" \
    "sll    $13, $13, 16;" \
    "andi   $14, $14, 0xFFFF;" \
    "or     $13, $13, $14;" \
    "cfc2   $15, $9;" \
    "sll    $12, $12, 16;" \
    "or     $15, $15, $12;" \
    "ctc2   $15, $9;" \
    "ctc2   $13, $10;" \
    "mfc2   $12, $25;" \
    "mfc2   $13, $26;" \
    "mfc2   $14, $27;" \
    "add    $12, $12, $13;" \
    "add    $12, $12, $14;" \
    ".word  0x4AA00428;" \
    "ctc2   $12, $13;" \
    "lh     $12, 0( %2 );" \
    "lw     $13, 0( %3 );" \
    "lh     $14, 2( %2 );" \
    "lw     $15, 4( %3 );" \
    "sub    $12, $12, $13;" \
    "sub    $14, $14, $15;" \
    "lh     $13, 4( %2 );" \
    "lw     $15, 8( %3 );" \
    "mtc2   $12, $9;" \
    "mtc2   $14, $10;" \
    "sub    $13, $13, $15;" \
    "mtc2   $13, $11;" \
    "sll    $14, $14, 16;" \
    "andi   $12, $12, 0xFFFF;" \
    "or     $12, $12, $14;" \
    "ctc2   $12, $11;" \
    "ctc2   $13, $12;" \
    "mfc2   $12, $25;" \
    "mfc2   $13, $26;" \
    "mfc2   $14, $27;" \
    "add    $12, $12, $13;" \
    "add    $12, $12, $14;" \
    ".word  0x4AA00428;" \
    "ctc2   $12, $14;" \
    "lh     $12, 0( %2 );" \
    "lh     $13, 0( %1 );" \
    "lh     $14, 0( %0 );" \
    "sub    $12, $12, $13;" \
    "sub    $13, $13, $14;" \
    "ctc2   $12, $0;" \
    "mtc2   $13, $9;" \
    "mfc2   $12, $25;" \
    "mfc2   $13, $26;" \
    "mfc2   $14, $27;" \
    "add    $12, $12, $13;" \
    "add    $12, $12, $14;" \
    "ctc2   $12, $15;" \
    "lh     $12, 2( %2 );" \
    "lh     $13, 2( %1 );" \
    "lh     $14, 2( %0 );" \
    "sub    $12, $12, $13;" \
    "sub    $13, $13, $14;" \
    "ctc2   $12, $2;" \
    "mtc2   $13, $10;" \
    "lh     $12, 4( %2 );" \
    "lh     $13, 4( %1 );" \
    "lh     $14, 4( %0 );" \
    "sub    $12, $12, $13;" \
    "sub    $13, $13, $14;" \
    "ctc2   $12, $4;" \
    "mtc2   $13, $11;" \
    "nop;" \
    "nop;" \
    ".word  0x4B70000C;" \
    "mfc2   $12, $9" \
    : \
    : "r"(r0), "r"(r1), "r"(r2), "r"(r3) \
    : "$12", "$13", "$14", "$15")
''', r'''#define gte_func_801A0138_nq(r0, r1, r2, r3) __asm__ volatile ( \
    "lh     $12, 0( %0 );" \
    "lw     $13, 0( %3 );" \
    "lh     $14, 2( %0 );" \
    "lw     $15, 4( %3 );" \
    "sub    $12, $12, $13;" \
    "sub    $14, $14, $15;" \
    "lh     $13, 4( %0 );" \
    "lw     $15, 8( %3 );" \
    "mtc2   $12, $9;" \
    "mtc2   $14, $10;" \
    "sub    $13, $13, $15;" \
    "mtc2   $13, $11;" \
    "sll    $14, $14, 16;" \
    "andi   $12, $12, 0xFFFF;" \
    ".word  0x4AA00428;" \
    "or     $12, $12, $14;" \
    "andi   $13, $13, 0xFFFF;" \
    "ctc2   $12, $8;" \
    "ctc2   $13, $9;" \
    "lh     $12, 0( %1 );" \
    "lw     $13, 0( %3 );" \
    "lh     $14, 2( %1 );" \
    "lw     $15, 4( %3 );" \
    "sub    $12, $12, $13;" \
    "sub    $14, $14, $15;" \
    "lh     $13, 4( %1 );" \
    "lw     $15, 8( %3 );" \
    "mtc2   $12, $9;" \
    "mtc2   $14, $10;" \
    "sub    $13, $13, $15;" \
    "mtc2   $13, $11;" \
    "sll    $13, $13, 16;" \
    "andi   $14, $14, 0xFFFF;" \
    "or     $13, $13, $14;" \
    "cfc2   $15, $9;" \
    "sll    $12, $12, 16;" \
    "or     $15, $15, $12;" \
    "ctc2   $15, $9;" \
    "ctc2   $13, $10;" \
    "mfc2   $12, $25;" \
    "mfc2   $13, $26;" \
    "mfc2   $14, $27;" \
    "add    $12, $12, $13;" \
    "add    $12, $12, $14;" \
    ".word  0x4AA00428;" \
    "ctc2   $12, $13;" \
    "lh     $12, 0( %2 );" \
    "lw     $13, 0( %3 );" \
    "lh     $14, 2( %2 );" \
    "lw     $15, 4( %3 );" \
    "sub    $12, $12, $13;" \
    "sub    $14, $14, $15;" \
    "lh     $13, 4( %2 );" \
    "lw     $15, 8( %3 );" \
    "mtc2   $12, $9;" \
    "mtc2   $14, $10;" \
    "sub    $13, $13, $15;" \
    "mtc2   $13, $11;" \
    "sll    $14, $14, 16;" \
    "andi   $12, $12, 0xFFFF;" \
    "or     $12, $12, $14;" \
    "ctc2   $12, $11;" \
    "ctc2   $13, $12;" \
    "mfc2   $12, $25;" \
    "mfc2   $13, $26;" \
    "mfc2   $14, $27;" \
    "add    $12, $12, $13;" \
    "add    $12, $12, $14;" \
    ".word  0x4AA00428;" \
    "ctc2   $12, $14;" \
    "lh     $12, 0( %2 );" \
    "lh     $13, 0( %1 );" \
    "lh     $14, 0( %0 );" \
    "sub    $12, $12, $13;" \
    "sub    $13, $13, $14;" \
    "ctc2   $12, $0;" \
    "mtc2   $13, $9;" \
    "mfc2   $12, $25;" \
    "mfc2   $13, $26;" \
    "mfc2   $14, $27;" \
    "add    $12, $12, $13;" \
    "add    $12, $12, $14;" \
    "ctc2   $12, $15;" \
    "lh     $12, 2( %2 );" \
    "lh     $13, 2( %1 );" \
    "lh     $14, 2( %0 );" \
    "sub    $12, $12, $13;" \
    "sub    $13, $13, $14;" \
    "ctc2   $12, $2;" \
    "mtc2   $13, $10;" \
    "lh     $12, 4( %2 );" \
    "lh     $13, 4( %1 );" \
    "lh     $14, 4( %0 );" \
    "sub    $12, $12, $13;" \
    "sub    $13, $13, $14;" \
    "ctc2   $12, $4;" \
    "mtc2   $13, $11;" \
    "nop;" \
    "nop;" \
    ".word  0x4B70000C;" \
    "mfc2   $12, $9;" \
    "mfc2   $13, $10;" \
    "mfc2   $14, $11;" \
    "sh     $12, 0( %0 );" \
    "sh     $13, 2( %0 );" \
    "sh     $14, 4( %0 )" \
    : \
    : "r"(r0), "r"(r1), "r"(r2), "r"(r3) \
    : "$12", "$13", "$14", "$15", "memory")
''', r'''#define gte_func_801A0138_stbk(r0) __asm__ volatile ( \
    "cfc2   $12, $13;" \
    "cfc2   $13, $14;" \
    "cfc2   $14, $15;" \
    "sw     $12, 0( %0 );" \
    "sw     $13, 4( %0 );" \
    "sw     $14, 8( %0 )" \
    : \
    : "r"(r0) \
    : "$12", "$13", "$14", "memory")
''', r'''#define gte_func_801A0138_ldrot() __asm__ volatile ( \
    "cfc2   $12, $16;" \
    "cfc2   $13, $17;" \
    "cfc2   $14, $18;" \
    "ctc2   $12, $0;" \
    "ctc2   $13, $2;" \
    "ctc2   $14, $4" \
    : \
    : \
    : "$12", "$13", "$14")
''',),
    "include/effect/gte_func_801A0370.h": (r'''#define gte_func_801A0370_ld(r0, r1) __asm__ volatile ( \
    "lhu    $12, 0( %0 );" \
    "lhu    $13, 0( %1 );" \
    "nop;" \
    "sub    $12, $12, $13;" \
    "mtc2   $12, $9;" \
    "lhu    $12, 2( %0 );" \
    "lhu    $14, 2( %1 );" \
    "nop;" \
    "sub    $12, $12, $14;" \
    "mtc2   $12, $10;" \
    "lhu    $12, 4( %0 );" \
    "lhu    $15, 4( %1 );" \
    "nop;" \
    "sub    $12, $12, $15;" \
    "mtc2   $12, $11" \
    : \
    : "r"(r0), "r"(r1) \
    : "$12", "$13", "$14", "$15")
''', r'''#define gte_func_801A0370_st(r0) __asm__ volatile ( \
    "mfc2   $12, $9;" \
    "nop;" \
    "add    $12, $12, $13;" \
    "sh     $12, 0( %0 );" \
    "mfc2   $12, $10;" \
    "nop;" \
    "add    $12, $12, $14;" \
    "sh     $12, 2( %0 );" \
    "mfc2   $12, $11;" \
    "nop;" \
    "add    $12, $12, $15;" \
    "sh     $12, 4( %0 );" \
    "addiu  %0, %0, 8" \
    : "=r"(r0) \
    : "0"(r0) \
    : "$12", "$13", "$14", "$15", "memory")
''',),
    "include/effect/gte_func_801A0774.h": (r'''#define gte_func_801A0774(r0) __asm__ volatile ( \
    "lw     $13, 4( %0 );" \
    "lw     $12, 0( %0 );" \
    "sra    $14, $13, 16;" \
    "ctc2   $12, $8;" \
    "ctc2   $13, $9;" \
    "ctc2   $14, $13" \
    : \
    : "r"(r0) \
    : "$12", "$13", "$14")
''',),
    "include/effect/gte_func_801A119C.h": (r'''#define gte_func_801A119C_ldcm(r0) __asm__ ( \
    "lw     $12, 0( %0 );" \
    "lw     $13, 8( %0 );" \
    "lw     $14, 16( %0 );" \
    "ctc2   $12, $16;" \
    "ctc2   $13, $17;" \
    "ctc2   $14, $18" \
    : \
    : "r"(r0) \
    : "$12", "$13", "$14")
''', r'''#define gte_func_801A119C_rt(r0, r1) __asm__ volatile ( \
    "lh     $15, 0( %0 );" \
    "addiu  %0, %0, 2;" \
    "beqz   $15, 2f;" \
    "addi   $15, $15, -1;" \
    "lhu    $12, 0( %0 );" \
    "lhu    $13, 2( %0 );" \
    "lhu    $14, 4( %0 );" \
    "sll    $13, $13, 16;" \
    "or     $12, $12, $13;" \
    "1:;" \
    "mtc2   $12, $0;" \
    "mtc2   $14, $1;" \
    "addiu  %0, %0, 6;" \
    "addiu  %1, %1, 8;" \
    ".word  0x4A480012;" \
    "lhu    $13, 2( %0 );" \
    "lhu    $12, 0( %0 );" \
    "mfc2   $14, $9;" \
    "sll    $13, $13, 16;" \
    "or     $12, $12, $13;" \
    "mfc2   $13, $10;" \
    "andi   $14, $14, 0xFFFF;" \
    "sll    $13, $13, 16;" \
    "or     $13, $13, $14;" \
    "mfc2   $14, $11;" \
    "sw     $13, -8( %1 );" \
    "andi   $14, $14, 0xFFFF;" \
    "sw     $14, -4( %1 );" \
    "lhu    $14, 4( %0 );" \
    "bnez   $15, 1b;" \
    "addi   $15, $15, -1;" \
    "2:" \
    : "=r"(r0) \
    : "r"(r1), "0"(r0) \
    : "$12", "$13", "$14", "$15", "memory")
''',),
    "include/effect/gte_func_801A187C.h": (r'''#define gte_func_801A187C(r0) __asm__ volatile ( \
    "lh     $12, 0( %0 );" \
    "nop;" \
    "mtc2   $12, $8" \
    : \
    : "r"(r0) \
    : "$12")
''',),
    "include/effect/gte_func_801A2144.h": (r'''#define gte_func_801A2144_ld(r0) __asm__ volatile ( \
    "lhu    $12, 0( %0 );" \
    "lhu    $13, 2( %0 );" \
    "lhu    $14, 4( %0 );" \
    "sll    $13, $13, 16;" \
    "or     $12, $12, $13;" \
    "mtc2   $12, $0;" \
    "mtc2   $14, $1" \
    : \
    : "r"(r0) \
    : "$12", "$13", "$14")
''', r'''#define gte_func_801A2144_st(r0) __asm__ volatile ( \
    "mfc2   $12, $9;" \
    "mfc2   $13, $10;" \
    "mfc2   $14, $11;" \
    "sh     $12, 0( %0 );" \
    "sh     $13, 2( %0 );" \
    "andi   $14, $14, 0xFFFF;" \
    "sw     $14, 4( %0 )" \
    : \
    : "r"(r0) \
    : "$12", "$13", "$14", "memory")
''',),
    "include/effect/gte_func_801A459C.h": (r'''#define gte_func_801A459C(r0) __asm__ volatile ( \
    "lhu    $12, 0( %0 );" \
    "lhu    $13, 2( %0 );" \
    "nop;" \
    "sll    $13, $13, 16;" \
    "or     $12, $12, $13;" \
    "lhu    $13, 4( %0 );" \
    "mtc2   $12, $0;" \
    "mtc2   $13, $1" \
    : \
    : "r"(r0) \
    : "$12", "$13")
''',),
    "include/effect/gte_func_801A70DC.h": (r'''#define gte_func_801A70DC_ld(r0) __asm__ volatile ( \
    "lwc2   $0, 0( %0 )" \
    : \
    : "r"(r0))
''', r'''#define gte_func_801A70DC_st(r0) __asm__ volatile ( \
    "mfc2   $12, $9;" \
    "mfc2   $13, $10;" \
    "sh     $12, 0( %0 );" \
    "sh     $13, 2( %0 )" \
    : \
    : "r"(r0) \
    : "$12", "$13", "memory")
''',),
    "include/effect/gte_func_801ABBD8.h": (r'''#define gte_func_801ABBD8_ldbk(r0) __asm__ volatile ( \
    "lw     $12, 20( %0 );" \
    "lw     $13, 24( %0 );" \
    "ctc2   $12, $13;" \
    "lw     $14, 28( %0 );" \
    "ctc2   $13, $14;" \
    "ctc2   $14, $15" \
    : \
    : "r"(r0) \
    : "$12", "$13", "$14")
''', r'''#define gte_func_801ABBD8_ldrot(r0) __asm__ volatile ( \
    "andi   $12, %0, 0xFFFF;" \
    "ctc2   $12, $0;" \
    "ctc2   $12, $2;" \
    "ctc2   $12, $4;" \
    "ctc2   $0, $1;" \
    "ctc2   $0, $3" \
    : \
    : "r"(r0) \
    : "$12")
''',),
    "include/set_prim_len.h": (r'''#define setPrimLen(p, n) \
    __asm__ volatile ("ori $2, $0, " #n "; sb $2, 3(%0)" : : "r"(p) : "$2")
''',),
    "include/world/gte_func_800C3674.h": (r'''#define gte_func_800C3674(r0) __asm__ volatile ( \
    "mtc2   %0, $0" \
    : \
    : "r"(r0))
''',),
}
INCLUDE_ASM_LINE_RE = re.compile(r'^INCLUDE_(ASM|RODATA)\("asm[\w./]*", \w+\);[ \t]*$', re.M)
INCLUDE_ASM_RE = re.compile(r'INCLUDE_ASM\(\s*"([^"]+)"\s*,\s*(\w+)\s*\)')
ASM_LABEL_RE = re.compile(r"\bglabel\s+(\w+)")
ASM_USE_RE = re.compile(r"(?:\bjal|\.word)\s+(\w+)")

# (pattern, message, which text it reads: "raw", "code" (comments blanked) or "bare"
# (comments and string contents blanked))
ERRORS = [
    (re.compile(r"\bNONMATCHING\b"), "use the guarded NON_MATCHING form (see AGENTS.md)", "bare"),
    (re.compile(r"\bfor\s*\(\s*;\s*(1|TRUE|true)?\s*;\s*\)"), "write endless loops as while (1)", "bare"),
    (re.compile(r"^[ \t]*#[ \t]*if[ \t]+0\b", re.M), "#if 0 block; delete the code instead", "bare"),
    (re.compile(r"Co-Authored-By|Generated with", re.I), "AI attribution", "raw"),
    (re.compile(r"^[ \t]*#[ \t]*include[ \t]*[\"<][^\">\n]*\bport/", re.M),
     "include of the GPL port from the CC0 side", "code"),
    (re.compile(r"[@\\](brief|param|file|returns?|note|see|details)\b"),
     "Doxygen documentation; write it only when a person asks for it", "comments"),
    (re.compile(r"\bgetScratchAddr\s*\([^()]*\)\s*\)*\s*[-+]\s*(0[xX][0-9A-Fa-f]+|\d+)"),
     "raw offset from getScratchAddr; use a struct view and its fields", "bare"),
]

WARNINGS = [
    (re.compile(r"\bvolatile\b"), "volatile: needed, or forcing a match?", "bare"),
    (re.compile(r"\bregister\b"), "register keyword", "bare"),
    (re.compile(r"\(\s*(%s)\s*\*+\s*\)\s*\(?\s*&?[\w.>\-]+\s*\)?\s*\+\s*(0[xX][0-9A-Fa-f]+|\d+)\b" % PRIMITIVES),
     "pointer arithmetic with a raw offset; use a struct field", "bare"),
    (re.compile(r"\(\s*\(\s*(%s)\s*\*+\s*\)\s*&?[\w.>\-]+\s*\)\s*\[\s*(0[xX][0-9A-Fa-f]+|\d+)\s*\]" % PRIMITIVES),
     "a cast pointer indexed by a raw number; use a struct field", "bare"),
    (re.compile(r"—|→"), "em dash or arrow in a comment", "raw"),
    (re.compile(r"\bdo\s*\{\s*\}\s*while\s*\(\s*0\s*\)"), "empty do-while, a match trick?", "bare"),
]

GOTO_LIMIT = 2

# A function definition at file scope. The brace may be on the line after the signature.
DEFINITION_RE = re.compile(r"^(?!static\b|typedef\b|struct\b|union\b|enum\b|extern\b)"
                           r"[A-Za-z_][\w \t\*]*?\b(\w+)[ \t]*\((?:[^;{}()]|\([^()]*\))*\)\s*\{", re.M)
# A prototype at file scope that isn't static.
PROTOTYPE_RE = re.compile(r"^(?!static\b|typedef\b|return\b)(?:extern[ \t]+)?"
                          r"[A-Za-z_][\w \t\*]*?\b(\w+)[ \t]*\((?:[^;{}()]|\([^()]*\))*\)\s*;", re.M)
TYPEDEF_RE = re.compile(r"\btypedef\s+(?:struct|union|enum)\b\s*\w*\s*\{")
FUNC_DEFINE_RE = re.compile(r"^[ \t]*#[ \t]*define[ \t]+(FUNC_[0-9A-Fa-f]{8})_(\w+)[ \t]+(\S+)[ \t]*$", re.M)
VIEW_CAST_RE = re.compile(r"\(\s*(func_[0-9A-Fa-f]{8}_\w+)\s*\*\s*\)\s*&?\s*((?:D|g)_\w+)")
SCRATCH_RE = re.compile(r"\bgetScratchAddr\s*\(\s*([^()]*?)\s*\)")
# The scratchpad word battle threads point $gp at, as getScratchAddr counts it.
BATTLE_SCRATCH_BASE = 0xE4


def git(*args):
    return subprocess.run(["git"] + list(args), cwd=ROOT, capture_output=True, text=True)


def read(path):
    try:
        return open(os.path.join(ROOT, path), errors="replace").read()
    except OSError:
        return None


def git_show(ref, path):
    r = git("show", "%s:%s" % (ref, path))
    return r.stdout if r.returncode == 0 else None


def carried_header(path, n, base):
    """True when a Doxygen tag is the file header an effect overlay already had: splitting
    effect_NNN.c around a library run gives each new effect_NNN_XXXX.c the same header."""
    m = re.match(r"(src/effect/effect_\d+)_\w+\.c$", path)
    if not m or n > 4:
        return False
    old = git_show(base, m.group(1) + ".c") or ""
    line = ((read(path) or "").splitlines() + [""] * n)[n - 1]
    return "@brief" in old and ("@file" in line or line in old.splitlines())


def branch_point(base):
    """The commit where HEAD left base. CI checks out a merge made when the run was queued, and
    base can have moved on by the time this runs."""
    found = git("merge-base", base, "HEAD")
    if found.returncode:
        sys.exit("lint: %s and HEAD have no common commit (a shallow clone?)\n%s" % (base, found.stderr))
    return found.stdout.strip()


def changes(base):
    """What the change adds: path -> (set of added line numbers, removed lines). A file git
    doesn't track yet counts as added from its first line to its last."""
    out = {}
    diff = git("diff", "-U0", base, "--", *PATHS)
    if diff.returncode:
        sys.exit("lint: git diff against %s failed:\n%s" % (base, diff.stderr))
    path, lineno = None, 0
    for line in diff.stdout.splitlines():
        if line.startswith("+++ "):
            path = line[6:] if line.startswith("+++ b/") else None
            if path:
                out.setdefault(path, (set(), []))
        elif line.startswith("--- "):
            if line.startswith("--- a/"):
                out.setdefault(line[6:], (set(), []))
                path = line[6:]
        elif line.startswith("@@"):
            lineno = int(re.search(r"\+(\d+)", line).group(1))
        elif line.startswith("+") and path:
            out[path][0].add(lineno)
            lineno += 1
        elif line.startswith("-") and path:
            out[path][1].append(line[1:])
    untracked = git("ls-files", "--others", "--exclude-standard", "--", *PATHS).stdout
    for path in untracked.splitlines():
        text = read(path)
        if text is not None:
            out[path] = (set(range(1, len(text.splitlines()) + 1)), [])
    return out


def upstream_merged(base, notes):
    """The commits of upstream's main that merges between base and HEAD bring in: the newest
    such commit, or more than one when they don't follow each other. GitHub's own merge of the
    pull request into base doesn't count, and neither does a parent base already has."""
    head = git("rev-parse", "HEAD").stdout.strip()
    base_sha = git("rev-parse", base).stdout.strip()
    new = set(git("rev-list", "HEAD", "^" + base).stdout.split())

    def merged(*exclude):
        found = []
        for line in git("rev-list", "--merges", "--parents", "HEAD", "^" + base,
                        *exclude).stdout.splitlines():
            commit, first, *others = line.split()
            if not (commit == head and first == base_sha):
                found += [c for c in others if c in new]
        return found

    if not merged():
        return []
    fetch = git("fetch", "-q", "--no-tags", UPSTREAM_URL, "main")
    if fetch.returncode:
        reason = (fetch.stderr.strip().splitlines() or ["git fetch failed"])[-1]
        notes.append("could not fetch %s, so every line was linted, upstream's included (%s)"
                     % (UPSTREAM_URL, reason))
        return []
    upstream = git("rev-parse", "FETCH_HEAD").stdout.strip()
    theirs = [c for c in set(merged("^" + upstream))
              if git("merge-base", "--is-ancestor", c, upstream).returncode == 0]
    if len(theirs) > 1:
        theirs = git("merge-base", "--independent", *theirs).stdout.split()
    return sorted(theirs)


def drop_upstream(changed, commits):
    """Leave out of `changed` the lines that are the same in upstream's copy of each file."""
    for path, (added, removed) in changed.items():
        copies = [git_show(commit, path) for commit in commits]
        if all(c is None for c in copies):
            continue
        theirs = set(line for c in copies if c is not None for line in c.splitlines())
        lines = (read(path) or "").splitlines()
        added -= {n for n in added if n <= len(lines) and lines[n - 1] in theirs}
        removed[:] = [line for line in removed if line in theirs]


TOKEN_RE = re.compile(r"//[^\n]*|/\*.*?\*/|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'", re.S)


def spaces(text):
    return re.sub(r"[^\n]", " ", text)


def blank(text, strings):
    """The text with comments turned into spaces, and string and character contents too when
    `strings` is set. Line breaks stay, so offsets and line numbers still fit the file.
    Returns (text, the comments alone with everything else blanked)."""
    comments, last = [], 0

    def replace(m):
        nonlocal last
        token = m.group(0)
        if token[0] == "/":
            comments.append(spaces(text[last:m.start()]) + token)
            last = m.end()
            return spaces(token)
        return token[0] + spaces(token[1:-1]) + token[-1] if strings else token

    code = TOKEN_RE.sub(replace, text)
    comments.append(spaces(text[last:]))
    return code, "".join(comments)


class Source:
    """One C file or header, in the forms the rules read."""

    def __init__(self, path, text):
        self.path, self.raw = path, text
        self.code, self.comments = blank(text, False)
        self.bare = blank(text, True)[0]
        self.starts = [0] + [m.end() for m in re.finditer("\n", text)]

    def line(self, offset):
        return bisect.bisect_right(self.starts, offset)

    def lines(self, start, end):
        return range(self.line(start), self.line(max(start, end - 1)) + 1)

    def view(self, name):
        return getattr(self, name)


_SOURCES = {}


def source(path):
    if path not in _SOURCES:
        text = read(path)
        _SOURCES[path] = Source(path, text) if text is not None else None
    return _SOURCES[path]


def is_address(value):
    """Whether a number is a PS1 address: main RAM through any of its mirrors, the scratchpad
    and hardware registers, or the BIOS. Bit 31 alone is a flag."""
    if value in (0x80000000, 0xA0000000):
        return False
    region, rest = value & 0xE0000000, value & 0x1FFFFFFF
    if region not in (0x00000000, 0x80000000, 0xA0000000):
        return False
    if rest < 0x00800000:
        return region != 0
    return 0x1F800000 <= rest < 0x1F810000 or 0x1FC00000 <= rest < 0x1FC80000


def address_findings(src):
    if src.path.startswith(ASM_FREE[1:]):
        return
    allowed = [m.span() for m in PSX_RAM_RE.finditer(src.bare)]
    msg = "raw PSX address; use a symbol, or PSX_RAM where a symbol can't match"
    for rx, base in ((HEX8_RE, 16), (DECIMAL_RE, 10)):
        for m in rx.finditer(src.bare):
            if not is_address(int(m.group(1), base)):
                continue
            if any(a <= m.start() and m.end() <= b for a, b in allowed):
                continue
            yield m.start(), m.end(), msg
    for m in HIGH_HALF_RE.finditer(src.bare):
        yield m.start(), m.end(), "raw PSX address built from its halves; use a symbol"


def asm_findings(src):
    """Any use of the asm keyword: inline asm, a register or symbol pinned with an asm label,
    or a macro that hides the keyword."""
    if src.path.startswith(ASM_FREE):
        return
    allowed = [(src.raw.find(text), len(text)) for text in ALLOWED_ASM.get(src.path, ())]
    for m in re.finditer(r"\b(__asm__|__asm|asm)\b", src.bare):
        start = src.bare.rfind("\n", 0, m.start()) + 1
        if re.match(r"[ \t]*#[ \t]*include\b", src.bare[start:m.start()]):
            continue
        if any(0 <= at <= m.start() < at + size for at, size in allowed):
            continue
        yield m.start(), m.end(), "inline asm, or a register or symbol pinned with an asm label"
    for m in re.finditer(r"\bINCLUDE_(ASM|RODATA)\b", src.code):
        start = src.code.rfind("\n", 0, m.start()) + 1
        if start != m.start() or not INCLUDE_ASM_LINE_RE.match(src.code, start):
            yield m.start(), m.end(), ("INCLUDE_ASM must be written out on its own line: "
                                       'INCLUDE_ASM("asm/...", name);')


def extern_findings(src):
    depth = 0
    for m in re.finditer(r"[{}]|\bextern\b", src.bare):
        token = m.group(0)
        if token == "{":
            depth += 1
        elif token == "}":
            depth = max(0, depth - 1)
        elif depth:
            yield m.start(), m.end(), "extern inside a function body; include the owner's header"


def null_findings(src):
    """A pointer compared with 0. Types aren't known here, so this only sees a name the file
    declares as a pointer and never as a number."""
    pointers = set(re.findall(r"\*\s*(\w+)\s*(?=[,;)=])", src.bare))
    numbers = set(re.findall(r"\b(?:%s)\s+(\w+)\s*(?=[,;)=\[])" % PRIMITIVES, src.bare))
    names = pointers - numbers
    if not names:
        return
    for m in re.finditer(r"(?<![\w.>*\]])(\w+)\s*[!=]=\s*0\b(?![xX.])", src.bare):
        if m.group(1) in names:
            yield m.start(), m.end(), "pointer compared with 0; compare it with NULL"


def view_cast_findings(src):
    for m in VIEW_CAST_RE.finditer(src.bare):
        declared = extern_type(src, m.group(2))
        if declared and not re.fullmatch(PRIMITIVES, declared):
            yield m.start(), m.end(), ("%s already has the type %s; add the field to that type "
                                       "instead of casting to a view" % (m.group(2), declared))


_EXTERNS = {}


def extern_type(src, name):
    """The type a header (or the file itself) declares a global with, or None."""
    if not _EXTERNS:
        for path in git("ls-files", "include").stdout.split():
            if path.endswith(".h"):
                text = read(path) or ""
                for m in re.finditer(r"^extern\s+(?:struct\s+)?(\w+)\s*\**\s*(\w+)\s*[;\[]", text, re.M):
                    _EXTERNS.setdefault(m.group(2), m.group(1))
    m = re.search(r"^extern\s+(?:struct\s+)?(\w+)\s*\**\s*%s\s*[;\[]" % re.escape(name), src.bare, re.M)
    return m.group(1) if m else _EXTERNS.get(name)


def scratch_findings(src):
    if not src.path.startswith("src/battle/"):
        return
    for m in SCRATCH_RE.finditer(src.bare):
        try:
            if int(m.group(1), 0) == BATTLE_SCRATCH_BASE:
                continue
        except ValueError:
            pass
        yield m.start(), m.end(), ("getScratchAddr(%s): battle code reaches the scratchpad through "
                                   "the view at getScratchAddr(0x%X) and its fields"
                                   % (m.group(1), BATTLE_SCRATCH_BASE))


def func_define_findings(src):
    seen = {}
    defines = list(FUNC_DEFINE_RE.finditer(src.bare))
    for m in defines:
        seen.setdefault((m.group(2), m.group(3)), set()).add(m.group(1))
    for m in defines:
        others = seen[(m.group(2), m.group(3))] - {m.group(1)}
        if others:
            yield m.start(), m.end(), ("%s_%s has the same value as %s_%s; one flag name per meaning"
                                       % (m.group(1), m.group(2), sorted(others)[0], m.group(2)))


ERROR_CHECKS = [address_findings, asm_findings, extern_findings, null_findings]
WARNING_CHECKS = [view_cast_findings, scratch_findings, func_define_findings]


def guard_findings(src):
    """NON_MATCHING may only appear as #ifdef NON_MATCHING <C> #else <the INCLUDE_ASM of the
    functions that C defines> #endif."""
    lines = src.code.splitlines()
    i = 0
    while i < len(lines):
        l = lines[i]
        if not re.match(r"\s*#", l) or not re.search(r"\bNON_MATCHING\b", l):
            i += 1
            continue
        start = i
        if not re.match(r"\s*#\s*ifdef\s+NON_MATCHING\s*$", l):
            yield start + 1, "write the guard as #ifdef NON_MATCHING, with the C first"
            i += 1
            continue
        depth, saw_else, body, tail = 1, False, [], []
        i += 1
        while i < len(lines) and depth:
            l = lines[i]
            if re.match(r"\s*#\s*if", l):
                depth += 1
            elif re.match(r"\s*#\s*endif", l):
                depth -= 1
            elif depth == 1 and re.match(r"\s*#\s*else", l):
                saw_else = True
            elif saw_else:
                tail.append(l)
            else:
                body.append(l)
            i += 1
        asm = [m.group(2) for m in INCLUDE_ASM_RE.finditer("\n".join(tail))]
        rest = [t for t in tail if t.strip() and not INCLUDE_ASM_LINE_RE.match(t)]
        defined = set(m.group(1) for m in re.finditer(
            r"\b(\w+)[ \t]*\((?:[^;{}()]|\([^()]*\))*\)\s*\{", "\n".join(body)))
        if not (saw_else and asm):
            yield start + 1, "NON_MATCHING block without #else INCLUDE_ASM"
        elif rest:
            yield start + 1, "the #else of a NON_MATCHING block holds only INCLUDE_ASM lines"
        else:
            for name in asm:
                if name not in defined:
                    yield start + 1, ("the #else of this NON_MATCHING block includes the asm of %s, "
                                      "which the block doesn't define" % name)


def binaries_of(path):
    """(name, info) of the binaries whose sources include path, effect overlays as one."""
    try:
        import common
    except ImportError:
        return None
    found, seen = [], set()
    for name, info in common.binaries().items():
        if path in info["sources"]:
            key = tuple(info["sources"])
            if key not in seen:
                seen.add(key)
                found.append((name, info))
    return found


_INCLUDES = {}


_HEADERS = {}


def headers_of(path, extra):
    """Every header a source reads, through the headers it includes."""
    key = (path, tuple(extra))
    if key not in _HEADERS:
        _HEADERS[key] = find_headers(path, extra)
    return _HEADERS[key]


def find_headers(path, extra):
    todo, seen = [path], []
    while todo:
        current = todo.pop()
        text = _INCLUDES.get(current)
        if text is None:
            src = source(current)
            text = _INCLUDES[current] = re.findall(r'^[ \t]*#[ \t]*include[ \t]*"([^"]+)"',
                                                   src.code if src else "", re.M)
        for inc in text:
            for folder in list(extra) + ["include"]:
                candidate = os.path.normpath(os.path.join(folder, inc))
                if os.path.exists(os.path.join(ROOT, candidate)):
                    if candidate not in seen:
                        seen.append(candidate)
                        todo.append(candidate)
                    break
    return seen


_TYPEDEFS = {}


def typedefs(src):
    """(name, body, line) of each struct, union or enum typedef."""
    if src.path not in _TYPEDEFS:
        _TYPEDEFS[src.path] = find_typedefs(src)
    return _TYPEDEFS[src.path]


def find_typedefs(src):
    out = []
    for m in TYPEDEF_RE.finditer(src.bare):
        depth, i = 1, m.end()
        while i < len(src.bare) and depth:
            depth += {"{": 1, "}": -1}.get(src.bare[i], 0)
            i += 1
        name = re.match(r"\s*(\w+)", src.bare[i:])
        if name:
            out.append((name.group(1), " ".join(src.bare[m.start():i].split()), src.line(m.start())))
    return out


def typedef_findings(paths):
    """A typedef name with two different bodies among the files of one binary."""
    found, skipped = {}, False
    for path in paths:
        if not (path.startswith("src/") and path.endswith(".c")):
            continue
        owners = binaries_of(path)
        if owners is None:
            skipped = True
            continue
        for name, info in owners:
            bodies = {}
            for unit in info["sources"]:
                for f in [unit] + headers_of(unit, info["includes"]):
                    src = source(f)
                    for tname, body, n in typedefs(src) if src else []:
                        bodies.setdefault(tname, {}).setdefault(body, set()).add((f, n))
            for tname, by_body in bodies.items():
                if len(by_body) < 2:
                    continue
                places = sorted(min(p) for p in by_body.values())
                for f, n in places:
                    other = next(p for p in places if p != (f, n))
                    found[(f, n)] = ("typedef %s is defined differently at %s:%d; one type per name"
                                     % (tname, other[0], other[1]))
    return found, skipped


_DEFINED = {}


def defined_in(info):
    """name -> the source of this binary that defines it."""
    key = tuple(info["sources"])
    if key not in _DEFINED:
        table = {}
        for unit in info["sources"]:
            src = source(unit)
            for m in DEFINITION_RE.finditer(src.bare if src else ""):
                table.setdefault(m.group(1), unit)
        _DEFINED[key] = table
    return _DEFINED[key]


def has_prototype(text, name):
    return bool(re.search(r"\b%s\s*\([^;{]*\)\s*;" % re.escape(name), text, re.S))


C_TYPE_WORDS = {"void", "char", "short", "int", "long", "signed", "unsigned", "float", "double",
                "const", "volatile", "struct", "union", "enum"}


def signature(text, name):
    """The return and parameter types of the first prototype of `name` in `text`, without
    parameter names or spacing, or None."""
    m = re.search(r"(?:^|[;}\n])\s*(?:extern\s+)?([\w \t\*]*?)\b%s\s*\(([^;{]*)\)\s*;"
                  % re.escape(name), text, re.S)
    if m is None:
        return None
    params = []
    for param in m.group(2).split(","):
        words = re.findall(r"\w+|\*", param)
        if len(words) > 1 and re.match(r"[A-Za-z_]", words[-1]) and words[-1] not in C_TYPE_WORDS:
            words = words[:-1]
        params.append(" ".join(words))
    return " ".join(re.findall(r"\w+|\*", m.group(1))), tuple(params)


def local_prototype_findings(src):
    """A prototype in a .c file for a function another file defines and declares in its header.
    Yields (start, end, message, header, kept): kept is True when the line carries a comment
    and the prototype agrees with the header's, which is how a file declares what it needs
    when including the owner's header would break another function's match (AGENTS.md, keep
    the match and say which rule and why). The driver checks that claim by building."""
    owners = binaries_of(src.path) or []
    for m in PROTOTYPE_RE.finditer(src.bare):
        name = m.group(1)
        for _, info in owners:
            owner = defined_in(info).get(name)
            if owner is None or owner == src.path:
                continue
            header = "include/" + owner[len("src/"):-len(".c")] + ".h"
            text = read(header) or ""
            if has_prototype(text, name):
                ours = Source(src.path, src.raw[m.start():m.end()]).bare
                line = src.raw[src.starts[src.line(m.end() - 1) - 1]:].split("\n", 1)[0]
                kept = (bool(re.search(r"//|/\*", line)) and
                        signature(ours, name) == signature(blank(text, True)[0], name))
                if kept:
                    msg = ("%s is declared in %s too; the comment says including that header "
                           "would break the match, and the driver checks that by building "
                           "with it" % (name, header))
                else:
                    msg = ("%s is already declared in %s; include that header instead of "
                           "declaring it again. If including it breaks another function's "
                           "match, keep this prototype exactly as the header has it and say "
                           "so in a comment on the line" % (name, header))
                yield m.start(), m.end(), msg, header, kept
                break


def kept_local_prototypes(path, added=None):
    """{header: [names]} for the prototypes in `path` that lint lets stand because including
    their owner's header is said to break the match; only those on `added` lines, if given."""
    src = source(path)
    out = {}
    for start, end, msg, header, kept in local_prototype_findings(src) if src else []:
        if kept and (added is None or any(n in added for n in src.lines(start, end))):
            out.setdefault(header, []).append(PROTOTYPE_RE.match(src.bare, start).group(1))
    return out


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


def binary_root(path):
    parts = path.split("/")
    for marker in ("data", "matchings", "nonmatchings"):
        if marker in parts:
            return "/".join(parts[:parts.index(marker)])
    return None


def binaries_of_sources(cache={}):
    """{C source path: names of the binaries config/ff8.yaml builds it into}, or None when
    the config can't be read."""
    if "map" not in cache:
        try:
            import yaml
        except ImportError:
            cache["map"] = None
            return None
        conf = yaml.safe_load(open(os.path.join(ROOT, "config", "ff8.yaml")))
        defaults = conf["defaults"]["options"]
        out = {}
        for b in conf["binaries"]:
            src_path = b.get("options", {}).get("src_path", defaults["src_path"]).format(name=b["name"])
            for seg in b["segments"]:
                for sub in seg.get("subsegments", []) if isinstance(seg, dict) else []:
                    if isinstance(sub, list) and len(sub) >= 3 and sub[1] == "c":
                        out.setdefault("%s/%s.c" % (src_path, sub[2]), set()).add(b["name"])
        cache["map"] = out
    return cache["map"]


def asm_index(cache={}):
    """({name: asm files that define it}, {name: asm files that call or point at it}). A change
    can define hundreds of functions, and asm/ is too big to read again for each of them."""
    if not cache:
        cache["defined"], cache["used"] = {}, {}
        for dirpath, _, filenames in os.walk(os.path.join(ROOT, "asm")):
            for fn in filenames:
                if not fn.endswith(".s"):
                    continue
                rel = os.path.relpath(os.path.join(dirpath, fn), ROOT)
                text = read(rel) or ""
                for name in set(ASM_LABEL_RE.findall(text)):
                    cache["defined"].setdefault(name, []).append(rel)
                for name in set(ASM_USE_RE.findall(text)):
                    cache["used"].setdefault(name, []).append(rel)
    return cache["defined"], cache["used"]


def c_texts(cache={}):
    """{path: (text, the words in it)} for every C file under src/."""
    if not cache:
        for dirpath, _, filenames in os.walk(os.path.join(ROOT, "src")):
            for fn in filenames:
                if fn.endswith(".c"):
                    rel = os.path.relpath(os.path.join(dirpath, fn), ROOT)
                    text = read(rel) or ""
                    cache[rel] = (text, set(re.findall(r"\w+", text)))
    return cache


def config_units(src_path, cache={}):
    """[(asm folder of the binary, unit)] for each binary config/ff8.yaml builds src_path into."""
    if "map" not in cache:
        cache["map"] = {}
        try:
            import yaml
        except ImportError:
            return []
        conf = yaml.safe_load(open(os.path.join(ROOT, "config", "ff8.yaml")))
        for b in conf["binaries"]:
            opts = dict(conf["defaults"]["options"], **b.get("options", {}))
            src_dir, asm_dir = (opts[k].format(name=b["name"]) for k in ("src_path", "asm_path"))
            for seg in b["segments"]:
                for sub in seg.get("subsegments", []) if isinstance(seg, dict) else []:
                    if isinstance(sub, list) and len(sub) >= 3 and sub[1] == "c":
                        cache["map"].setdefault("%s/%s.c" % (src_dir, sub[2]), []).append((asm_dir, sub[2]))
    return cache["map"].get(src_path, [])


def own_header(src_path):
    """The header of a source file. Some, like the menus', are directly in include/."""
    header = "include/" + src_path[len("src/"):-len(".c")] + ".h"
    flat = "include/" + os.path.basename(header)
    return flat if read(header) is None and read(flat) is not None else header


def users_outside(name, root, unit, src_path):
    """Places outside src_path's own unit that call or point at function `name`."""
    def in_own_unit(rel):
        return binary_root(rel) == root and (
            "/%s/" % unit in rel or os.path.basename(rel).startswith(unit + "."))

    defined, used = asm_index()
    defined_in_asm = {binary_root(rel) for rel in defined.get(name, []) if not in_own_unit(rel)}
    asm_hits = [(binary_root(rel), rel) for rel in used.get(name, []) if not in_own_unit(rel)]
    users = [rel for here, rel in asm_hits if here == root or here not in defined_in_asm]
    # A C file counts only when it is built into a binary src_path is built into: another
    # overlay can have a function of the same placeholder name at the same address.
    built = binaries_of_sources()
    own = built.get(src_path) if built else None
    for rel, (text, words) in c_texts().items():
        if name not in words or rel == src_path:
            continue
        if own and rel in built and not built[rel] & own:
            continue
        if any(m.group(2) == name for m in INCLUDE_ASM_RE.finditer(text)):
            continue
        if any(m.group(1) == name for m in DEFINITION_RE.finditer(text)):
            continue
        # A static function of the same name is that file's own (another binary's placeholder).
        if re.search(r"^static\b[^;{(]*\b%s\s*\(" % re.escape(name), text, re.M):
            continue
        users.append(rel)
    return users


def check_public_prototypes(defined):
    """A function the change defines that other units use needs a prototype in its header. Returns
    (errors, warnings); it's only a warning in a file with no INCLUDE_ASM left."""
    errors, warnings = [], []
    for path, n, name in defined:
        root, unit = unit_of(path)
        units = [(root, unit)] if root is not None else config_units(path)
        users = next(filter(None, (users_outside(name, r, u, path) for r, u in units)), None)
        if not users:
            continue
        header = own_header(path)
        if has_prototype(read(header) or "", name):
            continue
        msg = "%s is used outside its file (%s) but has no prototype in %s" % (name, users[0], header)
        if root is not None:
            errors.append((path, n, msg))
        else:
            warnings.append((path, n, msg + ". A prototype can change the callers' code: leave it "
                             "out if a binary stops matching"))
    return errors, warnings


def hasm_sources():
    """The .s files config/ff8.yaml builds as handwritten asm, or None when it can't be read."""
    try:
        import yaml
        import common
    except ImportError:
        return None
    conf = yaml.safe_load(open(os.path.join(ROOT, "config", "ff8.yaml")))
    defaults = conf["defaults"]["options"]
    out = set()
    for b in conf["binaries"]:
        src_path = b.get("options", {}).get("src_path", defaults["src_path"]).format(name=b["name"])
        for seg in b["segments"]:
            for sub in seg.get("subsegments", []) if isinstance(seg, dict) else []:
                if isinstance(sub, list) and len(sub) >= 3 and sub[1] == "hasm":
                    out.add("%s/%s.s" % (src_path, sub[2]))
    return out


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


def named_in_c(path, text, base):
    """True when a symbols line names a function that C of the same binary already defined at base.

    Such a name was accepted when its C was, so its line in the symbols file isn't a new one. Only
    `type:func` lines of a binary's own functions count. make verify catches a wrong address."""
    m = re.match(r"\s*(\w+)\s*=\s*0x[0-9A-Fa-f]+\s*;\s*//.*\btype:func\b", text)
    binary = re.match(r"config/symbols\.(\w+)\.txt$", path)
    if not m or not binary:
        return False
    owner = "SLUS_008.92" if binary.group(1) == "main" else binary.group(1)
    for src_path, names in (binaries_of_sources() or {}).items():
        if owner in names:
            bare = blank(git_show(base, src_path) or "", True)[0]
            if any(d.group(1) == m.group(1) for d in DEFINITION_RE.finditer(bare)):
                return True
    return False


def check_symbols(path, added, removed, errors, base):
    """Names need a human to verify them in the running game."""
    lines = (read(path) or "").splitlines()
    for old in removed:
        if not re.match(r"\s*((func|D|jtbl|L)_[0-9A-Fa-f]+\b|//|$)", old):
            errors.append((path, 0, "verified name removed or changed: " + old.strip()))
    for n in sorted(added):
        text = lines[n - 1] if n <= len(lines) else ""
        if not re.match(r"\s*((func|D|jtbl|L)_[0-9A-Fa-f]+\s*=|//|$)", text) and not (
                re.match(r"config/symbols\.effect_\d+\.txt$", path)
                and text.split("=")[0].strip() in library_names(base)) and not (
                named_in_c(path, text, base)):
            errors.append((path, n, "new name in symbols file; names need human verification"))


def check_source(src, added, errors, warnings, defined):
    """Run the rules over one C file or header. `added` is the set of line numbers the change
    adds, or None for every line."""
    def hit(start, end):
        lines = src.lines(start, end)
        return added is None or any(n in added for n in lines)

    for rules, checks, out in ((ERRORS, ERROR_CHECKS, errors), (WARNINGS, WARNING_CHECKS, warnings)):
        for rx, msg, view in rules:
            for m in rx.finditer(src.view(view)):
                if hit(m.start(), m.end()):
                    out.append((src.path, src.line(m.start()), msg))
        for check in checks:
            for start, end, msg in check(src):
                if hit(start, end):
                    out.append((src.path, src.line(start), msg))
    gotos = sum(1 for m in re.finditer(r"\bgoto\b", src.bare) if hit(m.start(), m.end()))
    if gotos > GOTO_LIMIT and added is not None:
        warnings.append((src.path, 0, "%d new gotos" % gotos))
    if src.path.startswith("src/") and src.path.endswith(".c"):
        for start, end, msg, _, kept in local_prototype_findings(src):
            if hit(start, end):
                (warnings if kept else errors).append((src.path, src.line(start), msg))
        if "/psxsdk/" not in src.path:
            for m in DEFINITION_RE.finditer(src.bare):
                if hit(m.start(), m.end()):
                    defined.append((src.path, src.line(m.start()), m.group(1)))


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--base", default="origin/main")
    p.add_argument("--all", action="store_true",
                   help="run the rules over every line of every tracked file and count the findings")
    p.add_argument("-v", "--verbose", action="store_true", help="with --all, list the findings")
    args = p.parse_args()

    errors, warnings, defined, notes = [], [], [], []
    if args.all:
        changed = {path: (None, []) for path in git("ls-files", "src", "include").stdout.split()}
    else:
        args.base = branch_point(args.base)
        changed = changes(args.base)
        upstream = upstream_merged(args.base, notes)
        if upstream:
            drop_upstream(changed, upstream)
            notes.append("lines identical in upstream's %s were skipped"
                         % ", ".join(c[:10] for c in upstream))

    hasm = hasm_sources()
    c_files = []
    for path, (added, removed) in sorted(changed.items()):
        exists = os.path.exists(os.path.join(ROOT, path))
        if path.startswith("tools/"):
            # Only the licence boundary is checked in tools/.
            src = source(path) if exists and path.endswith((".c", ".h")) else None
            for m in ERRORS[4][0].finditer(src.code) if src else []:
                if added is None or src.line(m.start()) in added:
                    errors.append((path, src.line(m.start()), ERRORS[4][1]))
            continue
        if path.startswith("config/"):
            if path.startswith("config/symbols") and not args.all:
                check_symbols(path, added, removed, errors, args.base)
            if path == "config/reloc_addrs.txt" and added:
                errors.append((path, min(added), "don't add entries to config/reloc_addrs.txt"))
            continue
        if not exists:
            continue
        if path.startswith("src/") and path.endswith((".s", ".S")) and (args.all or added):
            if hasm is None:
                notes.append("could not read config/ff8.yaml, so %s was not checked against "
                             "the hasm subsegments" % path)
            elif path not in hasm:
                errors.append((path, 0, "a .s file under src/ that is not a hasm subsegment; "
                                        "no handwritten asm"))
            continue
        if not path.endswith((".c", ".h")):
            continue
        src = source(path)
        if src is None:
            continue
        check_source(src, added, errors, warnings, defined)
        if not src.path.startswith(ASM_FREE[1:]):
            for n, msg in guard_findings(src):
                errors.append((path, n, msg))
        if path.endswith(".c"):
            c_files.append(path)

    # A header's typedef can clash with one in any file that includes it, so every touched
    # source's binary is compared, and a finding counts when the change adds either side.
    touched = set(c_files)
    if not args.all:
        headers = [p for p in changed if p.startswith("include/") and p.endswith(".h")]
        if headers:
            for path in git("ls-files", "src").stdout.split():
                if path.endswith(".c") and path not in touched:
                    text = read(path) or ""
                    if any('"%s"' % h[len("include/"):] in text for h in headers):
                        touched.add(path)
    clashes, skipped = typedef_findings(sorted(touched))
    if skipped:
        notes.append("PyYAML is missing, so typedefs and local prototypes were not compared "
                     "across each binary")
    for (path, n), msg in sorted(clashes.items()):
        added = changed.get(path, (set(), []))[0]
        if added is None or n in added:
            errors.append((path, n, msg))

    if not args.all:
        if os.path.isdir(os.path.join(ROOT, "asm")):
            found, unsure = check_public_prototypes(defined)
            errors.extend(found)
            warnings.extend(unsure)
        elif defined:
            notes.append("asm/ is missing (no split tree), so the check that a function used "
                         "outside its file has a prototype in its header was skipped")
        errors = [e for e in errors
                  if not (e[2].startswith("Doxygen") and carried_header(e[0], e[1], args.base))]

    if args.all:
        for kind, items in (("error", errors), ("warning", warnings)):
            counts = {}
            for path, n, msg in items:
                key = re.sub(r"\b(func|FUNC|D|g)_\w+|\b\S+\.[ch]:\d+|getScratchAddr\([^)]*\)|\d+ new", "…", msg)
                counts[key] = counts.get(key, 0) + 1
                if args.verbose:
                    print("%s: %s:%d: %s" % (kind, path, n, msg))
            for key, count in sorted(counts.items(), key=lambda kv: -kv[1]):
                print("%6d %s: %s" % (count, kind, key))
        for note in notes:
            print("lint: " + note)
        return 0

    for kind, items in (("error", errors), ("warning", warnings)):
        for path, n, msg in items:
            print(f"{kind}: {path}:{n}: {msg}")
    for note in notes:
        print("lint: " + note)
    print(f"lint: {len(errors)} errors, {len(warnings)} warnings")
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
