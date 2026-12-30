import sys
# mkshot.py BATTLE SEED ROW P1 P2 [end] [kit]
b,s,row,p1,p2=sys.argv[1:6]; end=int(sys.argv[6]) if len(sys.argv)>6 else 1200; kit=sys.argv[7] if len(sys.argv)>7 else '4'
f=170;p=[]
def press(b,n=3,g=4):
    global f
    p.append((f,b)); f+=n; p.append((f,0)); f+=g
while f<end:
    p.append((f,8192)); f+=4; p.append((f,8256)); f+=3; p.append((f,0)); f+=6
    for _ in range(int(row)): press(16384,2,3)
    press(64); press(64); 
    for _ in range(6): press(8,2,2)
print('kind=battle\nbattle=%s\nbuffer=1\nkit=%s\nparty1=%s\nparty2=%s\nseed=%s'%(b,kit,p1,p2,s))
q=['%d:%d'%x for x in p]
for i in range(0,len(q),10): print('pad='+','.join(q[i:i+10]))
