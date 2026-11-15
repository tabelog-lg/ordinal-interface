const { lprss } = require('./build/notations/lprss');
const { kpHydra } = require('./build/notations/kp_hydra');
const { pssHydra } = require('./build/notations/pss_hydra');
const line = (t) => console.log('\n=== ' + t + ' ===');
const J = (x) => JSON.stringify(x);

// ---------- 括号串 <-> 1-based PrSS 序列 ----------
function hydraToSeq(s) {
  const out = []; let d = 0;
  for (const c of s) { if (c === '(') { d++; out.push(d); } else if (c === ')') d--; }
  return out;
}
function seqToHydra(a) {
  let out = '', d = 0;
  for (const v of a) { while (d >= v) { out += ')'; d--; } out += '('; d = v; }
  while (d > 0) { out += ')'; d--; }
  return out;
}

// ---------- 按 Wiki 的 LPrSS 定义独立实现 ----------
// S[t] = (G, B, B_1, ..., B_{t-1}), B_m = B + m*d, d = s_n - s_k - 1
function refLprss(t, a) {
  if (a.length === 0) return [];
  const L = a[a.length - 1];
  let k = -1;
  for (let i = a.length - 2; i >= 0; i--) if (a[i] < L) { k = i; break; }
  if (k < 0) return a.slice();           // 后继/零：无基本列
  const G = a.slice(0, k), B = a.slice(k, a.length - 1);
  const d = L - a[k] - 1;
  const out = G.slice();
  for (let m = 0; m < t; m++) for (const v of B) out.push(v + m * d);
  return out;
}
const parseSeq = (s) => s === '0' ? [] : s.split(',').map(Number);
const renderSeq = (a) => a.length === 0 ? '0' : a.join(',');

// ---------- 1. LPrSS 差分 ----------
line('1. LPrSS: 实现 fs(n) 与 Wiki 参考 S[t] 差分');
const lprssSamples = ['1,2','1,3','1,3,3','1,3,4','1,3,5','1,4,6,6','1,7,3,9','1,2,3','1,5','1,2,4'];
for (let i = 0; i < 80; i++) {
  const n = 2 + Math.floor(Math.random() * 9);
  const a = [1]; for (let j = 1; j < n; j++) a.push(1 + Math.floor(Math.random() * 15));
  lprssSamples.push(a.join(','));
}
let mism = 0, offsetOK = 0;
for (const s of lprssSamples) {
  const a = parseSeq(s);
  for (let n = 0; n <= 5; n++) {
    const got = parseSeq(lprss.fs(n, s));
    const ref = refLprss(n, a);
    const next = refLprss(n + 1, a);
    if (J(got) !== J(next)) { mism++; if (mism <= 5) console.log('  不一致:', s, 'n=', n, 'got=', J(got), 'S[n+1]=', J(next)); }
    else offsetOK++;
    if (n > 0 && J(got) === J(ref)) console.log('  注意: 恰好等于 S[n]:', s, n);
  }
}
console.log('样本数:', lprssSamples.length, '×6 个 n; 实现 == S[n+1] 的次数:', offsetOK, '不一致:', mism);

// ---------- 2. KP Hydra: 括号串 <-> PrSS 双射差分 ----------
line('2. KP Hydra: 实现 fs(n) 与 PrSS 参考展开（经双射）差分');
function refPrssHydra(t, seq) {
  // PrSS 是 LPrSS 在 d=0 的特例
  const out = refLprss(t, seq);
  return seqToHydra(out);
}
const kpSamples = ['()','(())','((()))','(()())','(((())))','((()()))','((()))(())','(((())))(()()())','()()','(())()','()((()))'];
for (let i = 0; i < 80; i++) {
  const n = 1 + Math.floor(Math.random() * 9);
  const a = [1]; let d = 1;
  for (let j = 1; j < n; j++) { const step = Math.random() < 0.45 ? 1 : -Math.floor(Math.random() * Math.min(d, 3)); d = Math.max(1, d + (step > 0 ? 1 : -(Math.floor(Math.random() * Math.min(d - 1, 3) + 1)))); a.push(d); }
  kpSamples.push(seqToHydra(a));
}
let kpMism = 0, kpOK = 0;
for (const s of kpSamples) {
  const seq = hydraToSeq(s);
  for (let n = 0; n <= 5; n++) {
    let got; try { got = kpHydra.fs(n, s); } catch (e) { got = 'ERR'; }
    const ref = refPrssHydra(n, seq);         // S[n]
    const refNext = refPrssHydra(n + 1, seq); // S[n+1]
    if (got === refNext) kpOK++;
    else { kpMism++; if (kpMism <= 8) console.log('  不一致:', J(s), J(seq), 'n=', n, 'got=', J(got), 'seq=', J(hydraToSeq(got)), 'S[n+1]=', J(refNext), 'seq=', J(hydraToSeq(refNext))); }
  }
}
console.log('样本数:', kpSamples.length, '×6 个 n; 实现 == S[n+1] 的次数:', kpOK, '不一致:', kpMism);

line('2b. KP Hydra: less 与「序列字典序」对拍');
function seqLess(A, B) {
  let i = 0;
  for (;;) { if (B.length === i) return false; if (A.length === i) return true; if (A[i] < B[i]) return true; if (A[i] > B[i]) return false; i++; }
}
let lessMism = 0, lessN = 0;
for (let i = 0; i < kpSamples.length; i++) for (let j = 0; j < kpSamples.length; j++) {
  const a = kpSamples[i], b = kpSamples[j];
  lessN++;
  const got = kpHydra.less(a, b), ref = seqLess(hydraToSeq(a), hydraToSeq(b));
  if (got !== ref) { lessMism++; if (lessMism <= 6) console.log('  less 不一致:', J(a), J(hydraToSeq(a)), J(b), J(hydraToSeq(b)), 'got=', got, 'ref=', ref); }
}
console.log('比较对数:', lessN, '不一致:', lessMism);

// ---------- 3. PSS Hydra: 树解析与 Wiki 实例翻译 ----------
line('3. PSS Hydra: 树结构解析 / fs 输出的合法性');
// 串: label + '(' + children* + ')'；children 为森林
function parseTree(s) {
  let pos = 0;
  function one() {
    let num = '';
    while (pos < s.length && s[pos] >= '0' && s[pos] <= '9') num += s[pos++];
    if (pos >= s.length || s[pos] !== '(') throw new Error('缺少 ( @' + pos);
    pos++;
    const kids = [];
    while (pos < s.length && s[pos] !== ')') kids.push(one());
    if (pos >= s.length || s[pos] !== ')') throw new Error('缺少 ) @' + pos);
    pos++;
    return { v: Number(num), kids };
  }
  const t = one();
  if (pos !== s.length) throw new Error('尾部多余 @' + pos);
  return t;
}
function renderTree(t) { return String(t.v) + '(' + t.kids.map(renderTree).join('') + ')'; }
function legal(s) { try { return renderTree(parseTree(s)) === s; } catch (e) { return false; } }

const pssCases = [
  '0()','0(1())','0(1(2()))','0(1(2(3())))','0(0())','0(2())','0(1()1())','0(1()0())',
  '0(1(2(1())0()))','0(1(1()))0()','0(1()2())','0()0()','0(1(1(1())))',
];
for (const s of pssCases) {
  const row = [];
  for (let n = 0; n <= 3; n++) {
    let r; try { r = pssHydra.fs(n, s); } catch (e) { r = 'ERR ' + e.message; }
    row.push(`n=${n}:${J(r)}${legal(r) ? '' : '[非法串]'}`);
  }
  console.log(` ${J(s)} legal=${legal(s)}\n   ${row.join('\n   ')}`);
}

line('3b. PSS Hydra: Wiki 例 1/2/3 的候选翻译（ψnH ↔ label n-1）');
// 例1: ψ1H(ψ2H(ψ2H(0)))+ψ1H(0) -> 0(1(1()))0() ; 后继, pred = 0(1(1()))
const ex1 = '0(1(1()))0()';
// 例2: ψ1H(ψ2H(ψ3H(ψ2H(0))+ψ1H(0)))[3] -> 0(1(2(1())0()))
//      Wiki 结果: ψ1H(ψ2H(#2)+ψ2H(#2)+ψ2H(#2)), #2=ψ3H(ψ2H(0)) -> 0(1(2(1()))1(2(1()))1(2(1())))
const ex2 = '0(1(2(1())0()))';
const ex2Wiki3 = '0(1(2(1()))1(2(1()))1(2(1())))';
// 例3: ψ1H(ψ2H(0)+ψ2H(0))[2] -> 0(1()1())
//      Wiki 结果: ψ1H(ψ2H(0)+ψ1H(ψ2H(0))) -> 0(1()0(1()))
const ex3 = '0(1()1())';
const ex3Wiki2 = '0(1()0(1()))';
for (const [tag, s, n, wiki] of [['例1(后继)', ex1, null, null], ['例2', ex2, 3, ex2Wiki3], ['例3', ex3, 2, ex3Wiki2]]) {
  console.log(`\n ${tag}: 串=${J(s)} legal=${legal(s)} type=${pssHydra.typeOf(s)}`);
  if (wiki) {
    for (let k = 0; k <= 4; k++) {
      const r = pssHydra.fs(k, s);
      console.log(`   n=${k}: ${J(r)}  与 Wiki 结果 ${J(wiki)} ${r === wiki ? '完全一致' : (wiki.startsWith(r) || r.startsWith(wiki) ? '互为前缀' : '不同')}`);
    }
  } else {
    console.log(`   pred=${J(pssHydra.pred(s))}  期望前驱=${J('0(1(1()))')}`);
  }
}

line('3c. PSS Hydra: pred / typeOf / fs / less 内部一致性（合法树串）');
function leaves(t) { return t.kids.length === 0; }
for (const s of pssCases.filter(legal)) {
  const t = parseTree(s);
  const type = pssHydra.typeOf(s);
  let predOK = 'n/a';
  if (type === '2') { const p = pssHydra.pred(s); predOK = legal(p) || p === '0' ? '合法' : '非法串'; }
  const mono = [0,1,2].map(n => pssHydra.less(pssHydra.fs(n, s), pssHydra.fs(n + 1, s)));
  console.log(` ${J(s).padEnd(22)} type=${type} pred=${predOK} less(fs(n),fs(n+1))=${J(mono)} less(fs(2),s)=${pssHydra.less(pssHydra.fs(2,s),s)}`);
}
