#!/usr/bin/env python3
"""【重建】新旧规则批量对比 —— 第一版超时后改成一次喂全部命令。

原本写在 /tmp/r3cmp2.py，本轮 /tmp 被清空后按对话记录重建。
输出见 ../evidence/ 与仓库 docs/pps-precpr-batch/。

用法：python3 compare_batch.py
依赖：ONP2/bin/*（先 cd ONP2 && make）
"""
import subprocess, itertools

B = '/data/workspace/ONP2/bin/'
SEQ = ['0', '1', '0,1', '0,1,2', '0,1,2,3', '0,1,2,3,4', '0,2', '1,2,3',
       '0,1,0', '0,1,2,1', '0,1,2,3,2', '9,1']
MAT = ['(0)(1)', '(0,0)(1,1)', '(0,0)(1,1)(2,2)', '(0,0,0)(1,1,1)',
       '(0,0)(1,1)(2,1)', '(0,0)(0,1)', '(0,0,0)(0,0,1)', '(0)(1)(2)']


def batch(exe, cmds):
    inp = ''.join(c + '\n' for c in cmds) + '\n'
    try:
        r = subprocess.run([B + exe], input=inp, capture_output=True,
                           text=True, timeout=25)
    except subprocess.TimeoutExpired:
        return ['<超时>'] * len(cmds)
    L = r.stdout.split('\n')
    if L and L[-1] == '':
        L.pop()
    return (L[2:] + ['<缺>'] * len(cmds))[:len(cmds)]


def cmds(kind):
    es = MAT if kind == 'mat' else SEQ
    out = ['1\n' + str(n) for n in range(5)]
    for e in es:
        out += ['2\n' + e, '3\n' + e] + ['4\n' + str(n) + '\n' + e for n in [0, 1, 2]]
    for a, b in itertools.product(es, es):
        out.append('5\n' + a + '\n' + b)
    return out


def cmp(a, b, kind):
    cs = cmds(kind)
    x, y = batch(a, cs), batch(b, cs)
    d = [(c, x[i], y[i]) for i, c in enumerate(cs) if x[i] != y[i]]
    print(f'  {a:22s} vs {b:22s}: {len(cs)} 条，差异 {len(d)} 条')
    for c, u, v in d[:4]:
        print(f'     {c.replace(chr(10), " "):24s} {a}={u:26s} {b}={v}')


print('=== 序列 ===')
for v in ['pps2', 'pps4', 'pps4_v2', 'pps4_weak', 'pps4_second',
          'pps4_third', 'pps4_extremely_weak']:
    cmp('pps2_precpr' if v == 'pps2' else 'pps4_fourth', v, 'seq')
print('=== 矩阵 ===')
cmp('ppm2_precpr', 'ppm', 'mat')
