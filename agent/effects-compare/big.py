import struct,sys
d=open(sys.argv[1],'rb').read(); n=struct.unpack_from('<5I',d,8)[4]; w=struct.unpack_from('<%dI'%n,d,28); i=0; ox=oy=0
while i<n:
    c=w[i]>>24; p=w[i+1:i+1+c]; i+=1+c
    if not p: continue
    for q in p[:4]:
        if q>>24==0xE5: ox=(q&0x7ff); oy=q>>11&0x7ff
    op=p[0]>>24
    if 0x20<=op<0x40:
        nv=4 if op&8 else 3; st=1+bool(op&4)+bool(op&16)
        v=[]
        for k in range(nv):
            r=p[1+k*st]; x=r&0xffff;y=r>>16; v.append(((x&0x7ff)-((x&0x400)<<1),(y&0x7ff)-((y&0x400)<<1)))
        raw=[(p[1+k*st]&0xffff,p[1+k*st]>>16) for k in range(nv)]
        t=[v[:3]]+([v[1:]] if nv==4 else [])
        S=[(max(a[0] for a in u)-min(a[0] for a in u),max(a[1] for a in u)-min(a[1] for a in u)) for u in t]
        over=any(any(a>1023 for a in (max(x,x) for x,_ in [(max(abs(X-65536*(X>32767)),abs(Y-65536*(Y>32767))),0)])) for X,Y in raw)
        if any(s[0]>800 or s[1]>400 for s in S) or over: print(hex(op),v,S,'off',ox,oy, raw if over else '')
