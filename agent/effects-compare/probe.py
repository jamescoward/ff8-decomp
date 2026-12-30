"""probe.py FIXTURE LUA [SECONDS]: play a fixture in the emulator with a second Lua script, print its PROBE lines"""
import os,sys,subprocess,tempfile
sys.path.insert(0,'/home/user/ff8-decomp/port/tools'); import ram_compare as r, glob
fx,lua=map(os.path.abspath,sys.argv[1:3]); sec=int(sys.argv[3]) if len(sys.argv)>3 else 120
disc=os.path.abspath(glob.glob(r.ROOT+'/rom/*.cue')[0]); w=tempfile.mkdtemp(dir=r.ROOT+'/build/port/fx')
subprocess.run([r.ROOT+'/build/port/host/ff8','--disc',disc,'--psxrel',r.ROOT+'/build/port/psxrel.bin','--scenario',fx,'--scenario-pokes',w+'/pokes','--frames','3','--software','--no-wait'],cwd=w,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
env=dict(os.environ,EMU_SCENARIO=w+'/pokes',EMU_MARK=','.join(r.signature_of(*m[:2])+' 0' for m in r.MARKS.values()),EMU_SEED_AT=','.join(r.signature_of('battle',f) for f in r.SEEDS['battle']))
log=open(w+'/log','w')
p=subprocess.Popen([r.EMU,'-no-ui','-safe','-testmode','-noupdate','-softgpu','-memcard1='+w+'/card.mcd','-iso',disc,'-run','-interpreter','-debugger','-dofile',r.ROOT+'/tools/emu/scenario.lua','-dofile',lua],stdout=log,stderr=log,env=env,cwd=w)
try: p.wait(sec)
except subprocess.TimeoutExpired: p.kill()
print(''.join(l for l in open(w+'/log',errors='replace') if 'PROBE' in l or 'EFFECT' in l))
