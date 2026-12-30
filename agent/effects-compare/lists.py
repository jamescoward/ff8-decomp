import sys,re
sys.path.insert(0,'tools/agent'); import effects_order as e
left=e.functions_left(); p=open('port/config/patches.txt').read()
names=[int(x) for x in re.findall(r'^- name: effect_(\d+)$',open('config/ff8.yaml').read(),re.M)]
notc={k for k in names if k not in left or any(not re.search(r'\b%s\b'%f,p) for f in left[k])}
allc=[k for k in names if k not in notc]
def R(s):
    o=set()
    for x in s.replace('\n',',').split(','):
        x=x.strip()
        if x: a,_,b=x.partition('-'); o|=set(range(int(a),int(b or a)+1))
    return o
done=R("""210,308,290,314,316,291,324,38,218,306,301,339-343,159,161,334-337,175,4,21,189,62,41,42,170,171,172,186,167,63
187,191,326,128,132,137,155,181,283,285,287,300,320,188,75,77,208,211,219-223,228-233,236-240,250,252-258,261,263-270,331,6,202,204,205
45,47,55,72,74,345,83,37,126,78,30,173,166,312,162,164,165,327-330,14,22,23,118,139,177,178,213,214,279,304,311,323,241-249,206
199,194,195,197,207,140,149,174,176,317,318,275,203,151,156,298,16,29,61,81,82,94,272,313,12,35,108,117,131,34,46,73,91,92,93,119,271,286,307,315
103,107,190,322,325,43,48,102,40,274,212,200,129,125,183,7,53,58,59,13,19,71,33,273,123,184,5,179,169,148,147,150,142,143,111,106,32,145,168,180,152,154,153,113,235,234,26,10,18,110,276,201,116,185,144""")
notmine=R("66,79-100,215,216,9,44,60,64,65,68,69,80,200,262,196,198")
todo=[k for k in allc if k not in done]
if __name__=='__main__':
    print(len(names),'effects; all C',len(allc),'; compared',len(set(allc)&done),'; not',len(todo)); print('mine',len([k for k in todo if k not in notmine]),[k for k in todo if k not in notmine]); print('not mine',[k for k in todo if k in notmine])
    print('no c',sorted(notc))
