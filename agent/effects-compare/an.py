"""an.py DIR N...: per effect, absolute difference by 8x8 square of each frame; an.py zoom DIR N FRAME... : full size pairs"""
import sys,subprocess,numpy as np
from PIL import Image
def load(d,n):
    f='%s/%s-film.mp4'%(d,n)
    w,h=map(int,subprocess.check_output(['ffprobe','-v','error','-select_streams','v','-show_entries','stream=width,height','-of','csv=p=0',f]).decode().strip().strip(',').split(',')[:2])
    w//=2;h//=2
    raw=subprocess.run(['ffmpeg','-v','error','-i',f,'-vf',"select='not(mod(n,2))',scale=%d:%d:flags=area"%(w,h),'-vsync','0','-f','rawvideo','-pix_fmt','rgb24','-'],stdout=subprocess.PIPE).stdout
    a=np.frombuffer(raw,np.uint8).reshape(-1,h,w,3); s=(w-8)//2
    return a[:,:,:s],a[:,:,s+8:]
if sys.argv[1]=='zoom':
    d,n=sys.argv[2:4]; p,q=load(d,n); rows=[]
    for k in map(int,sys.argv[4:]):
        rows.append(np.concatenate([p[k],np.zeros((p.shape[1],6,3),np.uint8),q[k],np.zeros((p.shape[1],6,3),np.uint8),np.clip(np.abs(p[k].astype(int)-q[k])*4,0,255).astype(np.uint8)],1))
    im=Image.fromarray(np.concatenate(rows)); im.resize((im.width*3//2,im.height*3//2),0).save('%s/%s-zoom.png'%(d,n))
else:
    d=sys.argv[1]
    for n in sys.argv[2:]:
        p,q=load(d,n); h,w=p.shape[1]//8,p.shape[2]//8
        sq=lambda a:a[:,:h*8,:w*8].reshape(len(a),h,8,w,8,3).mean((2,4))
        x=(np.abs(sq(p)-sq(q))>20).any(3).mean((1,2))*100
        print(n,len(p),'frames; diff squares%:',' '.join('%.0f'%v for v in x))
