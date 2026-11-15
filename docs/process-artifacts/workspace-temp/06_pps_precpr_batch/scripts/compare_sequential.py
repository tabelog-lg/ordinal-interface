#!/usr/bin/env python3
"""【重建】新旧规则逐条 spawn 对比 —— 本轮第一版，因每条命令单独起进程而超时废弃。

原本写在 /tmp/r3cmp.py，本轮整理时 /tmp 已被环境清空，按对话记录重建。
保留了它作为「为什么改成批量」的证据；实际用的是 compare_batch.py /
compare_new_vs_old.py。

用法：python3 compare_sequential.py
依赖：ONP2/bin/*（先 cd ONP2 && make）
"""
import subprocess, itertools

B = '/data/workspace/ONP2/bin/'
SEQ = ['0', '1', '0,1', '0,1,2', '0,1,2,3', '0,1,2,3,4', '0,2', '0,3', '1,2',
       '1,2,3', '0,1,0', '0,1,2,1', '0,1,2,3,0', '0,1,2,3,2',
       '0,1,2,3,4,5', '0,0', '2,3', '0,5', '9,1', '0,9,1']
MAT = ['(0)(1)', '(0,0)(1,1)', '(0,0)(1,1)(2,2)', '(0,0,0)(1,1,1)',
       '(0,0)(1,1)(2,1)', '(0,0)(0,1)', '(0,0,0)(0,0,1)',
       '(0,0)(1,0)', '(0,0,0)(0,1,0)', '(0)(1)(2)']


def run(exe, cmd):
    # ← 瓶颈在这里：每条命令单独 spawn 一次进程，约 3000 次
    try:
        r = subprocess.run([B + exe], input=cmd + '\n\n',
                           capture_output=True, text=True, timeout=15)
    except subprocess.TimeoutExpired:
        return '<超时>'
    if r.returncode != 0:
        return '<崩溃>'
    L = r.stdout.split('\n')
    if L and L[-1] == '':
        L.pop()
    return L[2] if len(L) > 2 else '<无>'


def cmds(kind):
    out = []
    es = MAT if kind == 'mat' else SEQ
    for n in range(6):
        out.append('1\n' + str(n))
    for e in es:
        out += ['2\n' + e, '3\n' + e] + ['4\n' + str(n) + '\n' + e for n in [0, 1, 2, 3]]
    for a, b in itertools.product(es, es):
        out.append('5\n' + a + '\n' + b)
    return out


def cmp(a, b, kind):
    cs = cmds(kind)
    d = []
    for c in cs:
        x, y = run(a, c), run(b, c)
        if x != y:
            d.append((c, x, y))
    print(f'  {a:24s} vs {b:24s}: {len(cs)} 条，差异 {len(d)} 条')
    for c, x, y in d[:5]:
        print(f'     {c.replace(chr(10), " "):26s} {a}={x:28s} {b}={y}')
    return d


print('=== 序列 ===')
cmp('pps2_precpr', 'pps2', 'seq')
cmp('pps4_fourth', 'pps4', 'seq')
cmp('pps4_fourth', 'pps4_v2', 'seq')
for v in ['pps4_weak', 'pps4_second', 'pps4_third', 'pps4_extremely_weak']:
    cmp('pps4_fourth', v, 'seq')
print('=== 矩阵 ===')
cmp('ppm2_precpr', 'ppm', 'mat')
