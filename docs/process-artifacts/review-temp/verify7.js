const J = (x) => JSON.stringify(x);
const line = (t) => console.log('\n=== ' + t + ' ===');
const req = (f) => require('./build/notations/' + f);

const SEQ = {
  prss_parented: req('prss_parented').prssParented,
  pps2: req('pps2').pps2,
  pps3: req('pps3').pps3,
  pps4: req('pps4').pps4,
  pps4_weak: req('pps4_weak').pps4Weak,
  pps4_second: req('pps4_second').pps4Second,
  pps4_third: req('pps4_third').pps4Third,
  pps4_extremely_weak: req('pps4_extremely_weak').pps4ExtremelyWeak,
};
const MAT = {
  ppm: req('ppm').ppm,
  ppm00t: req('ppm00t').ppm00t,
  ppm3: req('ppm3').ppm3,
};

// ---------- 按 Wiki PPS1 / PPS4 定义独立实现 ----------
// seq: 0-based 真实值数组，首项 0；X=末项值，坏根=第 X 项(1-based)，b=坏根值，L=y-X
// mode: 'minus1' (PPS1 强展开) | 'scanLE' (PPS4 强展开) | 'scanEQ' (weak 版)
function refPPS(n, seq, mode) {
  const a = seq.slice();
  const y = a.length;
  if (n === 0) return a.slice(0, y - 1);
  const X = a[y - 1];
  const badPos = X - 1;
  if (X <= 0 || badPos >= y) return null;
  const b = a[badPos];
  const L = y - X;
  if (L <= 0) return null;
  // 弱展开：末项与坏根之间（1-based (X,y)）存在值 = b
  let weak = false;
  for (let i = X; i <= y - 2; i++) if (a[i] === b) weak = true;
  if (weak) a[y - 1] = b;
  else if (mode === 'minus1') a[y - 1] = a[y - 1] - 1;
  else {
    // PPS4 强展开：1-based 列标 (b, X) 内从右往左找第一个 值 <=(或 ==) b 的项，取列标
    let found = -1;
    for (let j = X - 1; j >= b + 1; j--) {
      const hit = mode === 'scanLE' ? a[j - 1] <= b : a[j - 1] === b;
      if (hit) { found = j; break; }
    }
    a[y - 1] = found >= 0 ? found : b;
  }
  const target = y + n * L - 1; // 基本列 [n] 展开到第 y+nL-1 项
  for (let pos = X + 1; pos + L <= target; pos++) {
    const src = a[pos - 1];
    a[pos + L - 1] = (src >= X) ? src + L : src;
  }
  return a.slice(0, target);
}
const parseCSV = (s) => s.split(',').map(Number);
const renderCSV = (a) => a.join(',');

// ---------- 样本 ----------
const wikiExprs = [
  '0,1,0,3',
  '0,1,0,2,0,4,4,3,0,4,3,0,11,9',
  '0,1,0,2,0,4,4,3,0,4,3,0,11,10',
  '0,1,0,2,0,4,4,3,0,4,3,0,11,10,0,0,10,0,17,9',
  '0,1,0,2,0,4,4,3,0,4,3,0,11,10,0,0,10,0,17,10',
];
let seed = 20261107;
function rnd() { seed = (seed * 1103515245 + 12345) & 0x7fffffff; return seed / 0x7fffffff; }
const samples = [];
for (let t = 0; t < 120; t++) {
  const y = 4 + Math.floor(rnd() * 11);
  const a = [0];
  for (let i = 1; i < y - 1; i++) a.push(Math.floor(rnd() * 13));
  const X = 1 + Math.floor(rnd() * (y - 2));   // 保证 1<=X<=y-2, L>=2
  a.push(X);
  samples.push(renderCSV(a));
}
const all = [...wikiExprs, ...samples];

// ---------- 1. 序列插件差分 ----------
line('1. PPS 序列插件：实现 fs(n) 与 Wiki 参考展开器差分');
const mapping = [
  ['pps2', 'minus1', 'PPS1 主定义候选（弱=b / 强=-1，提升点照抄）'],
  ['pps3', 'minus1', 'PPS3（强展开 -1，提升点带再抬升）'],
  ['pps4', 'scanLE', 'PPS4（强展开取最右 ≤b 的列标）'],
  ['pps4_weak', 'scanEQ', 'weak PPS4（强展开条件收紧为 ==）'],
];
for (const [key, mode, note] of mapping) {
  const obj = SEQ[key];
  let ok = 0, bad = 0, skip = 0; const firstBad = [];
  for (const s of all) {
    for (let n = 0; n <= 5; n++) {
      const ref = refPPS(n, parseCSV(s), mode);
      if (ref === null) { skip++; continue; }
      let got;
      try { got = parseCSV(obj.fs(n, s)); } catch (e) { got = 'ERR ' + e.message; }
      if (J(got) === J(ref)) ok++;
      else { bad++; if (firstBad.length < 6) firstBad.push({ s, n, got, ref }); }
    }
  }
  console.log(`\n-- ${key} (${note}) --`);
  console.log(`  一致=${ok} 不一致=${bad} 跳过=${skip}`);
  for (const b of firstBad) console.log('   ', J(b.s), 'n=' + b.n, 'got=', J(b.got), 'ref=', J(b.ref));
}

// ---------- 2. 具体展开实例 ----------
line('2. PPS: Wiki 表达式的 fs(n) 实际输出（n=0..3）');
for (const s of wikiExprs) {
  console.log(`\n-- ${J(s)} --`);
  for (const [key, obj] of [['pps2', SEQ.pps2], ['pps4', SEQ.pps4]]) {
    const row = [];
    for (let n = 0; n <= 3; n++) { let r; try { r = obj.fs(n, s); } catch (e) { r = 'ERR'; } row.push(`n=${n}:${J(r)}`); }
    console.log(`  ${key}: ${row.join(' | ')}`);
  }
}

// ---------- 3. 四个弱化版与 PPS4 的差异计数 ----------
line('3. PPS4 弱化版：与 pps4 的 fs(n) 输出差异计数');
const diffs = {};
for (const key of ['pps4_weak', 'pps4_second', 'pps4_third', 'pps4_extremely_weak']) diffs[key] = 0;
let cmp = 0;
for (const s of samples) for (let n = 0; n <= 3; n++) {
  const base = SEQ.pps4.fs(n, s); cmp++;
  for (const key of Object.keys(diffs)) if (SEQ[key].fs(n, s) !== base) diffs[key]++;
}
console.log('比较次数:', cmp, '各变体与 pps4 不同次数:', J(diffs));

// ---------- 4. prss_parented 与 PPS1 参考 ----------
line('4. prss_parented 与 PPS1 参考展开器差分');
{
  let ok = 0, bad = 0, skip = 0; const firstBad = [];
  for (const s of all) for (let n = 0; n <= 4; n++) {
    const ref = refPPS(n, parseCSV(s), 'minus1');
    if (ref === null) { skip++; continue; }
    let got; try { got = parseCSV(SEQ.prss_parented.fs(n, s)); } catch (e) { got = 'ERR'; }
    if (J(got) === J(ref)) ok++; else { bad++; if (firstBad.length < 5) firstBad.push({ s, n, got, ref }); }
  }
  console.log(`一致=${ok} 不一致=${bad} 跳过=${skip}`);
  for (const b of firstBad) console.log('   ', J(b.s), 'n=' + b.n, 'got=', J(b.got), 'ref=', J(b.ref));
}

// ---------- 5. fsLimit / typeOf / pred / 零与后继 ----------
line('5. PPS 序列插件：fsLimit / typeOf / pred("0") / 零与后继的 fs');
for (const [key, obj] of Object.entries(SEQ)) {
  console.log(` ${key.padEnd(24)} fsLimit(0..3)=${J([0,1,2,3].map(a => obj.fsLimit(a)))} pred("0")=${J(obj.pred('0'))}`);
}
console.log('\n pps4 零/后继路径:');
for (const s of ['0', '0,1', '0,1,0', '0,1,2,3,0']) {
  console.log(`  ${J(s).padEnd(12)} type=${SEQ.pps4.typeOf(s)} pred=${J(SEQ.pps4.pred(s))} fs(0)=${J(SEQ.pps4.fs(0,s))} fs(1)=${J(SEQ.pps4.fs(1,s))} fs(2)=${J(SEQ.pps4.fs(2,s))}`);
}

// ---------- 6. PPM 系列实测 ----------
line('6. PPM 系列：fsLimit / typeOf / pred / fs(n)');
for (const [key, obj] of Object.entries(MAT)) {
  console.log(`\n-- ${key} name=${J(obj.name)} --`);
  console.log('  fsLimit(0..3):', [0,1,2,3].map(a => `a=${a}:${J(obj.fsLimit(a))}`).join(' | '));
  console.log('  pred("0")=', J(obj.pred('0')));
}
const matCases = ['(0)(1,1,1)', '(0)(1,1,1)(2,2,2)', '(0,0)(1,1)(2,2)', '(0)(1,1,1)(2,2,2)(3,3,3)'];
for (const s of matCases) {
  console.log(`\n-- 矩阵 ${J(s)} --`);
  for (const [key, obj] of Object.entries(MAT)) {
    const row = [];
    for (let n = 0; n <= 3; n++) { let r; try { r = obj.fs(n, s); } catch (e) { r = 'ERR ' + e.message; } row.push(`n=${n}:${J(r)}`); }
    console.log(`  ${key.padEnd(8)} type=${obj.typeOf(s)} pred=${J(obj.pred(s))}\n     ${row.join('\n     ')}`);
  }
}

// ---------- 7. 共性契约 ----------
line('7. PPS 家族：非法输入 / less 单调性');
for (const s of ['', 'abc', '1,2,3', '-1,0,2', '0,x,3']) {
  let r; try { r = `type=${SEQ.pps4.typeOf(s)} fs(1)=${J(SEQ.pps4.fs(1,s))}`; } catch (e) { r = 'ERR ' + e.message; }
  console.log(` pps4 ${J(s)}: ${r}`);
}
for (const [key, obj] of Object.entries(SEQ)) {
  const mono = [0,1,2].map(n => obj.less(obj.fs(n, '0,1,0,3'), obj.fs(n+1, '0,1,0,3')));
  console.log(` ${key.padEnd(24)} less(fs(n),fs(n+1))=${J(mono)}`);
}
