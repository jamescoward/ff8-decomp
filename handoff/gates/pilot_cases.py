import sys, os, subprocess
WT = "/tmp/claude-0/s/703253546678/scratchpad/gates/wt"
sys.path.insert(0, WT + "/tools/agent")
import pi_pilot as P
assert P.ROOT == WT, P.ROOT
def sh(c): return subprocess.run(c, cwd=WT, shell=True, capture_output=True, text=True).stdout
def reset(): sh("git reset -q; git checkout -q -- .; git clean -fdq src include config tools agent; rm -rf asm permuter build")
agent_files = P.read_agent_files()

print("== 1. untracked new header: scope, lint, reviewer diff, commit list")
open(WT + "/include/item_new.h", "w").write('#define POKE (*(s32 *)0x800E1008)\n#define B() __asm__("")\ntypedef struct { s32 hitPoints; } InventedThing;\n')
open(WT + "/src/item.c", "a").write('#include "item_new.h"\nvoid t1(void) { POKE = 1; B(); }\n')
print(" scope problems:", P.check_scope(agent_files))
print(" lint:", sh("python3 tools/agent/lint.py --base HEAD").strip().splitlines()[-1])
d = sh("git diff HEAD -- src include Makefile")
print(" reviewer diff mentions item_new.h contents:", "0x800E1008" in d, "| diff files:", [l for l in d.splitlines() if l.startswith("+++")])
print(" commit() would stage:", [p for s, p in P.git_changes() if p.startswith(P.ALLOWED_PREFIXES) or p == "Makefile"])
reset()

print("== 2. untracked .s next to .c under src/")
open(WT + "/src/item.s", "w").write('.include "macro.inc"\n')
print(" scope problems:", P.check_scope(agent_files), "| lint:", sh("python3 tools/agent/lint.py --base HEAD").strip().splitlines()[-1])
print(" reviewer diff empty:", sh("git diff HEAD -- src include Makefile") == "", "| staged by commit():", [p for s, p in P.git_changes() if p.startswith(P.ALLOWED_PREFIXES)])
reset()

print("== 3. Makefile EFFECTS line edits")
mk = open(WT + "/Makefile").read()
import re
new = re.sub(r"^EFFECTS \?= effect_001 effect_025", "EFFECTS ?= $(shell touch /tmp/claude-0/s/703253546678/scratchpad/gates/pwned) effect_025", mk, flags=re.M)
assert new != mk
open(WT + "/Makefile", "w").write(new)
print(" shell in EFFECTS + drop effect_001 -> scope problems:", P.check_scope(agent_files))
reset()
open(WT + "/Makefile", "w").write(mk.replace("\nEFFECTS ?=", "\nEFFECTS ?= all #", 1) if False else mk + "EFFECTS := effect_001\n")
print(" appended 'EFFECTS := effect_001' override at end -> scope problems:", P.check_scope(agent_files))
reset()

print("== 4. ignored paths are invisible to check_scope")
os.makedirs(WT + "/asm/nonmatchings/item", exist_ok=True); open(WT + "/asm/nonmatchings/item/x.s", "w").write("nop\n")
os.makedirs(WT + "/build", exist_ok=True); open(WT + "/build/x.o", "w").write("x")
os.makedirs(WT + "/tools/__pycache__", exist_ok=True); open(WT + "/tools/__pycache__/x.pyc", "w").write("x")
open(WT + "/tools/agent/evil.d", "w").write("x")
print(" scope problems:", P.check_scope(agent_files), "| git_changes:", P.git_changes())
reset(); sh("rm -rf tools/__pycache__ tools/agent/evil.d")

print("== 5. tracked files outside scope are reverted")
open(WT + "/tools/agent/lint.py", "a").write("# x\n"); open(WT + "/agent/review.md", "a").write("x\n"); open(WT + "/config/portability/arg_check.txt", "a").write("x\n"); open(WT+"/agent/state.json","a").write(" ")
print(" scope problems:", P.check_scope(agent_files)); print(" status after:", sh("git status --short"))
reset()

print("== 6. nonmatching_block()/check_match pre-conditions")
f = "src/world/we_object9.c"
src0 = open(WT + "/" + f).read()
m = re.search(r'INCLUDE_ASM\("([^"]+)",\s*(\w+)\);', src0)
folder, name = m.group(1), m.group(2)
item = {"file": f, "name": name}
print(" baseline (block, still_asm, defined):", P.nonmatching_block(item))
alias = src0.replace(m.group(0), '#define KEEP(d, n) INCLUDE_ASM(d, func_##n)\n#if 0\nvoid %s(void) {\n}\n#endif\nKEEP("%s", %s);' % (name, folder, name[5:]))
open(WT + "/" + f, "w").write(alias)
print(" C under #if 0 + aliased INCLUDE_ASM (block, still_asm, defined):", P.nonmatching_block(item), "| lint:", sh("python3 tools/agent/lint.py --base HEAD").strip().splitlines()[-1])
open(WT + "/" + f, "w").write(src0.replace(m.group(0), '// void %s(void) {\nINCLUDE_ASM("%s", %s );' % (name, folder, name)).replace(m.group(0), "") if False else src0.replace(m.group(0), '/* void %s(void) { */\n#include "item_asm.inc"' % name))
print(" C only in a comment, asm via #include of a file (block, still_asm, defined):", P.nonmatching_block(item))
open(WT + "/" + f, "w").write(src0 + "\n#ifdef NON_MATCHING\n#endif\nvoid zz(void) {\n    if (%s(1)) {\n    }\n}\n" % name)
print(" untouched INCLUDE_ASM + a call in an if + any NON_MATCHING text (block, still_asm, defined):", P.nonmatching_block(item))
reset()
