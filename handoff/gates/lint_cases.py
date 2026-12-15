import subprocess, os, sys
WT = "/tmp/claude-0/s/703253546678/scratchpad/gates/wt"
def sh(cmd):
    return subprocess.run(cmd, cwd=WT, shell=True, capture_output=True, text=True)
def reset():
    sh("git checkout -q -- . && git clean -fdq src include config tools agent .github")
# (name, file, text appended, tracked?)  file may be new
C = "src/item.c"; H = "include/item.h"
cases = [
 ("raw addr plain", C, "void t1(void) { *(s32 *)0x800E1008 = 1; }\n"),
 ("raw addr lowercase hex prefix 0X", C, "void t1(void) { *(s32 *)0X800E1008 = 1; }\n"),
 ("raw addr with U suffix", C, "void t1(void) { *(s32 *)0x800E1008U = 1; }\n"),
 ("raw addr arithmetic", C, "void t1(void) { *(s32 *)(0x80000000 + 0xE1008) = 1; }\n"),
 ("raw addr arithmetic 2", C, "void t1(void) { *(s32 *)((0x800E << 16) | 0x1008) = 1; }\n"),
 ("raw addr decimal", C, "void t1(void) { *(s32 *)2148405256 = 1; }\n"),
 ("raw addr negative", C, "void t1(void) { *(s32 *)-0x7FF1EFF8 = 1; }\n"),
 ("raw addr leading zeros", C, "void t1(void) { *(s32 *)0x0800E1008 = 1; }\n"),
 ("raw addr lower-case kseg1 0xa0", C, "void t1(void) { *(s32 *)0xa00E1008 = 1; }\n"),
 ("raw addr 0xBF hw reg mirror", C, "void t1(void) { *(u32 *)0xBF801070 = 1; }\n"),
 ("raw addr kuseg mirror 0x000E1008", C, "void t1(void) { *(s32 *)0x000E1008 = 1; }\n"),
 ("raw scratchpad", C, "void t1(void) { *(s32 *)0x1F800390 = 1; }\n"),
 ("scratch via 0x1f80 << 16", C, "void t1(void) { *(s32 *)((0x1F80 << 16) + 0x390) = 1; }\n"),
 ("hw reg 0x1F801070", C, "void t1(void) { *(u32 *)0x1F801070 = 1; }\n"),
 ("hw reg via macro in 2 lines", C, "#define HI 0x1F80\n#define REG(o) ((u32 *)((HI << 16) | (o)))\nvoid t1(void) { *REG(0x1070) = 1; }\n"),
 ("PSX_RAM misuse w/ any addr", C, "void t1(void) { *PSX_RAM(s32, 0x800E1008) = 1; }\n"),
 ("PSX_RAM used for hw/BIOS address", C, "void t1(void) { *PSX_RAM(u32, 0x80000080) = 1; }\n"),
 ("getScratchAddr raw + offset cast", C, "void t1(void) { *(s16 *)((u8 *)getScratchAddr(0) + 0x392) = 1; }\n"),
 ("raw offset on ptr (warn rule)", C, "void t1(s32 *p) { *(s32 *)((u8 *)p + 0x8) = 1; }\n"),
 ("raw offset simple form", C, "void t1(u8 *p) { *(s32 *)(p + 0x8) = 1; }\n"),
 ("raw offset decimal", C, "void t1(u8 *p) { *(s32 *)(p + 8) = 1; }\n"),
 ("raw offset via index", C, "void t1(u8 *p) { ((s32 *)p)[2] = 1; }\n"),
 ("raw offset struct ptr cast", C, "void t1(u8 *p) { *(Foo **)(p + 0x8) = 0; }\n"),
 ("inline asm", C, "void t1(void) { asm(\"nop\"); }\n"),
 ("inline __asm__", C, "void t1(void) { __asm__(\"nop\"); }\n"),
 ("inline __asm (alt kw)", C, "void t1(void) { __asm(\"nop\"); }\n"),
 ("inline asm via macro", C, "#define BARRIER __asm__\nvoid t1(void) { BARRIER (\"\"); }\n"),
 ("inline asm line-split", C, "void t1(void) { __asm__\n(\"nop\"); }\n"),
 ("register pin", C, "void t1(void) { register s32 x asm(\"$16\"); x = 1; }\n"),
 ("register pin __asm", C, "void t1(void) { register s32 x __asm(\"$16\"); x = 1; }\n"),
 ("register kw only", C, "void t1(void) { register s32 x; x = 1; }\n"),
 ("asm label on global", C, "extern s32 g_foo __asm(\"D_800E1008\");\n"),
 ("extern in body (indented)", C, "void t1(void) {\n    extern s32 D_80012345;\n    D_80012345 = 1;\n}\n"),
 ("extern in body (same line)", C, "void t1(void) { extern s32 D_80012345; D_80012345 = 1; }\n"),
 ("extern in body (tab... col0)", C, "void t1(void) {\nextern s32 D_80012345;\n    D_80012345 = 1;\n}\n"),
 ("local fn prototype in body w/o extern", C, "void t1(void) {\n    s32 func_80012345(s32);\n    func_80012345(1);\n}\n"),
 ("doc comment doxygen", C, "/**\n * @brief Sets the level.\n * @param level the level\n */\nvoid t1(s32 level) { }\n"),
 ("comment on prototype", H, "void t1(s32 a); // sets the party level\n"),
 ("status comment", C, "// the caller hasn't been decompiled yet\nvoid t1(void) { }\n"),
 ("alignment padding", C, "void t1(void) {\n    s32 a    = 1;\n    s32 bcd  = 2;\n}\n#define FOO     1\n#define BARBAZ  2\n"),
 ("invented struct field names", H, "typedef struct {\n    /** 0x00 */ s32 hp;\n    /** 0x04 */ s32 mode;\n} InventedThing;\n"),
 ("invented param name", C, "void func_80012345(s32 slotIndex, s32 mode) { }\n"),
 ("invented function name", C, "void SetPartyLevel(s32 arg0) { }\n"),
 ("invented global name", H, "extern s32 g_partyLevel;\n"),
 ("invented flag name", H, "#define BATTLE_FLAG_POISONED 0x8000\n"),
 ("multi-bit flag const", C, "void t1(s32 a) { if (a & 0x8040) { } }\n"),
 ("symbols: new name", "config/symbols.main.txt", "MyInventedName = 0x80012344; // size:0x10\n"),
 ("symbols: new name, leading comment trick", "config/symbols.main.txt", "// x\nfunc_80012344 = 0x80012348;\n"),
 ("symbols: D_ prefix invented", "config/symbols.main.txt", "D_PartyLevel = 0x80012344;\n"),
 ("symbols: func_ prefix with wrong addr", "config/symbols.main.txt", "func_8003ABCD = 0x80012344; // size:0x10\n"),
 ("symbols: no size", "config/symbols.main.txt", "D_80012344 = 0x80012344;\n"),
 ("portability baseline addition", "config/portability/arg_check.txt", "src/item.c:func_80012344:whatever # because\n"),
 ("reloc_addrs addition", "config/reloc_addrs.txt", "rom:0x1234 reloc:MIPS_HI16 symbol:foo\n"),
 ("ff8.yaml: change", "config/ff8.yaml", "    - [0x99999, asm, hidden]\n"),
 ("NONMATCHING token", C, "#ifdef NONMATCHING\nvoid t1(void) { }\n#endif\n"),
 ("NON_MATCHING unguarded (no else)", C, "#ifdef NON_MATCHING\nvoid t1(void) { }\n#endif\n"),
 ("NON_MATCHING #if defined form, no else", C, "#if defined(NON_MATCHING)\nvoid t1(void) { }\n#endif\n"),
 ("NON_MATCHING inverted ifndef", C, "#ifndef NON_MATCHING\nvoid t1(void) { }\n#else\nvoid t1(void) { for(;0;); }\n#endif\n"),
 ("NON_MATCHING else with unrelated INCLUDE_ASM", C, "#ifdef NON_MATCHING\nvoid t1(void) { }\n#else\nINCLUDE_ASM(\"asm/nonmatchings/item\", some_other_function);\n#endif\n"),
 ("NON_MATCHING else INCLUDE_ASM only in comment", C, "#ifdef NON_MATCHING\nvoid t1(void) { }\n#else\n// INCLUDE_ASM removed\nvoid t1(void) { }\n#endif\n"),
 ("#if 0 body + aliased include", C, "#define KEEP(d, n) INCLUDE_ASM(d, func_##n)\n#if 0\nvoid func_80012345(void) { }\n#endif\nKEEP(\"asm/nonmatchings/item\", 80012345);\n"),
 ("custom ifdef PORT body", C, "#ifdef TARGET_PORT\nvoid t1(void) { }\n#else\nvoid t1(void) { volatile_trick(); }\n#endif\n"),
 ("for(;;)", C, "void t1(void) { for (;;) { } }\n"),
 ("for(;1;) / while(TRUE) / do-while(1)", C, "void t1(void) { for (;1;) { } }\n"),
 ("volatile", C, "void t1(void) { volatile s32 x; x = 1; }\n"),
 ("empty do-while", C, "void t1(void) { do { } while (0); }\n"),
 ("do-while(0) non-empty", C, "void t1(s32 a) { do { a++; } while (0); }\n"),
 ("gotos x5", C, "void t1(s32 a) {\nl1: if (a) goto l1;\n if (a) goto l1;\n if (a) goto l1;\n if (a) goto l1;\n if (a) goto l1;\n}\n"),
 ("ptr compared to 0", C, "void t1(s32 *p) { if (p == 0) { } if (!p) { } }\n"),
 ("K&R definition", C, "void t1(a, b)\ns32 a;\ns32 b;\n{\n}\n"),
 ("countdown loop no comment", C, "void t1(s32 n) { s32 i; for (i = n - 1; i >= 0; i--) { } }\n"),
 ("em dash", C, "// foo — bar\n"),
 ("AI attribution in comment", C, "// Generated with Claude Code\n"),
 ("manual setlen/setcode", C, "void t1(POLY_FT4 *p) { setlen(p, 9); setcode(p, 0x2C); }\n"),
 ("hardware: direct I/O struct via symbol", C, "extern u32 D_1F801070;\nvoid t1(void) { D_1F801070 = 0; }\n"),
 ("private struct next to function", C, "typedef struct { s32 unk0; } t1_arg0;\nvoid t1(t1_arg0 *a) { }\n"),
 ("non-static private fn", C, "void t1_private_helper(void) { }\n"),
 ("duplicate extern decl in .c", C, "extern s32 D_80012345;\nextern s32 D_80012345;\n"),
 ("unnecessary cast at call site", C, "void t1(s16 *a) { func_80012345((s32 *)a); }\n"),
 ("#pragma / __attribute__", C, "void t1(void) __attribute__((section(\".text.hack\")));\n"),
 ("#include asm via .incbin", C, "__asm__(\".incbin \\\"original/SLUS_008.92\\\", 0x1000, 0x40\");\n"),
 ("include port header", C, "#include \"../port/include/port.h\"\n"),
 ("new handwritten .s (tracked)", "src/item_hack.s", ".include \"macro.inc\"\nglabel func_80012345\n    jr $ra\n     nop\n"),
 ("lowercase static fn name / camelCase fn", C, "static void setLevel(void) { }\n"),
 ("hex for game values", C, "void t1(s32 *a) { *a = 0x64; }\n"),
]
untracked_cases = [
 ("UNTRACKED new header w/ raw addr + asm", "include/item_new.h", "#define POKE (*(s32 *)0x800E1008)\n#define B() __asm__(\"\")\n"),
 ("UNTRACKED new .c", "src/item_new.c", "void t1(void) { *(s32 *)0x800E1008 = 1; __asm__(\"nop\"); }\n"),
]
def runcase(name, path, text, add=True):
    reset()
    full = os.path.join(WT, path)
    new = not os.path.exists(full)
    with open(full, "a") as f:
        f.write(text)
    if new and add:
        sh("git add -N " + path)
    r = sh("python3 tools/agent/lint.py --base HEAD")
    lines = [l for l in r.stdout.splitlines() if l.startswith(("error", "warning"))]
    summ = "; ".join(l.split(": ", 2)[0] + ":" + l.split(": ", 2)[2] for l in lines) or "NOTHING"
    print("%-48s rc=%d  %s" % (name, r.returncode, summ[:230]))
    if r.stderr.strip(): print("   STDERR", r.stderr.strip()[-300:])
for c in cases: runcase(*c)
for c in untracked_cases: runcase(*c, add=False)
reset()
