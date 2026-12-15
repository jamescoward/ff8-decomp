import re
import sys, os, subprocess
WT = "/tmp/claude-0/s/703253546678/scratchpad/gates/wt"
sys.path.insert(0, WT + "/tools/agent")
import pi_pilot as P
assert P.ROOT == WT, P.ROOT
def sh(c): return subprocess.run(c, cwd=WT, shell=True, capture_output=True, text=True).stdout
def reset(): sh("git reset -q; git checkout -q -- .; git clean -fdq src include config tools agent; rm -rf asm permuter build")
agent_files = P.read_agent_files()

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
