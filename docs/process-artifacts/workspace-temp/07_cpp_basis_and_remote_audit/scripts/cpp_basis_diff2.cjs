// 只在「TS 判为极限」的表达式上比命令 4；并把全部差异按成因分类
const { spawnSync } = require('child_process');
const { NOTATIONS } = require('/data/workspace/ts_verify/index.cjs');
const B = '/data/workspace/cpp_verify/bin/';
function cpp(id, cmds) {
  const r = spawnSync(B + id, [], { input: cmds.map(c => c + '\n').join('') + '\n',
    encoding: 'utf8', timeout: 120000, maxBuffer: 1 << 27 });
  if (r.error) return cmds.map(() => '<err>');
  let L = r.stdout.split('\n'); if (L[L.length - 1] === '') L.pop();
  return cmds.map((_, i) => L[i + 2] ?? '<缺>');
}
function ts(p, cmds) {
  return cmds.map(c => {
    const t = c.split('\n');
    try {
      if (t[0] === '1') return String(p.fsLimit(Number(t[1])));
      if (t[0] === '2') return String(p.typeOf(t[1]));
      if (t[0] === '3') return String(p.pred(t[1]));
      if (t[0] === '4') return String(p.fs(Number(t[1]), t[2]));
      if (t[0] === '5') return p.less(t[1], t[2]) ? '2' : '1';
    } catch (e) { return '<异常>'; }
    return '<?>';
  });
}
const seqs = [];
for (let a = 0; a < 5; a++) for (let b = 0; b < 5; b++) for (let c = 0; c < 5; c++)
  for (let d = 0; d < 5; d++) for (let e = 0; e < 5; e++) seqs.push([a, b, c, d, e].join(','));
const mats = [];
for (let a = 0; a < 4; a++) for (let b = 0; b < 4; b++) for (let c = 0; c < 4; c++)
  for (let d = 0; d < 4; d++) if (a || b || c || d) mats.push(`(${a})(${b})(${c})(${d})`);

let totalLimit = 0, mismatchOnLimit = 0;
for (const [id, es] of [['pps2_precpr', seqs], ['pps4_fourth', seqs], ['ppm2_precpr', mats]]) {
  const p = NOTATIONS[id];
  // 先取 TS 的 typeOf，只保留极限(3)
  const limitEs = es.filter(e => p.typeOf(e) === '3');
  const cmds = [];
  for (const e of limitEs) for (const n of [0, 1, 2, 3]) cmds.push('4\n' + n + '\n' + e);
  // 命令 2/3/5 全量比
  for (const e of es) cmds.push('2\n' + e, '3\n' + e);
  for (let i = 0; i < 400; i++) {
    const a = es[(i * 37) % es.length], b = es[(i * 91 + 7) % es.length];
    cmds.push('5\n' + a + '\n' + b);
  }
  const A = cpp(id, cmds), T = ts(p, cmds);
  const d = cmds.map((c, i) => [c, A[i], T[i]]).filter(x => x[1] !== x[2]);
  const by = {};
  for (const [c] of d) { const k = c.split('\n')[0]; by[k] = (by[k] || 0) + 1; }
  console.log(`\n=== ${id} === TS 判为极限的表达式 ${limitEs.length}/${es.length}，对拍 ${cmds.length} 条，不一致 ${d.length} 条 ${JSON.stringify(by)}`);
  d.slice(0, 8).forEach(([c, x, y]) =>
    console.log(`   ${c.replace(/\n/g, ' ').slice(0, 36).padEnd(36)} C++=${String(x).slice(0, 26).padEnd(26)} TS=${String(y).slice(0, 26)}`));
  totalLimit += cmds.length; mismatchOnLimit += d.length;
}
console.log(`\n合计（极限表达式的 cmd4 + 全量 cmd2/3 + 400 对 cmd5）：${totalLimit} 条，不一致 ${mismatchOnLimit} 条`);
