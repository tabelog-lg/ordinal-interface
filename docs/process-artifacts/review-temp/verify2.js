const { zeroY } = require('./build/notations/zero_y');
const { bashicuMatrix: bms } = require('./build/notations/bashicu_matrix');
const line = (t) => console.log('\n=== ' + t + ' ===');
const cols = (s) => (s.match(/\([^)]*\)/g) || []);
const J = (x) => JSON.stringify(x);

line('0-Y: wiki 两例的长度/截断偏差量化');
for (const c of [
  { s: '1,4,6,4', r: 1, l: 3, wiki3: '1,4,6,3,7,10,6,11,15,10' },
  { s: '1,4,6,3,7,9,7', r: 4, l: 3, wiki3: '1,4,6,3,7,9,6,11,13,10,16,18,15' },
]) {
  console.log(`\n-- ${c.s}: 好部 r=${c.r}, 坏部 l=${c.l}, Wiki [3] 长度=${cols(c.wiki3).length || c.wiki3.split(',').length} --`);
  for (let n = 0; n <= 4; n++) {
    const out = zeroY.fs(n, c.s);
    const len = out.split(',').length;
    const defLen = c.r + c.l * n; // 定义 S[n] = G + n 个坏部块
    const isPrefix = c.wiki3.startsWith(out) || out.startsWith(c.wiki3);
    console.log(`  n=${n}: 实现长度=${len}, 定义 S[n] 长度=${defLen}, 差=${len - defLen}, 与 Wiki[3] 互为前缀=${isPrefix}, less(fs,s)=${zeroY.less(out, c.s)}`);
  }
}

line('0-Y: 顶层基本列与结构一致性');
for (const s of ['1,2', '1,3', '1,5', '1,2,4', '1,4,6,4', '1,4,6,3,7,9,7']) {
  const row = [];
  for (let n = 0; n <= 4; n++) {
    try { row.push(`n=${n}:${J(zeroY.fs(n, s))}`); } catch (e) { row.push(`n=${n}:ERR ${e.message}`); }
  }
  console.log(`${s}  ->  ${row.join(' | ')}`);
}

line('0-Y: 深层山脉图 / 后继表达式 / 非法输入');
for (const [tag, s, n] of [
  ['后继 1,1', '1,1', 2],
  ['(1,5) 四行山脉图', '1,5', 3],
  ['(1,4,7,10,7)', '1,4,7,10,7', 3],
  ['长式', '1,4,7,10,7,9,4,7,9,13,17,21,17,19,5', 2],
  ['空', '0', 2],
]) {
  try { console.log(` ${tag}: fs(${n})=${J(zeroY.fs(n, s))} type=${zeroY.typeOf(s)}`); }
  catch (e) { console.log(` ${tag}: ERR ${e.message}`); }
}

line('BMS: 无坏根（后继）表达式调用 fs');
const s1 = '(0,0,0)(1,1,1)(2,2,1)(3,2,0)(0,0,0)';
for (let n = 0; n <= 2; n++) {
  try { console.log(` n=${n}: ${J(bms.fs(n, s1))}`); } catch (e) { console.log(` n=${n}: ERR ${e.message}`); }
}

line('BMS: 两列极限基本列项 / y-- 收缩');
for (const s of ['(0)(1)', '(0,0)(1,1)', '(0,0,0)(1,1,1)']) {
  for (let n = 0; n <= 2; n++) {
    try { console.log(` ${s} n=${n}: ${J(bms.fs(n, s))}`); } catch (e) { console.log(` ${s} n=${n}: ERR ${e.message}`); }
  }
}

line('BMS: 例二块数偏差量化');
const s2 = '(0,0,0)(1,1,1)(2,2,2)(3,3,3)(4,2,0)';
const G2 = 1, L2 = 3;
for (let n = 0; n <= 4; n++) {
  const out = bms.fs(n, s2);
  const c = cols(out).length;
  console.log(` n=${n}: 实现列数=${c}, 实现 B 块数=${(c - G2) / L2}, 定义 S[n] 应为 n 块（列数=${G2 + L2 * n}）`);
}

line('BMS: 例三块数偏差量化（Wiki 展开式给出前 21 列 = 3 块）');
const s3 = '(0,0,0,0)(1,1,1,1)(2,2,2,1)(3,3,1,1)(4,2,0,0)(5,1,1,1)(6,2,2,1)(7,3,1,1)';
const G3 = 0, L3 = 7;
for (let n = 0; n <= 3; n++) {
  const c = cols(bms.fs(n, s3)).length;
  console.log(` n=${n}: 实现列数=${c}, 实现 B 块数=${(c - G3) / L3}, 定义 S[n] 块数=${n}`);
}

line('BMS: 基本列单调性 / less');
for (const s of [s2, s3]) {
  console.log(' ', [0, 1, 2].map(n => bms.less(bms.fs(n, s), bms.fs(n + 1, s))), 'less(fs(2),s)=', bms.less(bms.fs(2, s), s));
}

line('BMS: 第 2 列含两位数时的推断列数');
for (const s of ['(0,0,0)(1,1,1)(2,2,2)', '(0,0,0)(10,11,12)(20,21,22)', '(0,0)(10,10)(20,20)']) {
  try {
    console.log(' ', J(s), 'pred=', J(bms.pred(s)), 'pred列数=', cols(bms.pred(s)).length,
      'fs(1)=', J(bms.fs(1, s)), 'fs(1)列数=', cols(bms.fs(1, s)).length);
  } catch (e) { console.log(' ', J(s), 'ERR', e.message); }
}
