#!/usr/bin/env python3
"""【重建】远端 main 快照结构审计 —— 「再看一次远端」那轮的内联脚本汇总。

原本是若干次 `python3 - <<'PY'` 内联 heredoc，从未落盘；本轮按对话记录重建为
一份可复跑脚本。用于确认当时看到的到底是哪个 commit、以及 docs/ 下新增了什么。

用法：python3 remote_snapshot_audit.py [remote_main.zip]
依赖：codeload 下载的 zip（下载缓存，不随本包交付）。
      curl -sS -L -o remote_main.zip \
        https://codeload.github.com/tabelog-lg/ordinal-interface/zip/refs/heads/main
"""
import sys, zipfile, collections, re, json

path = sys.argv[1] if len(sys.argv) > 1 else '/data/workspace/remote_main.zip'
z = zipfile.ZipFile(path)
P = 'ordinal-interface-main/'
files = [n for n in z.namelist() if not n.endswith('/')]

print('=== 快照元信息 ===')
print('zip comment (= commit SHA):', z.comment.decode('ascii', 'replace'))
print('zip 条目总数:', len(z.namelist()), ' 实际文件数:', len(files))
print('坏文件:', z.testzip())

print('\n=== 顶层分布 ===')
c = collections.Counter(n[len(P):].split('/')[0] if n.startswith(P) else '(?)' for n in files)
for k, v in sorted(c.items()):
    print(f'   {k:28s} {v}')

print('\n=== docs/ 一级文件（上一版包之后新增的导航层） ===')
for n in sorted(files):
    r = n[len(P):]
    if r.startswith('docs/') and r.count('/') == 1:
        print(f'   {r:44s} {z.getinfo(n).file_size:8d} B')

print('\n=== docs/ 子目录文件数 ===')
c2 = collections.Counter(n[len(P):].split('/')[1] if n[len(P):].startswith('docs/') else '(非docs)'
                         for n in files)
for k, v in sorted(c2.items()):
    print(f'   {k:34s} {v}')

print('\n=== src/notations 注册表（33 个） ===')
idx = z.read(P + 'src/notations/index.ts').decode('utf-8')
ids = re.findall(r'^\s{2}([a-z0-9_]+):\s*\w+,', idx, re.M)
print('   共', len(ids), '个；含 pps4_v2:', 'pps4_v2' in ids)
print('   ', ', '.join(ids))

print('\n=== cpp/notations 基准数 ===')
cpp = [n[len(P + 'docs/restored/cpp/notations/'):] for n in files
       if n.startswith(P + 'docs/restored/cpp/notations/') and n.endswith('.cpp')]
print('   ', len(cpp), '个 .cpp；含 pps4_v2.cpp:', 'pps4_v2.cpp' in cpp)

print('\n=== 真实 exe 对拍汇总（reviews/audit-crosscheck-summary.json） ===')
d = json.loads(z.read(P + 'docs/reviews/audit-crosscheck-summary.json'))
nn = d['notations']
print('   记号数', len(nn), ' 总命令', sum(v['total'] for v in nn.values()),
      ' ok', sum(v['ok'] for v in nn.values()),
      ' mismatch', sum(v['mismatch'] for v in nn.values()),
      ' ts_only_bad', sum(v['ts_only_bad'] for v in nn.values()),
      ' exe_only_bad', sum(v['exe_only_bad'] for v in nn.values()))
