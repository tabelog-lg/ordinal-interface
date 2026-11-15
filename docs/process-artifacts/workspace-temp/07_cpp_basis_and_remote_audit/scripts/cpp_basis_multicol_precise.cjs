// 【重建】多列矩阵补测·最终版（逐块 + 超时回退逐条），本轮结论的来源。
//
// 原本是 `node - <<'JS'` 的内联 heredoc，从未落盘；本轮整理时按对话记录重建。
// 与 cpp_basis_multicol.cjs 的区别：块大小 12（不是 120），整块超时后**逐条回退**
// 重跑，能把「某一条输入卡死」与「整块里其余命令」分开，因此得到
// 实际比对 3920 条 / C++ 卡死 432 条 / 不一致 0 条（分块版是 3392 / 960 跳过）。
//
// 用法：node cpp_basis_multicol_precise.cjs
// 依赖：cpp_verify/bin/ppm2_precpr、ts_verify/index.cjs（均为编译产物，不随本包交付）
const { spawnSync } = require('child_process');
const { NOTATIONS } = require('/data/workspace/ts_verify/index.cjs');
const B = '/data/workspace/cpp_verify/bin/';

function run(id, cmds, tmo) {
  const r = spawnSync(B + id, [], {
    input: cmds.map(c => c + '\n').join('') + '\n',
    encoding: 'utf8', timeout: tmo, maxBuffer: 1 << 27,
  });
  if (r.error || r.status === null) return null;
  let L = r.stdout.split('\n');
  if (L[L.length - 1] === '') L.pop();
  return cmds.map((_, i) => L[i + 2] ?? '<缺>');
}
function tsOne(p, c) {
  const t = c.split('\n');
  try {
    if (t[0] === '2') return String(p.typeOf(t[1]));
    if (t[0] === '3') return String(p.pred(t[1]));
    if (t[0] === '4') return String(p.fs(Number(t[1]), t[2]));
  } catch (e) { return '<异常>'; }
  return '<?>';
}

// 2~4 行 × 2~3 列、值 0..3；末行首列非零以保证 c0 >= 1（触发 precpr2 分支）
const mats = [];
for (let R = 2; R <= 4; R++) for (let W = 2; W <= 3; W++) {
  const lim = Math.min(R * W, 4);
  for (let mask = 0; mask < Math.pow(4, lim); mask++) {
    let t = mask, vals = [];
    for (let i = 0; i < lim; i++) { vals.push(t % 4); t = Math.floor(t / 4); }
    const rows = [];
    for (let r = 0; r < R; r++) rows.push(vals.slice(r * W, (r + 1) * W));
    if (rows[R - 1][0] === 0) continue;
    mats.push(rows.map(x => '(' + x.join(',') + ')').join(''));
  }
}
const p = NOTATIONS['ppm2_precpr'];
const cmds = [];
for (const e of mats) {
  cmds.push('2\n' + e, '3\n' + e);
  if (p.typeOf(e) === '3') for (const n of [0, 1, 2, 3]) cmds.push('4\n' + n + '\n' + e);
}

let compared = 0, hung = 0, diff = 0, fallback = 0;
const samples = [];
for (let s = 0; s < cmds.length; s += 12) {
  const ch = cmds.slice(s, s + 12);
  let A = run('ppm2_precpr', ch, 3500);
  if (A === null) {
    fallback++;
    A = [];
    for (const c of ch) {
      const one = run('ppm2_precpr', [c], 1200);
      if (one === null) { A.push(null); hung++; } else A.push(one[0]);
    }
  }
  for (let i = 0; i < ch.length; i++) {
    if (A[i] === null) continue;
    compared++;
    const T = tsOne(p, ch[i]);
    if (A[i] !== T) { diff++; if (samples.length < 8) samples.push([ch[i], A[i], T]); }
  }
}
console.log(`多列矩阵 ${mats.length} 个，总命令 ${cmds.length} 条`);
console.log(`实际比对 ${compared} 条，C++ 卡死 ${hung} 条，回退块 ${fallback} 个，不一致 ${diff} 条`);
samples.forEach(([c, x, y]) =>
  console.log(`   ${c.replace(/\n/g, ' ').slice(0, 42).padEnd(42)} C++=${String(x).slice(0, 26).padEnd(26)} TS=${String(y).slice(0, 26)}`));
