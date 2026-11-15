/**
 * 全项目体检：
 *  1) LELS 的 fsLimit(0..5) 逐项 validate
 *  2) LELS compare 的反对称性（同一对两个方向都判"小于"即矛盾）
 *  3) 30 个记号里，哪些记号的 fsLimit(0..5) 有 validate 返回 false
 *
 * 需要先把 integration/src 用 tsc 编到 CommonJS（outDir=/tmp/probeout2）。
 */
const { engine } = require('/tmp/probeout2/engine/host.js');
const { NOTATIONS } = require('/tmp/probeout2/notations/index.js');
const log = (s) => require('fs').writeSync(1, s + '\n');

log('=== 1) LELS：逐项验证 fsLimit 产出的表达式 ===');
{
  const p = NOTATIONS.lels;
  engine.load(p);
  for (let n = 0; n < 6; n++) {
    const s = p.fsLimit(n);
    log(`  fsLimit(${n}) = ${JSON.stringify(s).padEnd(20)} validate=${engine.validate(s)}  type=${engine.queryType(s)}`);
  }
}

log('\n=== 2) LELS：compare 的非对称性（同一对，两个方向都判"小于"即矛盾）===');
{
  const p = NOTATIONS.lels;
  engine.load(p);
  const xs = ['(0)', '(0)(1)', '(0,0)(0,1)', '(0,0,0)(0,0,1)', '(0,0,0,0)(0,0,0,1)'];
  for (const a of xs)
    for (const b of xs) {
      if (a === b) continue;
      const ab = engine.isLessThan(a, b);
      const ba = engine.isLessThan(b, a);
      if (ab === ba) log(`  矛盾: ${JSON.stringify(a)} vs ${JSON.stringify(b)}  a<b=${ab} b<a=${ba}`);
    }
}

log('\n=== 3) 全部 30 个记号：fsLimit(0..5) 的 validate ===');
for (const [id, p] of Object.entries(NOTATIONS)) {
  engine.load(p);
  const bad = [];
  for (let n = 0; n <= 5; n++) {
    const s = p.fsLimit(n);
    if (s === '' || s === '0') continue;
    if (!engine.validate(s)) bad.push(`${n}:${s}`);
  }
  if (bad.length) log(`  ${id.padEnd(26)} 非法 ${bad.length} 项 -> ${bad.join('  ')}`);
}
log('  （只列出有非法的记号）');
