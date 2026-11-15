#!/usr/bin/env python3
"""用 git blob SHA 精确比对远端 GitHub 仓库与本地副本。

git blob sha = sha1(b"blob <len>\\0" + content) —— 只要内容差一个字节，sha 就不同。
这样不用下载文件内容就能确认两边是否一致。

用法：python3 verify_remote.py
"""
import hashlib, json, os, urllib.request, urllib.parse

REPO = 'tabelog-lg/ordinal-interface'
BRANCH = 'main'
LOCAL = '/data/workspace/integration'


def api(path):
    url = 'https://api.github.com/repos/%s/contents/%s?ref=%s' % (
        REPO, urllib.parse.quote(path), BRANCH)
    req = urllib.request.Request(
        url, headers={'User-Agent': 'curl', 'Accept': 'application/vnd.github+json'})
    with urllib.request.urlopen(req, timeout=40) as r:
        return json.load(r)


def blob_sha(path):
    with open(path, 'rb') as f:
        data = f.read()
    h = hashlib.sha1()
    h.update(b'blob %d\0' % len(data))
    h.update(data)
    return h.hexdigest(), len(data)


def walk(path=''):
    """递归列出远端所有文件 (path -> (sha, size))"""
    out = {}
    for e in api(path):
        if e['type'] == 'dir':
            out.update(walk(e['path']))
        else:
            out[e['path']] = (e['sha'], e['size'])
    return out


remote = walk()
print(f'远端文件 {len(remote)} 个\n')

only_remote, only_local, diff = [], [], []
for rp, (rsha, rsize) in sorted(remote.items()):
    lp = os.path.join(LOCAL, rp)
    if not os.path.exists(lp):
        only_remote.append((rp, rsize))
        continue
    lsha, lsize = blob_sha(lp)
    if lsha != rsha:
        diff.append((rp, rsize, lsize))

local_files = set()
for root, dirs, files in os.walk(LOCAL):
    dirs[:] = [d for d in dirs if d not in ('.git', 'node_modules', '__pycache__', 'bin')]
    for f in files:
        local_files.add(os.path.relpath(os.path.join(root, f), LOCAL))
for lp in sorted(local_files):
    if lp not in remote:
        only_local.append((lp, os.path.getsize(os.path.join(LOCAL, lp))))

print(f'【内容不同】{len(diff)} 个')
for rp, rs, ls in diff:
    print(f'    {rp}  远端{rs}B  本地{ls}B')
print(f'\n【仅远端有】{len(only_remote)} 个')
for rp, rs in only_remote:
    print(f'    {rp}  ({rs}B)')
print(f'\n【仅本地有】{len(only_local)} 个')
for lp, ls in only_local:
    print(f'    {lp}  ({ls}B)')
