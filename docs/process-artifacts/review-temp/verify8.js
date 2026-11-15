const J = (x) => JSON.stringify(x);
const line = (t) => console.log('\n=== ' + t + ' ===');
const { remainderRetention: R } = require('./build/notations/remainder_retention');

// Wiki 降链（逗号串 -> 空格串）
const chainCSV = [
  '1,4,5,4',
  '1,4,5,3,18,19,18',
  '1,4,5,3,18,19,17,136,137,136',
  '1,4,5,3,18,19,17,136,137,135,1350,1351,1350',
  '1,4,5,3,18,19,17,136,137,135,1350,1351,1349,16188,16189,16188',
];
const sp = (s) => s.replace(/,/g, ' ');
const chain = chainCSV.map(sp);

line('1. RRSS: fsLimit / typeOf / pred');
console.log('fsLimit(0..4):', [0,1,2,3,4].map(a => `a=${a}:${J(R.fsLimit(a))} type=${R.typeOf(R.fsLimit(a))}`).join('\n  '));
for (const s of ['0', '1', '1 1', '1 2', '1 4 5 4', '1,4,5,4', '2 3']) {
  try { console.log(` ${J(s).padEnd(14)} type=${R.typeOf(s)} pred=${J(R.pred(s))} fs(0)=${J(R.fs(0,s))}`); }
  catch (e) { console.log(` ${J(s)} ERR ${e.message}`); }
}

line('2. RRSS: Wiki 降链 5 项的 less 方向（> 应对应 less(后,前)=true）');
for (let k = 0; k < chain.length - 1; k++) {
  const a = chain[k], b = chain[k+1];
  console.log(` ${J(a)} > ${J(b)}  less(后,前)=${R.less(b,a)}  less(前,后)=${R.less(a,b)}`);
}

line('3. RRSS: 降链各项的 fs(n) 是否产生下一项');
for (let k = 0; k < chain.length - 1; k++) {
  const s = chain[k], next = chain[k+1];
  const outs = [];
  for (let n = 0; n <= 4; n++) { let r; try { r = R.fs(n, s); } catch (e) { r = 'ERR'; } outs.push(`n=${n}:${J(r)}`); }
  console.log(`\n-- ${J(s)} --`);
  console.log('   ' + outs.join('\n   '));
  const hit = outs.findIndex(o => o.includes(next));
  console.log(`   期望下一项 ${J(next)} 出现于: ${hit >= 0 ? outs[hit] : '未出现'}`);
}

line('4. RRSS: fs(n) 基本列输出（小表达式）');
for (const s of ['1 2', '1 3', '1 4', '1 4 5 4', '1 2 3', '1 5 3', '1 3 2']) {
  console.log(`\n-- ${J(s)} --`);
  for (let n = 0; n <= 5; n++) {
    let r; try { r = R.fs(n, s); } catch (e) { r = 'ERR ' + e.message; }
    console.log(`  n=${n}: ${J(r)} len=${typeof r === 'string' ? r.trim().split(/\s+/).length : '-'}`);
  }
  console.log('  less(fs(n),fs(n+1)):', [0,1,2,3].map(n => R.less(R.fs(n,s), R.fs(n+1,s))),
              ' less(fs(2),s)=', R.less(R.fs(2,s), s));
}

line('5. RRSS: 格式兼容（逗号 vs 空格）与非法输入');
for (const s of ['1,4,5,4', '1 4 5 4', '1  4  5  4', ' 1 4 5 4', '1 4 5 4 ', '1,-1,2', 'abc', '', '0']) {
  let r; try { r = `type=${R.typeOf(s)} pred=${J(R.pred(s))} fs(1)=${J(R.fs(1,s))}`; } catch (e) { r = 'ERR ' + e.message; }
  console.log(` ${J(s).padEnd(18)}: ${r}`);
}

line('6. RRSS: 逐项「先减一 / 阶商 / 父项 / 坏根」结构复算（对照源码注释）');
// 按定义复算：先减一 -> 父项(最右 <=) -> 阶商(q,r) -> 坏根=末项父项 -> 阶差
function structure(s) {
  const A = [0].concat(s.trim().split(/\s+/).map(Number)); // 1-based
  const y = A.length - 1;
  A[y] -= 1;
  const par = new Array(y+1).fill(0), Q = new Array(y+1).fill(0), Rm = new Array(y+1).fill(0);
  Q[1] = 1; Rm[1] = 0;
  for (let i = 2; i <= y; i++) {
    let p = 0;
    for (let j = 1; j < i; j++) if (A[j] <= A[i]) p = j;
    par[i] = p;
    if (p > 0) { Q[i] = Math.floor(A[i]/A[p]); Rm[i] = A[i] % A[p]; }
  }
  const bad = par[y];
  const diff = Q[y] - Q[bad];
  return { afterDec: A.slice(1), par: par.slice(1), q: Q.slice(1), r: Rm.slice(1), bad, diff, len: y };
}
for (const s of ['1 4 5 4', '1 4 5 3 18 19 18', '1 2', '1 3']) {
  console.log(` ${J(s)}: ${J(structure(s))}`);
}

line('7. RRSS: 共性契约（零/后继的 fs、pred("0")、非法串）');
for (const s of ['0', '1', '1 1', '1 2 1']) {
  console.log(` ${J(s).padEnd(10)} type=${R.typeOf(s)} pred=${J(R.pred(s))} fs(0)=${J(R.fs(0,s))} fs(1)=${J(R.fs(1,s))} fs(2)=${J(R.fs(2,s))}`);
}
