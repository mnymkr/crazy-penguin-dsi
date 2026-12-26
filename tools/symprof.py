import sys, bisect, subprocess, collections
elf, prof = sys.argv[1], sys.argv[2]
nm = subprocess.run(['/opt/devkitpro/devkitARM/bin/arm-none-eabi-nm','-C','-n','-S',elf],capture_output=True,text=True).stdout.split('\n')
addrs=[];names=[]
for l in nm:
    p=l.split(None,3)
    if len(p)<3: continue
    if len(p)==4 and p[2] in 'tTwW': addrs.append(int(p[0],16)); names.append(p[3])
    elif len(p)==3 and p[1] in 'tTwW': addrs.append(int(p[0],16)); names.append(p[2])
def sym(a):
    a&=~1
    i=bisect.bisect_right(addrs,a)-1
    return names[i] if i>=0 else '?'
self_=collections.Counter(); caller=collections.Counter(); tot=0
for l in open(prof):
    pc,lr,n=l.split(); n=int(n); pc=int(pc,16)-8; tot+=n
    self_[sym(pc)]+=n
    caller[(sym(pc),sym(int(lr,16)))]+=n
print('total',tot)
for k,v in self_.most_common(int(sys.argv[3]) if len(sys.argv)>3 else 40): print('%5.1f%% %s'%(100*v/tot,k[:110]))
if len(sys.argv)>4:
  print('--- callers')
  for (k,c),v in caller.most_common(40): print('%5.1f%% %s  <-  %s'%(100*v/tot,k[:60],c[:60]))
