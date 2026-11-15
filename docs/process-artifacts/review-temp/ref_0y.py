import json

def ancestors(par, j):
    s = set(); c = j
    while c is not None and c >= 0:
        if c in s: break
        s.add(c); c = par[c]
    return s

def parents(row, prev_par):
    x = len(row); par = [None]*x
    for j in range(x):
        if row[j] == 1:
            par[j] = None; continue
        for k in range(j-1, -1, -1):
            if row[k] < row[j] and (prev_par is None or k in ancestors(prev_par, j)):
                par[j] = k; break
        if par[j] is None: par[j] = 0
    return par

def fb_layers(seq, max_layers=25):
    row = list(seq); prev = None; out = []
    for _ in range(max_layers):
        par = parents(row, prev)
        fb = [1 if par[j] is None else row[j]-row[par[j]] for j in range(len(row))]
        out.append(fb)
        if fb[-1] == 1: return out, True
        row, prev = fb, par
    return out, False

data = json.load(open('fb_impl.json'))
mismatches = []
for item in data:
    s = item['s']
    seq = [int(t) for t in s.split(',')]
    ref, terminated = fb_layers(seq)
    impl = item['layers']            # 实现打印到递归前的 fb 行
    k = min(len(impl), len(ref))
    ok = impl[:k] == ref[:k] and len(impl) <= len(ref)
    if not ok:
        mismatches.append((s, impl, ref[:len(impl)+1], item['err']))
print('总样本:', len(data))
print('定义侧计算未收敛:', sum(1 for it in data if not fb_layers([int(t) for t in it['s'].split(',')])[1]))
print('实现报错:', sum(1 for it in data if it['err']))
print('阶差层逐层不一致样本数:', len(mismatches))
for m in mismatches[:12]:
    print(' 差异:', m[0], 'impl=', m[1], 'ref=', m[2], 'err=', m[3])
# 附加：按定义算出的坏根列与实现 an[x-1] 对比（用根列 = 最后一行末元素父下标）
print('\n--- 抽样：定义坏根列 vs 实现根列(由 l 反推) ---')
for s in ['1,4,6,4','1,4,6,3,7,9,7','1,5','1,4,7,10,7']:
    seq=[int(t) for t in s.split(',')]
    layers,_=fb_layers(seq)
    # 最后一层 fb[-1]==1 所在行是第 len(layers)-1 行；其父下标需重算该行父表
    row=list(seq); prev=None
    for i in range(len(layers)-1):
        par=parents(row,prev); row,prev=layers[i],par
    lastpar=parents(row,prev)
    print(f'  {s}: 山脉层数={len(layers)}, 定义根列(最后一行末元素父)={lastpar[-1]}')
