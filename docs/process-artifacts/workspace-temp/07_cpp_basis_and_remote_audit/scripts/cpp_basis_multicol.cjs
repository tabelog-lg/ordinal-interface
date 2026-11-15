// 多列矩阵语料：让 ppm2_precpr 的 c0 >= 1 分支（precpr2）真正触发
// 分块喂命令 + 短超时，避免某条输入让 C++ 侧死循环拖垮整轮
const { spawnSync } = require('child_process');
const { NOTATIONS } = require('/data/workspace/ts_verify/index.cjs');
const B = '/data/workspace/cpp_verify/bin/';
function cppBatch(id, cmds) {
  const r = spawnSync(B + id, [], { input: cmds.map(c => c + '\n').join('') + '\n',
    encoding: 'utf8', timeout: 10000, maxBuffer: 1 << 27 });
  if (r.error || r.status === null) return null;   // 超时/崩溃
  let L = r.stdout.split('\n'); if (L[L.length - 1] === '') L.pop();
  return cmds.map((_, i) => L[i + 2] ?? '<缺>');
}
function ts(p, cmds) {
  return cmds.map(c => {
    const t = c.split('\n');
    try {
      if (t[0] === '2') return String(p.typeOf(t[1]));
      if (t[0] === '3') return String(p.pred(t[1]));
      if (t[0] === '4') return String(p.fs(Number(t[1]), t[2]));
      if (t[0] === '5') return p.less(t[1], t[2]) ? '2' : '1';
    } catch (e) { return '<异常>'; }
    return '<?>';
  });
}
const mats = [];
for (let R = 2; R <= 4; R++) for (let W = 2; W <= 3; W++) {
  const lim = Math.min(R * W, 4);
  for (let mask = 0; mask < Math.pow(4, lim); mask++) {
    let t = mask, vals = [];
    for (let i = 0; i < lim; i++) { vals.push(t % 4); t = Math.floor(t / 4); }
    const rows = [];
    for (let r = 0; r < R; r++) rows.push(vals.slice(r * W, (r + 1) * W));
    if (rows[R - 1][0] === 0) continue;
    mats.push(rows.map(row => '(' + row.join(',') + ')').join(''));
  }
}
const p = NOTATIONS['ppm2_precpr'];
const limitEs = mats.filter(e => p.typeOf(e) === '3');
const cmds = [];
for (const e of limitEs) for (const n of [0, 1, 2, 3]) cmds.push('4\n' + n + '\n' + e);
for (const e of mats) cmds.push('2\n' + e, '3\n' + e);

let diff = 0, skipped = 0, compared = 0;
const samples = [];
for (let s = 0; s < cmds.length; s += 120) {
  const chunk = cmds.slice(s, s + 120);
  const A = cppBatch('ppm2_precpr', chunk);
  if (A === null) { skipped += chunk.length; if (samples.length < 10) samples.push(["[跳过块] " + chunk[0].replace(/\n/g, " ") + "  …  " + chunk[chunk.length-1].replace(/\n/g, " "), "(超时/崩溃)", ""]); continue; }
  const T = ts(p, chunk);
  for (let i = 0; i < chunk.length; i++) {
    compared++;
    if (A[i] !== T[i]) { diff++; if (samples.length < 10) samples.push([chunk[i], A[i], T[i]]); }
  }
}
console.log(`多列矩阵 ${mats.length} 个（TS 判为极限 ${limitEs.length} 个），总命令 ${cmds.length} 条`);
console.log(`实际比对 ${compared} 条，跳过(超时/崩溃) ${skipped} 条，不一致 ${diff} 条`);
samples.forEach(([c, x, y]) =>
  console.log(`   ${c.replace(/\n/g, ' ').slice(0, 46).padEnd(46)} C++=${String(x).slice(0, 28).padEnd(28)} TS=${String(y).slice(0, 28)}`));
