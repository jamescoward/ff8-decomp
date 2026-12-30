import sys
# mkpad.py BATTLE SEED KIT P1 P2 [level]
b,s,k,p1,p2=sys.argv[1:6]
f=170;p=[]
while f<1200:
    p+=['%d:8192'%f,'%d:8256'%(f+4),'%d:0'%(f+7),'%d:64'%(f+12),'%d:0'%(f+15)]; f+=24
print('kind=battle\nbattle=%s\nbuffer=1\nkit=%s\nparty1=%s\nparty2=%s\nseed=%s'%(b,k,p1,p2,s))
for i in range(0,len(p),10): print('pad='+','.join(p[i:i+10]))
