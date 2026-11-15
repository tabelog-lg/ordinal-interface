#!/usr/bin/env python3
"""【重建·失败版】想用 Python 直接 import CJS 编译产物做 TS↔C++ 对拍，失败。

原本写在 /tmp/r3cross.py，本轮 /tmp 被清空后按对话记录重建。
报错：ModuleNotFoundError: No module named 'index'
（/data/workspace/onp2-ts/dist-cjs/index.js 是 CommonJS，Python 导入不了）

保留它是为了记录「为什么最后改用 Node 写 cross_check_ts_cpp.js」。
能跑通的版本见 cross_check_ts_cpp.js。
"""
import subprocess, itertools, sys

B = '/data/workspace/ONP2/bin/'
sys.path.insert(0, '/data/workspace/onp2-ts/dist-cjs')
from index import NOTATIONS  # noqa: E402  ← 就是这一行失败


def cpp(exe, cmds):
    inp = ''.join(c + '\n' for c in cmds) + '\n'
    r = subprocess.run([B + exe], input=inp, capture_output=True, text=True, timeout=40)
    L = r.stdout.split('\n')
    if L and L[-1] == '':
        L.pop()
    return (L[2:] + ['<缺>'] * len(cmds))[:len(cmds)]


def ts(p, cmds):
    out = []
    for c in cmds:
        t = c.split('\n')
        try:
            if t[0] == '1':
                out.append(p.fsLimit(int(t[1])))
            elif t[0] == '2':
                out.append(p.typeOf(t[1]))
            elif t[0] == '3':
                out.append(p.pred(t[1]))
            elif t[0] == '4':
                out.append(p.fs(int(t[1]), t[2]))
            elif t[0] == '5':
                out.append('2' if p.less(t[1], t[2]) else '1')
        except Exception as e:
            out.append('<TS异常 ' + str(e) + '>')
    return out


seqs = [','.join(map(str, t)) for t in itertools.product(range(5), repeat=5)]
mats = [''.join('(' + str(v) + ')' for v in t)
        for t in itertools.product(range(4), repeat=4) if any(t)]


def check(id, exprs):
    p = NOTATIONS[id]
    cmds = []
    for e in exprs:
        for n in [0, 1, 2, 3]:
            cmds.append('4\n' + str(n) + '\n' + e)
    for n in range(5):
        cmds.append('1\n' + str(n))
    for e in exprs[:40]:
        cmds += ['2\n' + e, '3\n' + e]
    a, b = cpp(id, cmds), ts(p, cmds)
    d = [(cmds[i], a[i], b[i]) for i in range(len(cmds)) if a[i] != b[i]]
    print(f'  {id:20s} {len(cmds):6d} 条  不一致 {len(d)} 条')
    return len(d)


total = check('pps2_precpr', seqs) + check('pps4_fourth', seqs) + check('ppm2_precpr', mats)
print('合计不一致', total)
