#!/usr/bin/env python3
"""把本轮 8 份 exe.c 与 /data/inputs（前几轮）逐函数切开比对，输出差异摘要。

用法：python3 func_diff.py > ../evidence/func-diff.txt
"""
import re, os, glob, difflib
NEW = '/data/workspace/round3_exe'          # 本轮 zip 解压处
OLD = '/data/inputs'                        # 前几轮的反编译产物
MAP = {
 'Parented Predecessor Sequence 2.exe.c': 'Parented Predecessor Sequence.exe.c',
 'Parented Predecessor Matrix 2.exe.c': 'Parented Predecessor Matrix.exe.c',
 'Parented Predecessor Sequence 4.exe.c': 'Parented Predecessor Sequence 4.exe.c',
 'Parented Predecessor Sequence 4 weak.exe.c': 'Parented Predecessor Sequence 4 weak.exe.c',
 'Parented Predecessor Sequence 4 second.exe.c': 'Parented Predecessor Sequence 4 second.exe.c',
 'Parented Predecessor Sequence 4 third.exe.c': 'Parented Predecessor Sequence 4 third.exe.c',
 'Parented Predecessor Sequence 4 extremely weak.exe.c': 'Parented Predecessor Sequence 4 extremely weak.exe.c',
 'Parented Predecessor Sequence 4 fourth.exe.c': None,
}

def funcs(path):
    s = open(path, encoding='utf-8', errors='replace').read()
    out = {}
    for m in re.finditer(r'^// ([A-Za-z_][A-Za-z0-9_]*\([^)]*\))\s*$', s, re.M):
        n = m.group(1); st = m.end()
        nx = re.search(r'^// ', s[st:], re.M)
        en = st + nx.start() if nx else len(s)
        out.setdefault(n, s[st:en].strip())
    return out

N = lambda t: re.sub(r'\s+', ' ', t).strip()
for nf, of in MAP.items():
    fn = funcs(os.path.join(NEW, nf))
    print('\n===', nf, '===')
    if of is None:
        print('  ★ 全新文件（前几轮没有对应）')
        continue
    fo = funcs(os.path.join(OLD, of))
    same  = [k for k in fn if k in fo and N(fn[k]) == N(fo[k])]
    diff  = [k for k in fn if k in fo and N(fn[k]) != N(fo[k])]
    onlyN = [k for k in fn if k not in fo]
    onlyO = [k for k in fo if k not in fn]
    print('  旧文件:', of)
    print('  相同:', ', '.join(same) or '(无)')
    print('  ★不同:', ', '.join(diff) or '(无)')
    print('  仅新有:', ', '.join(onlyN) or '(无)')
    print('  仅旧有:', ', '.join(onlyO) or '(无)')
