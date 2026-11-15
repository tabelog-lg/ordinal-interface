const { lprss } = require('./build/notations/lprss');
const { kpHydra } = require('./build/notations/kp_hydra');
const { pssHydra } = require('./build/notations/pss_hydra');
const line = (t) => console.log('\n=== ' + t + ' ===');
const J = (x) => JSON.stringify(x);

// 括号串 -> 1-based PrSS 序列（每个 '(' 进入时的嵌套深度）
function hydraToSeq(s) {
  const out = []; let d = 0;
  for (const c of s) { if (c === '(') { d++; out.push(d); } else if (c === ')') d--; }
  return out;
}
// 1-based PrSS 序列 -> 括号串
function seqToHydra(a) {
  let out = '', d = 0;
  for (const v of a) {
    while (d >= v) { out += ')'; d--; }
    out += '('; d = v;
  }
  while (d > 0) { out += ')'; d--; }
  return out;
}

line('LPrSS: fsLimit / typeOf / pred');
console.log('fsLimit(0..5):', [0,1,2,3,4,5].map(n => `a=${n}:${lprss.fsLimit(n)}`).join(' | '));
for (const s of ['0','1','1,1','1,2','1,3','1,4,6,6','1,7,3,9','1,10','1,2,pi','3,1,8,4']) {
  try { console.log(J(s), 'type=', lprss.typeOf(s), 'pred=', J(lprss.pred(s))); }
  catch (e) { console.log(J(s), 'ERR', e.message); }
}

line('LPrSS: fs(n,s) 与 Wiki/英文站实例');
const lprssCases = [
  { s:'1,2',              note:'PrSS 段 ω' },
  { s:'1,3',              note:'ε0（Wiki: 1,3 展开 1,2,3,4,5,…）' },
  { s:'1,3,3',            note:'英文站 (0,2,2)+1 → (1,3,2,4,3,5,4,6,…)' },
  { s:'1,3,4',            note:'英文站 (0,2,3)+1 → (1,3,3,3,3,…)' },
  { s:'1,3,5',            note:'英文站 (0,2,4)+1 → (1,3,4,5,6,…)' },
  { s:'1,4,6,6',          note:'中文 Wiki 实例 → (1,4,6,5,7,6,8,7,9,…)' },
  { s:'1,7,3,9',          note:'合法式例子' },
];
for (const c of lprssCases) {
  console.log(`\n-- ${c.s}  ${c.note} --`);
  for (let n = 0; n <= 5; n++) {
    let r; try { r = lprss.fs(n, c.s); } catch (e) { r = 'ERR ' + e.message; }
    console.log(`  n=${n}: ${J(r)}  len=${typeof r==='string'?r.split(',').length:'-'}`);
  }
  console.log('  less(fs(n),fs(n+1)):', [0,1,2,3].map(n => lprss.less(lprss.fs(n,c.s), lprss.fs(n+1,c.s))),
              ' less(fs(2),s)=', lprss.less(lprss.fs(2,c.s), c.s));
}

line('KP Hydra: fsLimit / typeOf / pred');
console.log('fsLimit(0..5):', [0,1,2,3,4,5].map(n => `a=${n}:${J(kpHydra.fsLimit(n))}→seq ${J(hydraToSeq(kpHydra.fsLimit(n)))}`).join('\n  '));
for (const s of ['0','()','(())','((()))','(()())','(((())))(()()())','((()))(())']) {
  try { console.log(J(s), 'seq=', J(hydraToSeq(s)), 'type=', kpHydra.typeOf(s), 'pred=', J(kpHydra.pred(s))); }
  catch (e) { console.log(J(s), 'ERR', e.message); }
}

line('KP Hydra: fs(n,s) 与 PrSS 等价对照');
const kpCases = ['()','(())','((()))','(()())','(((())))','((()()))','((()))(())','(((())))(()()())'];
for (const s of kpCases) {
  console.log(`\n-- ${J(s)} seq=${J(hydraToSeq(s))} --`);
  for (let n = 0; n <= 4; n++) {
    let r; try { r = kpHydra.fs(n, s); } catch (e) { r = 'ERR ' + e.message; }
    console.log(`  n=${n}: ${J(r)} seq=${J(hydraToSeq(r))}`);
  }
}

line('PSS Hydra: fsLimit / typeOf / pred');
console.log('fsLimit(0..4):', [0,1,2,3,4].map(n => `a=${n}:${J(pssHydra.fsLimit(n))}`).join(' | '));
for (const s of ['0','0()','0(1())','0(1(2()))','0(1(2(3())))','0(1()2())','0(0())','0(2())']) {
  try { console.log(J(s), 'type=', pssHydra.typeOf(s), 'pred=', J(pssHydra.pred(s))); }
  catch (e) { console.log(J(s), 'ERR', e.message); }
}

line('PSS Hydra: fs(n,s)');
for (const s of ['0()','0(1())','0(1(2()))','0(1(2(3())))','0(0())','0(2())','0(1()2())']) {
  console.log(`\n-- ${J(s)} --`);
  for (let n = 0; n <= 4; n++) {
    let r; try { r = pssHydra.fs(n, s); } catch (e) { r = 'ERR ' + e.message; }
    console.log(`  n=${n}: ${J(r)}  len=${typeof r==='string'?r.length:'-'}`);
  }
  try { console.log('  less(fs(n),fs(n+1)):', [0,1,2].map(n => pssHydra.less(pssHydra.fs(n,s), pssHydra.fs(n+1,s))),
              ' less(fs(2),s)=', pssHydra.less(pssHydra.fs(2,s), s)); }
  catch (e) { console.log('  less ERR', e.message); }
}

line('三记号: 非法输入鲁棒性');
for (const [name, obj, inputs] of [
  ['LPrSS', lprss, ['', 'abc', '1,-1', '1,2,', '0', '1', '2,3']],
  ['KP Hydra', kpHydra, ['', 'abc', '(()', '())', '0', '()', '))((']],
  ['PSS Hydra', pssHydra, ['', 'abc', '0(', '0()', '0', '0(1()', '1(2())']],
]) {
  for (const s of inputs) {
    let r;
    try { r = `type=${obj.typeOf(s)} pred=${J(obj.pred(s))} fs(1)=${J(obj.fs(1,s))}`; }
    catch (e) { r = 'ERR ' + e.message; }
    console.log(`  ${name} ${J(s)}: ${r}`);
  }
}
