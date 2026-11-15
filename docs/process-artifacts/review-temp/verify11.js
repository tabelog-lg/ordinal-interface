const J = (x) => JSON.stringify(x);
const line = (t) => console.log('\n=== ' + t + ' ===');
const { residueClass: RCS } = require('./build/notations/residue_class');
const { coprime: CPS } = require('./build/notations/coprime');

// ---------- 通用工具 ----------
const parseCSV = (s) => s.split(',').map(Number);
const renderCSV = (a) => a.join(',');
function gcd(a, b) { a = Math.abs(a); b = Math.abs(b); while (b) { [a, b] = [b, a % b]; } return a; }
// 父项：左侧最右边小于自己的项（LPrSS / CpS / RCS 共用）
function parentOf(a, i) { for (let j = i - 1; j >= 0; j--) if (a[j] < a[i]) return j; return -1; }
// 祖先链：从直接父开始，由右往左
function ancestors(a, i) { const c = []; let p = parentOf(a, i); while (p >= 0) { c.push(p); p = parentOf(a, p); } return c; }

// ---------- LPrSS 展开（前一轮已验证的实现，作为 CpS/RCS 的展开骨架） ----------
function lprssExpand(n, b) {
  if (b.length === 0) return b;
  const m = b.length, last = b[m - 1];
  if (n === 0) return b.slice(0, m - 1);
  const i = parentOf(b, m - 1);
  if (i < 0) return null;
  const delta = last - b[i] - 1;
  const L = m - i - 1;
  const total = m + L * n - 1;
  const r = b.slice();
  for (let j = m - 1; j < total; j++) r[j] = r[j - L] + delta;
  return r.slice(0, total);
}

// ---------- CpS 参考器：坏根 = 祖先链中最靠右与末项互素者；展开 = LPrSS 展开 ----------
function cpsRef(n, seq) {
  const a = seq.slice(), m = a.length, last = a[m - 1];
  if (n === 0) return a.slice(0, m - 1);
  const chain = ancestors(a, m - 1);
  let k = null;
  for (const idx of chain) if (gcd(last, a[idx]) === 1) { k = idx; break; }
  if (k === null) return null; // 定义未规定「无互素祖先」
  const L = m - 1 - k, delta = last - a[k] - 1, total = m + L * n - 1;
  const r = a.slice();
  for (let j = m - 1; j < total; j++) r[j] = r[j - L] + delta;
  return r.slice(0, total);
}

// ---------- RCS 参考器：坏根 = 祖先链中最靠右覆盖全部模 k 余数类者；展开假设同 LPrSS ----------
function covers(a, from, k) {
  if (k <= 0) return false;
  for (let c = 0; c < k; c++) {
    let hit = false;
    for (let j = from; j < a.length; j++) if (((a[j] % k) + k) % k === c) { hit = true; break; }
    if (!hit) return false;
  }
  return true;
}
function rcsRef(n, seq) {
  const a = seq.slice(), m = a.length, last = a[m - 1];
  if (n === 0) return a.slice(0, m - 1);
  const p = parentOf(a, m - 1);
  if (p < 0) return null;
  const k = last - a[p]; // 末项与父项之差
  const chain = [p, ...ancestors(a, p)];
  let x = null;
  for (const idx of chain) if (covers(a, idx, k)) { x = idx; break; }
  if (x === null) return null; // fallback 分支：定义有歧义，跳过
  const L = m - 1 - x, delta = last - a[x] - 1, total = m + L * n - 1;
  const r = a.slice();
  for (let j = m - 1; j < total; j++) r[j] = r[j - L] + delta;
  return r.slice(0, total);
}

// ---------- 样本 ----------
let seed = 20261107;
function rnd() { seed = (seed * 1103515245 + 12345) & 0x7fffffff; return seed / 0x7fffffff; }
const samples = [];
for (let t = 0; t < 160; t++) {
  const m = 3 + Math.floor(rnd() * 9);
  const a = [1]; // 合法式：1 开头
  for (let i = 1; i < m; i++) a.push(1 + Math.floor(rnd() * 15));
  if (a[m - 1] === 1) a[m - 1] = 2; // 保证末项非 1（极限）
  samples.push(a);
}
// 手工样本（含互素/不互素、余数类齐全/缺失）
const hand = [
  [1, 2], [1, 3], [1, 4], [1, 2, 3], [1, 2, 4], [1, 3, 5], [1, 4, 6],
  [1, 2, 3, 4], [1, 2, 4, 8], [1, 3, 5, 7], [1, 6, 8, 10], [1, 2, 6, 7, 8, 9, 10],
  [1, 5, 10, 15, 20], [1, 2, 3, 5, 7, 11, 13], [1, 4, 7, 10, 13],
];
const all = [...hand, ...samples];

line('1. CpS：实现 fs(n) 与「互素坏根 + LPrSS 展开」参考器差分');
{
  let ok = 0, bad = 0, skip = 0; const firstBad = [];
  for (const a of all) for (let n = 0; n <= 5; n++) {
    const ref = cpsRef(n, a);
    if (ref === null) { skip++; continue; }
    let got; try { got = parseCSV(CPS.fs(n, renderCSV(a))); } catch (e) { got = 'ERR ' + e.message; }
    if (J(got) === J(ref)) ok++;
    else { bad++; if (firstBad.length < 8) firstBad.push({ a: renderCSV(a), n, got, ref }); }
  }
  console.log(`一致=${ok} 不一致=${bad} 跳过(无互素祖先)=${skip}`);
  for (const b of firstBad) console.log('   ', J(b.a), 'n=' + b.n, 'got=', J(b.got), 'ref=', J(b.ref));
}

line('2. CpS：坏根定位专项（gcd 边界 / 0 与 1 / 无互素祖先）');
for (const s of ['1,2', '1,4,6', '1,2,4,8', '1,6,10,15', '1,3,5,7', '1,1,2', '1,0,2']) {
  const a = parseCSV(s), last = a[a.length - 1];
  const chain = ancestors(a, a.length - 1);
  const firstCoprime = chain.find(i => gcd(last, a[i]) === 1);
  let got; try { got = `type=${CPS.typeOf(s)} pred=${J(CPS.pred(s))} fs(1)=${J(CPS.fs(1, s))}`; } catch (e) { got = 'ERR ' + e.message; }
  console.log(` ${J(s).padEnd(14)} 末项=${last} 祖先链值=${J(chain.map(i => a[i]))} 最右互素=${firstCoprime === undefined ? '无' : a[firstCoprime]}  ${got}`);
}

line('3. RCS：实现 fs(n) 与「覆盖余数类坏根 + LPrSS 展开」参考器差分');
{
  let ok = 0, bad = 0, skip = 0; const firstBad = [];
  for (const a of all) for (let n = 0; n <= 5; n++) {
    const ref = rcsRef(n, a);
    if (ref === null) { skip++; continue; }
    let got; try { got = parseCSV(RCS.fs(n, renderCSV(a))); } catch (e) { got = 'ERR ' + e.message; }
    if (J(got) === J(ref)) ok++;
    else { bad++; if (firstBad.length < 8) firstBad.push({ a: renderCSV(a), n, got, ref }); }
  }
  console.log(`一致=${ok} 不一致=${bad} 跳过(fallback 或 k<=0)=${skip}`);
  for (const b of firstBad) console.log('   ', J(b.a), 'n=' + b.n, 'got=', J(b.got), 'ref=', J(b.ref));
}

line('4. RCS：坏根覆盖判定专项（按定义复算覆盖情况）');
for (const s of ['1,2,3,4,5', '1,2,4,6,8', '1,3,5,7,9', '1,2,3,5,7,9', '1,4,7,10,13', '1,2,6,7,8,9,10']) {
  const a = parseCSV(s), m = a.length, last = a[m - 1], p = parentOf(a, m - 1);
  const k = p >= 0 ? last - a[p] : null;
  const chain = p >= 0 ? [p, ...ancestors(a, p)] : [];
  const coverInfo = chain.map(idx => ({ idx, val: a[idx], covers: k > 0 ? covers(a, idx, k) : false }));
  let out; try { out = `fs(1)=${J(RCS.fs(1, s))} fs(2)=${J(RCS.fs(2, s))}`; } catch (e) { out = 'ERR ' + e.message; }
  console.log(` ${J(s).padEnd(22)} k=${k} 祖先覆盖=${J(coverInfo)} ${out}`);
}

line('5. RCS / CpS：fsLimit / typeOf / pred / 零与后继');
for (const [name, o] of [['RCS', RCS], ['CpS', CPS]]) {
  console.log(`\n-- ${name} --`);
  console.log('  fsLimit(0..4):', [0, 1, 2, 3, 4].map(a => `a=${a}:${J(o.fsLimit(a))} type=${o.typeOf(o.fsLimit(a))}`).join('\n    '));
  for (const s of ['0', '1', '1,1', '1,2', '1,2,1', '1,0,2', '2,3', '1,-1,2', 'abc', '']) {
    let r; try { r = `type=${o.typeOf(s)} pred=${J(o.pred(s))} fs(0)=${J(o.fs(0, s))} fs(1)=${J(o.fs(1, s))}`; } catch (e) { r = 'ERR ' + e.message; }
    console.log(`  ${J(s).padEnd(10)} ${r}`);
  }
}

line('6. RCS / CpS：基本列实例（fs(n) n=0..4）');
for (const s of ['1,2', '1,3', '1,2,3', '1,4,6', '1,2,3,5,7,11,13']) {
  console.log(`\n-- ${J(s)} --`);
  for (const [name, o] of [['RCS', RCS], ['CpS', CPS]]) {
    const row = [];
    for (let n = 0; n <= 4; n++) { let r; try { r = o.fs(n, s); } catch (e) { r = 'ERR'; } row.push(`n=${n}:${J(r)}`); }
    console.log(`  ${name}: ${row.join(' | ')}`);
  }
}

line('7. RCS / CpS：less 序性质与 fs 单调性');
for (const [name, o] of [['RCS', RCS], ['CpS', CPS]]) {
  const S = ['0', '1', '1,1', '1,2', '1,2,1', '1,3', '1,4,6', '1,2,3,5,7,11,13'];
  let ir = 0, as = 0, to = 0, tr = 0;
  for (const a of S) { if (o.less(a, a)) ir++; for (const b of S) { const ab = o.less(a, b), ba = o.less(b, a); if (ab && ba) as++; if (!ab && !ba && a !== b) to++; for (const c of S) if (ab && o.less(b, c) && !o.less(a, c)) tr++; } }
  const mono = [0, 1, 2].map(n => o.less(o.fs(n, '1,4,6'), o.fs(n + 1, '1,4,6')));
  console.log(` ${name}: 自反=${ir} 双向=${as} 不可比=${to} 传递违反=${tr}  less(fs(n),fs(n+1))=${J(mono)}`);
}

line('8. RCS / CpS：纯函数性（连续调用 / less 之后 fs / fs 之后 less）');
for (const [name, o] of [['RCS', RCS], ['CpS', CPS]]) {
  const s = '1,4,6';
  const a = o.fs(3, s), b = o.fs(3, s);
  o.less('1,2', s); const c = o.fs(3, s);
  o.fs(2, s); const d = o.less('1,2', s);
  console.log(` ${name}: fs 两次一致=${a === b}  less 后 fs 一致=${a === c}  fs 后 less=${d}  (基线 ${J(o.less('1,2', s))})`);
}
