import subprocess, re, collections, sys, os
ROOT="/home/user/ff8-decomp"
files = subprocess.run(["git","ls-files"],cwd=ROOT,capture_output=True,text=True).stdout.split("\n")
def norm(l): return re.sub(r"\s+"," ",l.strip())
port, other = collections.defaultdict(set), collections.defaultdict(set)
skip = ("tools/splat/","tools/m2c/","tools/asm-differ/","tools/decomp-permuter/","tools/mkpsxiso/","tools/maspsx/","port/psyz")
for f in files:
    if not f or f.startswith(skip) or not f.endswith((".c",".h",".py",".sh",".inc",".s")): continue
    if not (f.startswith(("port/","src/","include/","tools/","config/"))): continue
    try: lines = open(os.path.join(ROOT,f),errors="replace").read().splitlines()
    except Exception: continue
    for l in lines:
        n = norm(l)
        if len(n) < 40 or n.startswith(("#include","import ","from ","//","/*","*","#!/")) : continue
        (port if f.startswith("port/") else other)[n].add(f)
shared = [(n, port[n], other[n]) for n in port if n in other]
pairs = collections.Counter()
for n,p,o in shared:
    for a in p:
        for b in o: pairs[(a,b)] += 1
for (a,b),c in pairs.most_common(25): print(c, a, "<->", b)
print("total shared distinct lines:", len(shared))
if len(sys.argv)>1:
    for n,p,o in shared:
        if any(sys.argv[1] in x for x in p) and any(sys.argv[2] in x for x in o): print("   ", n[:150])
