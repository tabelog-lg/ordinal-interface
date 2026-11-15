const J = (x) => JSON.stringify(x);
const line = (t) => console.log('\n=== ' + t + ' ===');
const req = (f) => require('./build/notations/' + f);
const SEQ = {
  prss_parented: req('prss_parented').prssParented,
  pps2: req('pps2').pps2, pps3: req('pps3').pps3, pps4: req('pps4').pps4,
  pps4_weak: req('pps4_weak').pps4Weak, pps4_second: req('pps4_second').pps4Second,
  pps4_third: req('pps4_third').pps4Third, pps4_extremely_weak: req('pps4_extremely_weak').pps4ExtremelyWeak,
};
const MAT = { ppm: req('ppm').ppm, ppm00t: req('ppm00t').ppm00t, ppm3: req('ppm3').ppm3 };
const parseCSV = (s) => s.split(',').map(Number);

function refPPS(n, seq, mode) {
  const a = seq.slice(); const y = a.length;
  if (n === 0) return a.slice(0, y - 1);
  const X = a[y - 1], badPos = X - 1;
  if (X <= 0 || badPos >= y) return null;
  const b = a[badPos], L = y - X;
  if (L <= 0) return null;
  let weak = false;
  for (let i = X; i <= y - 2; i++) if (a[i] === b) weak = true;
  if (weak) a[y - 1] = b;
  else if (mode === 'minus1') a[y - 1] -= 1;
  else { let f = -1; for (let j = X - 1; j >= b + 1; j--) { if (mode === 'scanLE' ? a[j - 1] <= b : a[j - 1] === b) { f = j; break; } } a[y - 1] = f >= 0 ? f : b; }
  const target = y + n * L - 1;
  for (let pos = X + 1; pos + L <= target; pos++) {
    const src = a[pos - 1]; a[pos + L - 1] = (src >= X) ? src + L : src;
  }
  return a.slice(0, target);
}
// 分类：是否「弱展开且 b>=X」（提升点偏差的唯一触发条件）
function classify(seq) {
  const y = seq.length, X = seq[y - 1], badPos = X - 1;
  if (X <= 0 || badPos >= y) return 'badroot-oob';
  const b = seq[badPos];
  let weak = false; for (let i = X; i <= y - 2; i++) if (seq[i] === b) weak = true;
  return (weak && b >= X) ? 'weak-b>=X' : 'other';
}

let seed = 777;
function rnd() { seed = (seed * 1103515245 + 12345) & 0x7fffffff; return seed / 0x7fffffff; }
// 值域 0..8，避开 9 / 99（bias=1 解析步进 bug）
const samples = [];
for (let t = 0; t < 200; t++) {
  const y = 4 + Math.floor(rnd() * 11);
  const a = [0]; for (let i = 1; i < y - 1; i++) a.push(Math.floor(rnd() * 9));
  const X = 1 + Math.floor(rnd() * (y - 2));
  a.push(X); samples.push(a);
}
line('1. 排除 9 之后：PPS1/PPS4 参考展开器差分');
for (const [key, mode, note] of [
  ['pps2', 'minus1', 'PPS1 主定义'],
  ['pps4', 'scanLE', 'PPS4 强展开 <=b'],
  ['pps4_weak', 'scanEQ', 'weak PPS4 强展开 ==b'],
]) {
  const obj = SEQ[key]; let ok = 0, bad = 0; const cats = {}, firstBad = [];
  for (const a of samples) for (let n = 0; n <= 5; n++) {
    const ref = refPPS(n, a, mode);
    let got; try { got = parseCSV(obj.fs(n, a.join(','))); } catch (e) { got = 'ERR'; }
    if (J(got) === J(ref)) ok++;
    else { bad++; const c = classify(a); cats[c] = (cats[c] || 0) + 1; if (firstBad.length < 4) firstBad.push({ a: a.join(','), n, got, ref, cat: c }); }
  }
  console.log(`\n-- ${key} (${note}) -- 一致=${ok} 不一致=${bad} 不一致分类=${J(cats)}`);
  for (const b of firstBad) console.log('   ', J(b.a), 'n=' + b.n, b.cat, 'got=', J(b.got), 'ref=', J(b.ref));
}

line('2. PPS1 定义文档实例对照（Wiki 地府段/良序极限式）');
const wiki = [
  '0,1,0,3', '0,1,0,2,0,4,4,3,0,4,3,0,11,9',
  '0,1,0,2,0,4,4,3,0,4,3,0,11,10',
  '0,1,0,2,0,4,4,3,0,4,3,0,11,10,0,0,10,0,17,10',
];
for (const s of wiki) {
  console.log(`\n ${J(s)}`);
  for (let n = 0; n <= 3; n++) {
    const ref = refPPS(n, parseCSV(s), 'minus1');
    console.log(`  n=${n}: pps2=${J(SEQ.pps2.fs(n,s))} ref=${J(ref)} ${J(SEQ.pps2.fs(n,s)) === J(ref ? ref.join(',') : null) ? '' : '(注: ref 为数组)'}`);
  }
}

line('3. bias=1 解析步进缺陷（值 9 / 99 触发）');
for (const s of ['0,9,11,1,1', '0,9,3', '0,99,3', '0,8,10,3', '0,10,3', '0,1,0,2,0,4,4,3,0,4,3,0,11,9,3']) {
  console.log(` ${J(s).padEnd(34)} type=${SEQ.pps2.typeOf(s)} pred=${J(SEQ.pps2.pred(s))} fs(0)=${J(SEQ.pps2.fs(0,s))} 期望 fs(0)≈删末项`);
}

line('4. PPS 系零表达式判定（"0" 应为 type=1）');
for (const [k, o] of Object.entries(SEQ)) {
  console.log(` ${k.padEnd(24)} typeOf("0")=${o.typeOf('0')} typeOf("")=${o.typeOf('')} pred("0")=${J(o.pred('0'))} less("0","0,1")=${o.less('0','0,1')}`);
}

line('5. PPM 变体差异触发（构造 b < 末项-1 的矩阵）');
const mats = [
  '(0,0)(1,1)(2,2)(3,3)(4,1)(5,5)',
  '(0,0)(1,1)(2,2)(3,1)(4,4)(6,6)',
  '(0,0,0)(1,1,1)(2,2,2)(3,3,3)(4,4,1)(5,5,5)',
  '(0,0)(1,1)(2,2)(3,3)(4,4)(5,5)',
];
for (const s of mats) {
  console.log(`\n-- ${J(s)} --`);
  const outs = {};
  for (const [k, o] of Object.entries(MAT)) {
    outs[k] = [0,1,2,3].map(n => { try { return o.fs(n, s); } catch (e) { return 'ERR ' + e.message; } });
    console.log(`  ${k.padEnd(8)} type=${o.typeOf(s)} ${J(outs[k])}`);
  }
  for (const k of ['ppm00t', 'ppm3']) {
    const d = outs[k].map((v, i) => v === outs.ppm[i] ? '' : `n=${i}:${J(v)}≠${J(outs.ppm[i])}`).filter(Boolean);
    console.log(`  ${k} 与 ppm 差异: ${d.length ? d.join(' | ') : '无'}`);
  }
}

line('6. PPS 家族 less 序性质（反自反/非对称/完全/传递）');
const S = ['0', '0,1', '0,1,0', '0,1,0,3', '0,1,2', '0,2,1', '0,1,0,2,0,4,4,3,0,4,3,0,11,9'];
for (const [k, o] of Object.entries(SEQ)) {
  let ir = 0, as = 0, to = 0, tr = 0;
  for (const a of S) { if (o.less(a, a)) ir++; for (const b of S) { const ab = o.less(a, b), ba = o.less(b, a); if (ab && ba) as++; if (!ab && !ba && a !== b) to++; for (const c of S) if (ab && o.less(b, c) && !o.less(a, c)) tr++; } }
  console.log(` ${k.padEnd(24)} 自反=${ir} 双向=${as} 不可比=${to} 传递=${tr}`);
}
