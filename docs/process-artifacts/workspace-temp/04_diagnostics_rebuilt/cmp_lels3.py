#!/usr/bin/env python3
"""拿 LELS 原始源码编译的可执行，与复原版 bin/lels 逐条对拍（命令 1~5）。

命令 5 的差异是**有意**的修复（比较宽度不再只由 sb 决定），单独归类报告。

用法：
    g++ -O0 -o /tmp/lels_orig lels_orig_patched.cpp
    cd ONP2 && make
    python3 cmp_lels3.py

注意：原始源码的 txma() 返回局部数组地址（悬垂指针），必须用 -O0 编译，
      -O1 以上会在 compare0 里段错误。
"""
import subprocess, itertools, sys

ORIG = '/tmp/lels_orig'
MINE = '/data/workspace/ONP2/bin/lels'

EXPRS = [
    '(0)(1)', '(0)(2)', '(0,0)(0,1)', '(0,0)(1,1)', '(0,0)(1,0)',
    '(0,0,0)(0,0,1)', '(0,0,0)(0,1,0)', '(0,0,0)(1,1,1)', '(0,0,0,0)(0,0,0,1)',
    '(0,0)(1,1)(2,2)', '(0,0)(1,1)(2,1)', '(0,0)(1,1)(2,0)', '(0)(1)(2)',
    '(0,0,0)(0,0,1)(0,0,2)', '(0,0)(1,1)(2,2)(3,3)', '(0,0,0)(1,1,1)(2,2,2)',
]


def run(exe, cmd):
    try:
        r = subprocess.run([exe], input=cmd + '\n\n', capture_output=True, text=True, timeout=15)
    except subprocess.TimeoutExpired:
        return '<超时>'
    if r.returncode != 0:
        return f'<崩溃 rc={r.returncode}>'
    lines = r.stdout.split('\n')
    if lines and lines[-1] == '':
        lines.pop()
    return lines[2] if len(lines) > 2 else '<无输出>'


def cols(s):
    """估算列数，用来判断命令 5 的差异是否都落在『a 比 b 宽』这一类"""
    rows = [r for r in s.replace(')(', ')|(').split('|') if r.startswith('(')]
    return max((r.count(',') + 1 for r in rows), default=0)


cmds = []
for n in range(0, 7):
    cmds.append(('1', '1\n' + str(n)))
for e in EXPRS:
    cmds.append(('2', '2\n' + e))
    cmds.append(('3', '3\n' + e))
    for n in [0, 1, 2, 3, 4]:
        cmds.append(('4', '4\n' + str(n) + '\n' + e))
for a, b in itertools.product(EXPRS, EXPRS):
    cmds.append(('5', '5\n' + a + '\n' + b))

bad14, bad5_expected, bad5_unexpected, skipped = [], [], [], 0
for kind, c in cmds:
    ov = run(ORIG, c)
    mv = run(MINE, c)
    if ov.startswith('<崩溃') or ov == '<超时>':
        skipped += 1
        continue
    if ov == mv:
        continue
    if kind == '5':
        a, b = c.split('\n')[1], c.split('\n')[2]
        if cols(a) != cols(b):
            bad5_expected.append((c, ov, mv))
        else:
            bad5_unexpected.append((c, ov, mv))
    else:
        bad14.append((c, ov, mv))

print(f'命令 {len(cmds)} 条，原始崩溃/超时跳过 {skipped} 条')
print(f'  命令 1~4 不一致: {len(bad14)} 条')
for c, ov, mv in bad14[:10]:
    print(f'    {c!r}  原始={ov!r}  复原={mv!r}')
print(f'  命令 5 列数不同（预期会变，有意修复）: {len(bad5_expected)} 条')
print(f'  命令 5 列数相同却不一致（不该发生）: {len(bad5_unexpected)} 条')
for c, ov, mv in bad5_unexpected[:10]:
    print(f'    {c!r}  原始={ov!r}  复原={mv!r}')
sys.exit(1 if (bad14 or bad5_unexpected) else 0)
