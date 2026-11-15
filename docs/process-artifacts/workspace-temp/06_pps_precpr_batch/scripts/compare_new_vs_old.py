import subprocess, itertools, random
B='/data/workspace/ONP2/bin/'
def run(exe,cmds):
    inp=''.join(c+'\n' for c in cmds)+'\n'
    try: r=subprocess.run([B+exe],input=inp,capture_output=True,text=True,timeout=25)
    except subprocess.TimeoutExpired: return ['<超时>']*len(cmds)
    L=r.stdout.split('\n')
    if L and L[-1]=='': L.pop()
    return (L[2:]+['<缺>']*len(cmds))[:len(cmds)]
def seqs(n, maxv=5):
    out=[]
    for t in itertools.product(range(maxv+1), repeat=n):
        out.append(','.join(map(str,t)))
    return out
def find(a,b,kind='seq'):
    es = seqs(5,4) if kind=='seq' else ['(0)(1)','(0,0)(1,1)','(0,0)(1,1)(2,2)','(0,0)(1,0)','(0,0,0)(0,0,1)','(0,0)(1,1)(2,1)']
    cmds=[]
    for e in es:
        for n in [1,2,3]: cmds.append('4\n'+str(n)+'\n'+e)
    x,y=run(a,cmds),run(b,cmds)
    d=[(cmds[i],x[i],y[i]) for i in range(len(cmds)) if x[i]!=y[i]]
    print(f'{a} vs {b}: {len(cmds)} 条命令，差异 {len(d)} 条')
    for c,u,v in d[:8]: print(f'   {c.replace(chr(10)," "):24s} {a}={u:30s} {b}={v}')
    return d
print('=== 序列：穷举长度5、值0..4 ===')
find('pps2_precpr','pps2')
find('pps4_fourth','pps4_v2')
find('pps4_fourth','pps4_second')
