#!/usr/bin/env python3
"""用 GitHub API 下载远端文件内容（base64）并存到本地目录。

verify_remote.py 发现差异后，用这个把差异文件拉下来做 diff。
文件名里的 '/' 换成 '__'，避免建子目录。

用法：python3 dl_rem.py src/engine/plugins.ts tests/verify.ts ...
"""
import base64, json, os, sys, urllib.request, urllib.parse

REPO = 'tabelog-lg/ordinal-interface'
OUT = '/tmp/remote_dl'


def get(path):
    url = 'https://api.github.com/repos/%s/contents/%s?ref=main' % (
        REPO, urllib.parse.quote(path))
    req = urllib.request.Request(
        url, headers={'User-Agent': 'curl', 'Accept': 'application/vnd.github+json'})
    with urllib.request.urlopen(req, timeout=40) as r:
        return json.load(r)


for path in sys.argv[1:]:
    d = get(path)
    if 'content' not in d:
        print('!! no content:', path, d.get('message'))
        continue
    data = base64.b64decode(d['content'])
    out = os.path.join(OUT, path.replace('/', '__'))
    os.makedirs(OUT, exist_ok=True)
    with open(out, 'wb') as f:
        f.write(data)
    print(f'{path} -> {out} ({len(data)}B)')
