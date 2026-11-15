/**
 * 手工复现 EngineHost.validateUncached 的逼近链，用来定位
 * 「validate("(0,0,0)(0,0,1)") 为什么返回 false」。
 *
 * 需要先把 integration/src 用 tsc 编到 CommonJS（outDir=/tmp/probeout2）：
 *   node /usr/local/lib/node_modules/typescript/bin/tsc -p tsconfig.probe2.json
 * 然后：node lels_validate_trace.js
 */
const { engine } = require('/tmp/probeout2/engine/host.js');
const { NOTATIONS } = require('/tmp/probeout2/notations/index.js');
const log = (s) => require('fs').writeSync(1, s + '\n');

const p = NOTATIONS.lels;
engine.load(p);
const t = '(0,0,0)(0,0,1)';
log('target = ' + t);

let cursor = 'Limit', ti = 0, steps = 0;
for (;;) {
  if (++steps > 25) { log('  ...(超过25步)'); break; }
  log('[' + steps + '] cursor=' + JSON.stringify(cursor) + ' idx=' + ti);
  const ty = engine.queryType(cursor);
  log('    type=' + ty);
  const cand = engine.getFSTerm(ti, cursor);
  log('    cand=' + JSON.stringify(cand));
  if (t === cand) { log('  >>> 命中 -> true'); break; }
  const lt = engine.isLessThan(t, cand);
  log('    target<cand = ' + lt);
  if (lt) { cursor = cand; ti = 0; continue; }
  if (t.length < cand.length) { log('  >>> 越过 -> false'); break; }
  ti++;
}
