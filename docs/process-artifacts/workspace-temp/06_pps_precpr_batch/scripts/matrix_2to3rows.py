#!/usr/bin/env python3
"""【重建】2~3 行矩阵穷举：证明 PPM2 precpr 与旧 ppm 在常规语料下完全等价。

原本写在 /tmp/r3mat.py，本轮 /tmp 被清空后按对话记录重建。
结果：21218 个表达式、42436 条命令、**差异 0 条**。
这个「0 差异」一度让人以为 PPM2 没改，后来用 matrix_4rows.py
（4 行 1 列穷举）才找到 69 条差异 —— 教训记在 docs/pps-precpr-batch/。

用法：python3 matrix_2to3rows.py
依赖：ONP2/bin/ppm、ONP2/bin/ppm2_precpr
"""
import subprocess, itertools

B = '/data/workspace/ONP2/bin/'


def run(exe, cmds):
    inp = ''.join(c + '\n' for c in cmds) + '\n'
    try:
        r = subprocess.run([B + exe], input=inp, capture_output=True,
                           text=True, timeout=30)
    except subprocess.TimeoutExpired:
        return ['<超时>'] * len(cmds)
    L = r.stdout.split('\n')
    if L and L[-1] == '':
        L.pop()
    return (L[2:] + ['<缺>'] * len(cmds))[:len(cmds)]


def mat(rows):
    return ''.join('(' + ','.join(map(str, t)) + ')' for t in rows)


exprs = []
for R in [2, 3]:
    for W in [2, 3]:
        for flat in itertools.product(range(3), repeat=R * W):
            if all(v == 0 for v in flat):
                continue
            exprs.append(mat([flat[i * W:(i + 1) * W] for i in range(R)]))

cmds = []
for e in exprs:
    for n in [1, 2]:
        cmds.append('4\n' + str(n) + '\n' + e)

print('矩阵表达式', len(exprs), '命令', len(cmds))
a, b = run('ppm2_precpr', cmds), run('ppm', cmds)
d = [(cmds[i], a[i], b[i]) for i in range(len(cmds)) if a[i] != b[i]]
print('差异', len(d), '条')
for c, u, v in d[:12]:
    print(f'   {c.replace(chr(10), " "):28s} precpr={u:34s} ppm={v}')
