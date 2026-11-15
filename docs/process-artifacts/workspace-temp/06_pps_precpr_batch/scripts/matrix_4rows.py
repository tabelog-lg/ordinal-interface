import subprocess, itertools
B='/data/workspace/ONP2/bin/'
def run(exe,cmds):
    inp=''.join(c+'\n' for c in cmds)+'\n'
    try: r=subprocess.run([B+exe],input=inp,capture_output=True,text=True,timeout=30)
    except subprocess.TimeoutExpired: return ['<超时>']*len(cmds)
    L=r.stdout.split('\n')
    if L and L[-1]=='': L.pop()
    return (L[2:]+['<缺>']*len(cmds))[:len(cmds)]
exprs=[]
for flat in itertools.product(range(4), repeat=4):
    if all(v==0 for v in flat): continue
    exprs.append(''.join(f'({v})' for v in flat))
cmds=[]
for e in exprs:
    for n in [1,2,3]: cmds.append('4\n'+str(n)+'\n'+e)
print('4行1列表达式',len(exprs),'命令',len(cmds))
a,b=run('ppm2_precpr',cmds),run('ppm',cmds)
d=[(cmds[i],a[i],b[i]) for i in range(len(cmds)) if a[i]!=b[i]]
print('差异',len(d),'条')
for c,u,v in d[:10]: print(f'   {c.replace(chr(10)," "):22s} precpr={u:28s} ppm={v}')
