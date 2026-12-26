import sys, subprocess, collections
elf, prof, fn = sys.argv[1], sys.argv[2], sys.argv[3]
nm = subprocess.run(['/opt/devkitpro/devkitARM/bin/arm-none-eabi-nm','-C','-S',elf],capture_output=True,text=True).stdout.split('\n')
rng=None
for l in nm:
    p=l.split(None,3)
    if len(p)==4 and (p[3]==fn if fn.endswith(")") else fn in p[3]): rng=(int(p[0],16),int(p[0],16)+int(p[1],16)); print(p[3]); break
cnt=collections.Counter(); tot=0
for l in open(prof):
    pc,lr,n=l.split(); n=int(n); pc=int(pc,16)-8; tot+=n
    if rng[0]<=pc<rng[1]: cnt[pc]+=n
pcs=sorted(cnt)
out=subprocess.run(['/opt/devkitpro/devkitARM/bin/arm-none-eabi-addr2line','-e',elf,'-i']+[hex(p) for p in pcs],capture_output=True,text=True).stdout
# with -i, multiple lines per address; use -a to delimit
out=subprocess.run(['/opt/devkitpro/devkitARM/bin/arm-none-eabi-addr2line','-a','-e',elf]+[hex(p) for p in pcs],capture_output=True,text=True).stdout.split('\n')
line=collections.Counter(); cur=None
it=iter(out)
for a in pcs:
    next(it); loc=next(it); line[loc.split('/')[-1]]+=cnt[a]
for k,v in line.most_common(int(sys.argv[4]) if len(sys.argv)>4 else 25): print('%5.2f%% %s'%(100*v/tot,k))
