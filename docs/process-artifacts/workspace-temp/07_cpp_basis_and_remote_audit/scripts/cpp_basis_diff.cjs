// 3 个 C++ 基准（放进远端 docs/restored/cpp/ 后 make 产出）↔ 远端 TS 实现 逐条对拍
const { spawnSync } = require('child_process');
const { NOTATIONS } = require('/data/workspace/ts_verify/index.cjs');
const B = '/data/workspace/cpp_verify/bin/';

function cpp(id, cmds) {
  const inp = cmds.map(c => c + '\n').join('') + '\n';
  const r = spawnSync(B + id, [], { input: inp, encoding: 'utf8', timeout: 120000, maxBuffer: 1 << 27 });
  if (r.error) return cmds.map(() => '<C++错误 ' + r.error.message + '>');
  let L = r.stdout.split('\n');
  if (L[L.length - 1] === '') L.pop();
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
    } catch (e) { return '<TS异常 ' + e.message + '>'; }
    return '<?>';
  });
}

const seqs = [];
for (let a = 0; a < 5; a++) for (let b = 0; b < 5; b++) for (let c = 0; c < 5; c++)
  for (let d = 0; d < 5; d++) for (let e = 0; e < 5; e++) seqs.push([a, b, c, d, e].join(','));
const mats = [];
for (let a = 0; a < 4; a++) for (let b = 0; b < 4; b++) for (let c = 0; c < 4; c++)
  for (let d = 0; d < 4; d++) if (a || b || c || d) mats.push(`(${a})(${b})(${c})(${d})`);

let grand = 0;
for (const [id, es] of [['pps2_precpr', seqs], ['pps4_fourth', seqs], ['ppm2_precpr', mats]]) {
  const p = NOTATIONS[id];
  const cmds = [];
  for (let n = 0; n < 5; n++) cmds.push('1\n' + n);
  for (const e of es) {
    cmds.push('2\n' + e, '3\n' + e);
    for (const n of [0, 1, 2, 3]) cmds.push('4\n' + n + '\n' + e);
  }
  const a = cpp(id, cmds), b = ts(p, cmds);
  const d = cmds.map((c, i) => [c, a[i], b[i]]).filter(x => x[1] !== x[2]);
  // 按命令号分类
  const by = {};
  for (const [c, x, y] of d) { const k = c.split('\n')[0]; by[k] = (by[k] || 0) + 1; }
  console.log(`\n=== ${id} === ${cmds.length} 条，不一致 ${d.length} 条 ${JSON.stringify(by)}`);
  // 每类最多 4 个样本
  const seen = {};
  for (const [c, x, y] of d) {
    const k = c.split('\n')[0];
    if ((seen[k] = (seen[k] || 0) + 1) <= 4)
      console.log(`   cmd${k} ${c.replace(/\n/g, ' ').slice(0, 34).padEnd(34)} C++=${String(x).slice(0, 30).padEnd(30)} TS=${String(y).slice(0, 30)}`);
  }
  grand += d.length;
}
console.log('\n合计不一致', grand);
