const { zeroY } = require('./build/notations/zero_y');
const { bashicuMatrix: bms } = require('./build/notations/bashicu_matrix');

const line = (t) => console.log('\n=== ' + t + ' ===');
const cols = (s) => (s.match(/\([^)]*\)/g) || []);
const J = (x) => JSON.stringify(x);

line('0-Y: fsLimit');
console.log([0, 1, 2, 3, 4, 5].map(n => `a=${n}: ${zeroY.fsLimit(n)}`).join('\n'));

line('0-Y: typeOf / pred / less');
for (const s of ['0', '1', '1,1', '1,2', '1,4,6,4', '1,4,6,3,7,9,7', '2,3', '1,2,π']) {
  try {
    console.log(J(s), 'type=', zeroY.typeOf(s), 'pred=', J(zeroY.pred(s)),
      'less(s,1,2)=', zeroY.less(s, '1,2'), 'less(1,2,s)=', zeroY.less('1,2', s));
  } catch (e) { console.log(J(s), 'ERR', e.message); }
}

line('0-Y: fs(n, s) 与 Googology Wiki 实例对照');
const wiki0Y = [
  { s: '1,2', note: 'PrSS 段 ω' },
  { s: '1,3', note: '首个阶差大于 1 的情形' },
  { s: '1,2,4', note: 'ε0 段' },
  { s: '1,4,6,4', wiki3: '1,4,6,3,7,10,6,11,15,10' },
  { s: '1,4,6,3,7,9,7', wiki3: '1,4,6,3,7,9,6,11,13,10,16,18,15' },
];
for (const c of wiki0Y) {
  console.log(`\n-- ${c.s} ${c.note || ''} --`);
  for (let n = 0; n <= 5; n++) {
    let r;
    try { r = zeroY.fs(n, c.s); } catch (e) { r = 'ERR ' + e.message; }
    const mark = c.wiki3 && r === c.wiki3 ? '   <<== 与 Wiki [3] 完全一致' : '';
    console.log(`  n=${n}: ${J(r)}${mark}`);
  }
  console.log(`  less(fs(n),s) 单调性:`, [1, 2, 3].map(n => zeroY.less(zeroY.fs(n, c.s), zeroY.fs(n + 1, c.s))));
}

line('BMS: fsLimit');
console.log([0, 1, 2, 3, 4].map(n => `a=${n}: ${bms.fsLimit(n)}`).join('\n'));

line('BMS: typeOf / pred / less');
const s1 = '(0,0,0)(1,1,1)(2,2,1)(3,2,0)(0,0,0)'; // Wiki 例一：无坏根
const s2 = '(0,0,0)(1,1,1)(2,2,2)(3,3,3)(4,2,0)';   // Wiki 例二
const s3 = '(0,0,0,0)(1,1,1,1)(2,2,2,1)(3,3,1,1)(4,2,0,0)(5,1,1,1)(6,2,2,1)(7,3,1,1)'; // Wiki 例三
for (const [tag, s] of [['例一', s1], ['例二', s2], ['例三', s3], ['空', ''], ['(0)', '(0)'], ['(0)(0)', '(0)(0)']]) {
  try {
    console.log(tag, 'type=', bms.typeOf(s), 'pred=', J(bms.pred(s)), 'less(s,(0)(1))=', bms.less(s, '(0)(1)'));
  } catch (e) { console.log(tag, 'ERR', e.message); }
}

line('BMS: fs(n, 例二) 与 Wiki 展开式前缀对照');
const wiki2 = '(0,0,0)(1,1,1)(2,2,2)(3,3,3)(4,1,1)(5,2,2)(6,3,3)(7,1,1)(8,2,2)(9,3,3)';
const w2 = cols(wiki2);
for (let n = 0; n <= 5; n++) {
  let r;
  try { r = bms.fs(n, s2); } catch (e) { r = 'ERR ' + e.message; }
  const rc = cols(r);
  const ok = rc.every((c, i) => i < w2.length && c === w2[i]);
  console.log(`  n=${n} 列数=${rc.length}: ${J(r)}  前缀匹配=${ok}`);
}

line('BMS: fs(n, 例三) 与 Wiki 展开式前缀对照');
const wiki3 = '(0,0,0,0)(1,1,1,1)(2,2,2,1)(3,3,1,1)(4,2,0,0)(5,1,1,1)(6,2,2,1)(7,3,1,0)(8,4,2,1)(9,5,3,1)(10,6,2,1)(11,5,0,0)(12,4,2,1)(13,5,3,1)(14,6,2,0)(15,7,3,1)(16,8,4,1)(17,9,3,1)(18,8,0,0)(19,7,3,1)(20,8,4,1)';
const w3 = cols(wiki3);
for (let n = 0; n <= 4; n++) {
  let r;
  try { r = bms.fs(n, s3); } catch (e) { r = 'ERR ' + e.message; }
  const rc = cols(r);
  const ok = rc.every((c, i) => i < w3.length && c === w3[i]);
  const firstBad = rc.findIndex((c, i) => c !== w3[i]);
  console.log(`  n=${n} 列数=${rc.length}: ${J(r)}`);
  console.log(`        前缀匹配=${ok}${ok ? '' : ` 首个不同列=${firstBad} 实现=${rc[firstBad]} Wiki=${w3[firstBad]}`}`);
}

line('BMS: 单行 PrSS');
for (let n = 0; n <= 4; n++) {
  let r; try { r = bms.fs(n, '(0)(1)(2)(2)'); } catch (e) { r = 'ERR ' + e.message; }
  console.log(`  n=${n}: ${J(r)}`);
}

line('BMS: 多位数元素（解析健壮性）');
const multi = '(0,0,0)(10,11,12)(20,21,22)';
for (const [tag, fn] of [['typeOf', () => bms.typeOf(multi)], ['pred', () => bms.pred(multi)], ['fs(1)', () => bms.fs(1, multi)]]) {
  try { console.log(' ', tag, J(fn())); } catch (e) { console.log(' ', tag, 'ERR', e.message); }
}

line('BMS: 非标准/非法输入的静默接受');
for (const s of ['(1)(2)', '(0,1)(1,0)', '(0)(5)', '(0,0)(1,1)(9,9)', 'not-a-matrix']) {
  try { console.log(' ', J(s), 'type=', bms.typeOf(s), 'pred=', J(bms.pred(s)), 'fs(1)=', J(bms.fs(1, s))); }
  catch (e) { console.log(' ', J(s), 'ERR', e.message); }
}

line('0-Y: 非标准/非法输入的静默接受');
for (const s of ['2,3', '0,1', '1,0,2', '1,-1', '1,2,pi']) {
  try { console.log(' ', J(s), 'type=', zeroY.typeOf(s), 'pred=', J(zeroY.pred(s)), 'fs(1)=', J(zeroY.fs(1, s))); }
  catch (e) { console.log(' ', J(s), 'ERR', e.message); }
}
