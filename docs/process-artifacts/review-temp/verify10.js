const J = (x) => JSON.stringify(x);
const line = (t) => console.log('\n=== ' + t + ' ===');
const req = (f) => require('./build/notations/' + f);
const objs = { pps2: req('pps2').pps2, pps4: req('pps4').pps4, pps4_weak: req('pps4_weak').pps4Weak };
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
  for (let pos = X + 1; pos + L <= target; pos++) { const src = a[pos - 1]; a[pos + L - 1] = (src >= X) ? src + L : src; }
  return a.slice(0, target);
}
let seed = 777;
function rnd() { seed = (seed * 1103515245 + 12345) & 0x7fffffff; return seed / 0x7fffffff; }
const samples = [];
for (let t = 0; t < 200; t++) {
  const y = 4 + Math.floor(rnd() * 11);
  const a = [0]; for (let i = 1; i < y - 1; i++) a.push(Math.floor(rnd() * 9));
  a.push(1 + Math.floor(rnd() * (y - 2))); samples.push(a);
}

for (const [key, mode] of [['pps2', 'minus1'], ['pps4', 'scanLE'], ['pps4_weak', 'scanEQ']]) {
  const o = objs[key]; const cats = {}; const examples = {};
  for (const a of samples) for (let n = 1; n <= 5; n++) {
    const ref = refPPS(n, a, mode);
    let got; try { got = parseCSV(o.fs(n, a.join(','))); } catch (e) { got = 'ERR'; }
    if (J(got) === J(ref)) continue;
    const y = a.length, X = a[y - 1], b = a[X - 1];
    let cat;
    if (got[y - 1] !== ref[y - 1]) {
      cat = (mode !== 'minus1' && b >= X - 1) ? '末项:扫描循环不进入(缺兜底)' : '末项:展开值不同';
    } else {
      let weak = false; for (let i = X; i <= y - 2; i++) if (a[i] === b) weak = true;
      cat = (weak && b >= X) ? '复制:提升点照抄(弱展开b>=X)' : '复制:其他差异';
    }
    cats[cat] = (cats[cat] || 0) + 1;
    if (!examples[cat]) examples[cat] = { a: a.join(','), n, got, ref, X, b, L: y - X };
  }
  console.log(`\n-- ${key} 不一致根因分类 --`);
  console.log(' ', J(cats));
  for (const [c, e] of Object.entries(examples)) console.log(`   ${c}: ${J(e.a)} n=${e.n} X=${e.X} b=${e.b} L=${e.L} got=${J(e.got)} ref=${J(e.ref)}`);
}

line('PPS4 定义「找不到则等同弱展开」的兜底专项');
for (const s of ['0,1,1,6,4,4', '0,1,1,7,4,4', '0,5,5,5,3', '0,1,2,3,4']) {
  const a = parseCSV(s), y = a.length, X = a[y - 1], b = a[X - 1];
  let ref; try { ref = refPPS(1, a, 'scanLE'); } catch (e) { ref = 'ERR'; }
  console.log(` ${J(s).padEnd(16)} X=${X} b=${b} 循环条件(b<=X-2)=${b <= X - 2} pps4.fs(1)=${J(objs.pps4.fs(1,s))} ref=${J(ref)}`);
}
