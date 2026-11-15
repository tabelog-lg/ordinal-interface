/**
 * 记号插件回归测试：固化 2026-11-07 的实现修正。
 *
 * 分两类断言：
 *   A. 修正项 —— fsLimit 0-based / 两位数解析 / 零与后继的协议短路 / 死循环护栏 /
 *      零表达式 typeOf / 9·99 解析步进；
 *   B. 契约锁定 —— 展开规则与 fs(n) 的块数偏移**保持不变**，防止修正输入层时
 *      误伤数学语义或与序数尺 / 展开树组合出问题（见 docs/IMPLEMENTATION-NOTES.md）。
 *
 * 跑法：npm run verify:notations
 */

import { NOTATIONS as P } from '../src/notations/index';
import { engine, EngineHost } from '../src/engine/host';
import { TreeEngine } from '../src/core/tree';

let pass = 0;
let fail = 0;
function eq(label, actual, expected) {
  const ok = actual === expected;
  ok ? pass++ : fail++;
  console.log(`${ok ? '  ok  ' : ' FAIL '} ${label.padEnd(62)} ${JSON.stringify(actual)}${ok ? '' : ' ≠ ' + JSON.stringify(expected)}`);
}
function ok(label, cond, detail = '') {
  cond ? pass++ : fail++;
  console.log(`${cond ? '  ok  ' : ' FAIL '} ${label.padEnd(62)} ${detail}`);
}
function section(name) {
  console.log('\n── ' + name + ' ' + '─'.repeat(Math.max(0, 46 - name.length)));
}

// ════════════════════════════════════════════════
section('A1. fsLimit 统一为 0-based（第 0 项必须是极限表达式）');
eq('zero_y            fsLimit(0)', P.zero_y.fsLimit(0), '1,2');
eq('zero_y            fsLimit(1)', P.zero_y.fsLimit(1), '1,3');
eq('coprime           fsLimit(0)', P.coprime.fsLimit(0), '1,2');
eq('residue_class     fsLimit(0)', P.residue_class.fsLimit(0), '1,2');
eq('simplified_minus2y fsLimit(0)', P.simplified_minus2y.fsLimit(0), '1,2');
eq('lprss             fsLimit(0)', P.lprss.fsLimit(0), '1,2');
eq('bashicu_matrix    fsLimit(0)', P.bashicu_matrix.fsLimit(0), '(0)(1)');
eq('bashicu_matrix    fsLimit(1)', P.bashicu_matrix.fsLimit(1), '(0,0)(1,1)');
eq('parented_bms      fsLimit(0)', P.parented_bms.fsLimit(0), '(0)(1)');
eq('ppm00t            fsLimit(0)', P.ppm00t.fsLimit(0), '(0)(0)(2)');
eq('kp_hydra          fsLimit(0)', P.kp_hydra.fsLimit(0), '(())');
eq('pss_hydra         fsLimit(0)', P.pss_hydra.fsLimit(0), '0(1())');
eq('pps4              fsLimit(0)', P.pps4.fsLimit(0), '0,1');
eq('stos              fsLimit(0)', P.stos.fsLimit(0), '1,w');
eq('remainder_retention fsLimit(0)', P.remainder_retention.fsLimit(0), '1 2');

const limitIds = Object.keys(P).filter((id) => id !== 'lels');
ok('除 LELS 外，fsLimit(0) 全部被判为极限序数',
  limitIds.every((id) => P[id].typeOf(P[id].fsLimit(0)) === '3'),
  `检查 ${limitIds.length} 个记号`);

// ════════════════════════════════════════════════
section('A2. 两位数解析（txma 按实际元素个数推断列数）');
const two = '(0,0)(10,11,12)';
eq('bashicu_matrix  typeOf 两位数值', P.bashicu_matrix.typeOf(two), '3');
eq('bashicu_matrix  pred 两位数值', P.bashicu_matrix.pred(two), '(0,0,0)');
eq('parented_bms    pred 两位数值', P.parented_bms.pred(two), '(0,0,0)');
eq('报告 §2.8 三行用例（原版错给 5 列）',
  P.bashicu_matrix.pred('(0,0,0)(10,11,12)(20,21,22)'), '(0,0,0)(10,11,12)');
eq('单位数输入行为不变', P.bashicu_matrix.pred('(0,0)(1,1)'), '(0,0)');
eq('空矩阵 pred 按协议返回 "0"', P.bashicu_matrix.pred(''), '0');

// ════════════════════════════════════════════════
section('A3. 零表达式 typeOf / pred（ONP2 协议）');
for (const id of ['zero_y', 'coprime', 'residue_class', 'lprss', 'kp_hydra',
  'pss_hydra', 'bashicu_matrix', 'ppm', 'pps2', 'remainder_retention', 'stos', 'mfss']) {
  eq(`typeOf("0") [${id}]`, P[id].typeOf('0'), '1');
}
for (const id of ['zero_y', 'lprss', 'kp_hydra', 'pss_hydra', 'bashicu_matrix',
  'ppm', 'pps2', 'coprime', 'residue_class', 'remainder_retention']) {
  eq(`pred("0") [${id}]`, P[id].pred('0'), '0');
}
eq('lprss     pred("")', P.lprss.pred(''), '0');
eq('kp_hydra  pred("")', P.kp_hydra.pred(''), '0');
eq('pss_hydra pred("")', P.pss_hydra.pred(''), '0');

// ════════════════════════════════════════════════
section('A4. 零 / 后继的 fs 短路（不产生负数、空串、不平衡括号）');
eq('RCS         fs(1,"0")  不再产生负数', P.residue_class.fs(1, '0'), '0');
eq('RCS         fs(2,"0")', P.residue_class.fs(2, '0'), '0');
eq('CpS         fs(1,"0")', P.coprime.fs(1, '0'), '0');
eq('KP Hydra    fs(0,"()") 不再输出 ")"', P.kp_hydra.fs(0, '()'), '()');
eq('KP Hydra    fs(1,"()")', P.kp_hydra.fs(1, '()'), '()');
eq('PSS Hydra   fs(1,"0()")', P.pss_hydra.fs(1, '0()'), '0()');
eq('bashicu_matrix fs(1,"(0)(0)") 无坏根不复制', P.bashicu_matrix.fs(1, '(0)(0)'), '(0)(0)');
ok('后继表达式 fs 不再输出以 ")" 开头的非法串',
  !P.kp_hydra.fs(1, '()').startsWith(')'));

// ════════════════════════════════════════════════
section('A5. 死循环 / 栈溢出护栏（全部要求同步返回）');
const hangCases = [
  ['coprime', '0,2,4'], ['coprime', '2,4,8'], ['coprime', '0,2'], ['coprime', '0,2,6'],
  ['residue_class', '0,2,4'], ['residue_class', '2,4,8'],
  ['lels', '(0)'], ['lels', '(0)(0)'], ['lels', '(0,0)(0,0)'], ['lels', ''], ['lels', 'abc'],
  ['zero_y', '1,-1'], ['zero_y', '1,2,π'],
  ['kp_hydra', '()'], ['kp_hydra', '0'],
  ['pss_hydra', '0()'], ['pss_hydra', '0'],
];
for (const [id, s] of hangCases) {
  let v;
  try { v = P[id].fs(1, s); } catch (e) { v = 'ERR ' + String(e.message || e).slice(0, 60); }
  ok(`fs(1, ${JSON.stringify(s)}) [${id}] 返回字符串`, typeof v === 'string' && !v.startsWith('ERR'), JSON.stringify(v).slice(0, 42));
}

// ════════════════════════════════════════════════
section('A6. bias=1 的 9 / 99 解析步进（上游 commit 72d5154 的修复）');
ok('pps4 fs(1,"9,1") 不再把后续元素吞掉', P.pps4.fs(1, '9,1').startsWith('9'), P.pps4.fs(1, '9,1'));
ok('mfss fs(1,"9,1,2")', P.mfss.fs(1, '9,1,2').startsWith('9'), P.mfss.fs(1, '9,1,2'));

// ════════════════════════════════════════════════
section('A7. PPS4 版本归位（2026-11-15 第三批 precpr 批次）');
// 2026-11-08 曾把 11/7 的宽扫描版扶正为 pps4，那是错的：11/15 的
// Parented Predecessor Sequence 4.exe.c 回到了 11/1 原版（下界 a[p]-1）。
// 宽扫描版现在作为独立记号 pps4_v2 并存，不再冒充 pps4。
ok('注册表共 34 个记号', Object.keys(P).length === 34, String(Object.keys(P).length));
ok('pps4_v2 作为独立记号注册', 'pps4_v2' in P);
eq('pps4 的 name 无 (v2) 后缀', P.pps4.name, 'Parented Predecessor Sequence 4');
eq('pps4 用原版规则（下界 a[p]-1）', P.pps4.fs(1, '0,1'), '0,1');
eq('pps4_v2 用宽扫描规则', P.pps4_v2.fs(1, '0,1'), '0,0');

// ════════════════════════════════════════════════
section('B. 契约锁定：展开规则与 fs(n) 块数偏移保持不变');
// 0-Y：Wiki 基准 (1,4,6,4) 的展开序列
eq('0-Y (1,4,6,4) fs(3) = Wiki 展开前缀',
  P.zero_y.fs(3, '1,4,6,4'), '1,4,6,3,7,10,6,11,15,10,16,21');
// LPrSS：Wiki (1,4,6,6)
eq('LPrSS (1,4,6,6) fs(3)', P.lprss.fs(3, '1,4,6,6'), '1,4,6,5,7,6,8,7,9');
// 以下期望值全部取自**修正前的原版实测**，用来锁定「展开规则一字未动」。
// 详见 docs/IMPLEMENTATION-NOTES.md §2：块数偏移是复原 exe 口径，不是 bug。
eq('0-Y (1,4,6,4) fs(3) = Wiki 展开前缀',
  P.zero_y.fs(3, '1,4,6,4'), '1,4,6,3,7,10,6,11,15,10,16,21');
eq('LPrSS (1,4,6,6) fs(3)', P.lprss.fs(3, '1,4,6,6'), '1,4,6,5,7,6,8,7,9');
eq('BMS 4 行含两位数的二次展开',
  P.bashicu_matrix.fs(2, '(0,0,0,0)(1,1,1,1)(2,2,2,1)(3,3,1,1)(4,2,0,0)(5,1,1,1)(6,2,2,1)'),
  '(0,0,0,0)(1,1,1,1)(2,2,2,1)(3,3,1,1)(4,2,0,0)(5,1,1,1)(6,2,2,0)(7,3,3,1)(8,4,4,1)(9,5,3,1)(10,4,0,0)(11,3,3,1)(12,4,4,0)(13,5,5,1)(14,6,6,1)(15,7,5,1)(16,6,0,0)(17,5,5,1)');
eq('BMS       fs(1,"(0)(1)")', P.bashicu_matrix.fs(1, '(0)(1)'), '(0)(0)');
eq('KP Hydra  fs(1,"(())")', P.kp_hydra.fs(1, '(())'), '()()');
eq('PSS Hydra fs(1,"0(1())")', P.pss_hydra.fs(1, '0(1())'), '0(0())');
eq('pps2      fs(1,"0,1")', P.pps2.fs(1, '0,1'), '0,0');
// 2026-11-15：pps4 归位到 11/1 原版；宽扫描版改由独立记号 pps4_v2 承载。
// 下列两组期望值都固化在此，防止今后又把两版弄混。
eq('pps4      fs(1,"0,1")  = 11/1 原版', P.pps4.fs(1, '0,1'), '0,1');
eq('pps4      fs(2,"0,1")', P.pps4.fs(2, '0,1'), '0,1,1');
eq('pps4      fs(1,"0,1,2")', P.pps4.fs(1, '0,1,2'), '0,1,2');
eq('pps4      fs(1,"0,1,2,3,4,5")', P.pps4.fs(1, '0,1,2,3,4,5'), '0,1,2,3,4,5');
eq('pps4      fs(1,"2,1")', P.pps4.fs(1, '2,1'), '2,1');
eq('pps4_v2   fs(1,"0,1")  = 11/7 宽扫描', P.pps4_v2.fs(1, '0,1'), '0,0');
eq('pps4_v2   fs(2,"0,1")', P.pps4_v2.fs(2, '0,1'), '0,0,0');
eq('pps4_v2   fs(1,"0,1,2")', P.pps4_v2.fs(1, '0,1,2'), '0,1,1');
eq('pps4_v2   fs(1,"0,1,2,3,4,5")', P.pps4_v2.fs(1, '0,1,2,3,4,5'), '0,1,2,3,4,4');
eq('pps4_v2   fs(1,"2,1")', P.pps4_v2.fs(1, '2,1'), '2,2');
eq('coprime   fs(1,"1,3,5,7")', P.coprime.fs(1, '1,3,5,7'), '1,3,5,6');
eq('residue_class fs(1,"1,3,5,7,9")', P.residue_class.fs(1, '1,3,5,7,9'), '1,3,5,7,8,9,11,13,15');
eq('LELS      fs(1,"(0,0)(0,1)") 按原作者源码复原', P.lels.fs(1, '(0,0)(0,1)'), '(0)(1)');

// ════════════════════════════════════════════════
section('C. 宿主组合：序数尺 firstExceeding 在 34 个记号上不抛错');
let rulerBad = [];
for (const [id, p] of Object.entries(P)) {
  try {
    engine.load(p);
    const fe = engine.firstExceeding('0', 'Limit');
    if (!fe.expr || typeof fe.expr !== 'string') rulerBad.push(id);
  } catch (e) { rulerBad.push(`${id}:${String(e.message || e).slice(0, 30)}`); }
}
ok('34 个记号 firstExceeding("0","Limit") 全部可用', rulerBad.length === 0, rulerBad.join(','));


// ════════════════════════════════════════════════
section('D. 性能优化回归：输出逐字不变（2026-11-08）');

// D1. 全量输出快照：30 个记号 × fsLimit(0..7) × (typeOf / pred / fs(0..3)) +
//     64 组 less 交叉比较，FNV-1a 哈希。常量取自**优化前**的远端 main。
//     若今后有意调整任何记号的输出，需要同步更新这个常量并说明理由。
function snapshotHash() {
  let h = 2166136261 >>> 0;
  const feed = (v) => {
    const s = String(v);
    for (let i = 0; i < s.length; i++) {
      h ^= s.charCodeAt(i);
      h = Math.imul(h, 16777619) >>> 0;
    }
    h ^= 0x0a;
    h = Math.imul(h, 16777619) >>> 0;
  };
  for (const [id, p] of Object.entries(P)) {
    feed(id);
    const base = [];
    for (let i = 0; i < 8; i++) base.push(p.fsLimit(i));
    for (const s of base) {
      feed(s);
      try { feed(p.typeOf(s)); } catch (e) { feed('ERR:' + e.message); }
      try { feed(p.pred(s)); } catch (e) { feed('ERR:' + e.message); }
      for (let n = 0; n < 4; n++) {
        try { feed(p.fs(n, s)); } catch (e) { feed('ERR:' + e.message); }
      }
    }
    for (const a of base) for (const b of base) {
      try { feed(p.less(a, b) ? 1 : 0); } catch (e) { feed('ERR:' + e.message); }
    }
  }
  return h >>> 0;
}
eq('34 记号全量输出快照 FNV-1a', String(snapshotHash()), '1844714721');

// D2. txma 线性快路径的畸形串回退：嵌套 / 未闭合 / 非数字 / 尾部多余 / 两位数。
//     期望值全部取自优化前远端 main 的实测输出。
const EDGE = [["bashicu_matrix","(0)(1)x","3","(0)","(0)(0)"],["bashicu_matrix","((0))(1)","3","(0,0)(0,0)","(0,0)(0,0)(0,0)"],["bashicu_matrix","(0)(1","2","(0)","(0)(1"],["bashicu_matrix","(a)(1)","3","(0)","(0)(0)"],["bashicu_matrix","(0)(1) ","3","(0)","(0)(0)"],["bashicu_matrix","(0,0,0)(10,11,12)(20,21,22)","3","(0,0,0)(10,11,12)","(0,0,0)(10,11,12)(20,21,21)"],["bashicu_matrix","(0)(1)(2)(3)","3","(0)(1)(2)","(0)(1)(2)(2)"],["bashicu_matrix","()","1","0","()"],["bashicu_matrix","(0)","2","0","(0)"],["bashicu_matrix","(0,0)(1,1)(2,2)","3","(0,0)(1,1)","(0,0)(1,1)(2,1)"],["bms_row_extend","(0)(1)x","3","(0)","(0)(0)"],["bms_row_extend","((0))(1)","3","(0)(0)","(0)(0)(0)"],["bms_row_extend","(0)(1","2","(0)","(0)(1"],["bms_row_extend","(a)(1)","3","(0)","(0)(0)"],["bms_row_extend","(0)(1) ","3","(0)","(0)(0)"],["bms_row_extend","(0,0,0)(10,11,12)(20,21,22)","3","(0)(10,11,12)","(0)(10,11,12)(20,21,21)"],["bms_row_extend","(0)(1)(2)(3)","3","(0)(1)(2)","(0)(1)(2)(2)"],["bms_row_extend","()","1","0","()"],["bms_row_extend","(0)","2","0","(0)"],["bms_row_extend","(0,0)(1,1)(2,2)","3","(0)(1,1)","(0)(1,1)(2,1)"],["lels","(0)(1)x","3","(0)","(0)(0)"],["lels","((0))(1)","3","(0)(0)","(0)(0)(0)"],["lels","(0)(1","2","(0)","(0)(1"],["lels","(a)(1)","3","(0)","(0)(0)"],["lels","(0)(1) ","3","(0)","(0)(0)"],["lels","(0,0,0)(10,11,12)(20,21,22)","3","(0,0,0)(10,11,12)","(0,0,0)(10,11,12)(19,21,22)(10,11,34)"],["lels","(0)(1)(2)(3)","3","(0)(1)(2)","(0)(1)(2)(2)"],["lels","()","1","0","()"],["lels","(0)","2","0","(0)"],["lels","(0,0)(1,1)(2,2)","3","(0,0)(1,1)","(0,0)(1,1)(1,2)"],["ppm00t","(0)(1)x","3","(0)","(0)(0)"],["ppm00t","((0))(1)","3","(0,0)(0,0)","(0)(0)(0)(0)"],["ppm00t","(0)(1","2","(0)","(0)(1"],["ppm00t","(a)(1)","3","(0)","(0)(0)"],["ppm00t","(0)(1) ","3","(0)","(0)(0)"],["ppm00t","(0,0,0)(10,11,12)(20,21,22)","3","(0,0,0)(10,11,12)",""],["ppm00t","(0)(1)(2)(3)","3","(0)(1)(2)","(0)(1)(2)(2)"],["ppm00t","()","1","0","()"],["ppm00t","(0)","2","0","(0)"],["ppm00t","(0,0)(1,1)(2,2)","3","(0,0)(1,1)","(0,0)(1,1)(2,1)"]];
const edgeActual = EDGE.map(([id, s]) => {
  const p = P[id];
  const g = (fn) => { try { return fn(); } catch (e) { return 'ERR:' + e.message; } };
  return [id, s, g(() => p.typeOf(s)), g(() => p.pred(s)), g(() => p.fs(1, s))];
});
const edgeDiff = edgeActual.filter((r, i) => JSON.stringify(r) !== JSON.stringify(EDGE[i]));
ok('矩阵快路径 / 回退：40 条畸形串输出逐字一致', edgeDiff.length === 0,
  edgeDiff.length ? JSON.stringify(edgeDiff.slice(0, 2)) : '40 条全一致');

// D3. 展开树连续展开护栏：4 个 PPS4 弱化变体原本会无限插节点直到 OOM，
//     现在必须同步返回、行数有界；正常记号的展开结果一字不变。
let guardBad = [];
for (const id of ['pps4_weak', 'pps4_second', 'pps4_third', 'pps4_extremely_weak']) {
  try {
    const h = new EngineHost();
    h.load(P[id]);
    const t = new TreeEngine(h);
    t.init();
    const clicked = t.click(10, 43, true);
    let n = 0;
    for (const _ of t.visibleRows(1e9, 43)) n++;
    if (!clicked || n <= 2 || n > 10_005) guardBad.push(`${id}:rows=${n}`);
  } catch (e) { guardBad.push(`${id}:${String(e.message).slice(0, 30)}`); }
}
ok('4 个 PPS4 弱化变体连续展开不再 OOM 且行数有界', guardBad.length === 0, guardBad.join(','));

const NORMAL_ROWS = [
  ['bashicu_matrix', 214], ['pps2', 130], ['zero_y', 214],
  ['ppm00t', 3073], ['stos', 81],
];
let normalBad = [];
for (const [id, expected] of NORMAL_ROWS) {
  const h = new EngineHost();
  h.load(P[id]);
  const t = new TreeEngine(h);
  t.init();
  for (let i = 0; i < 8; i++) t.click(10, 43, true);
  let n = 0;
  for (const _ of t.visibleRows(1e9, 43)) n++;
  if (n !== expected) normalBad.push(`${id}:${n}≠${expected}`);
}
ok('正常记号连续展开 8 次的行数与优化前一致（护栏未误伤）',
  normalBad.length === 0, normalBad.join(','));


// ════════════════════════════════════════════════
section('E. 第三批 precpr 记号（2026-11-15）');

// E1. 三个新记号的展开结果：期望值取自用户交付的
//     docs/pps-precpr-batch/evidence/behavior-diff-{seq,mat}.txt，
//     并与本仓库实际输出逐条核对过。
const PREC = [
  ['pps2_precpr', '0,0,2,0,2', 1, '0,0,2,0,1,5,0'],
  ['pps2_precpr', '0,0,2,0,2', 2, '0,0,2,0,1,5,0,1,8,0'],
  ['pps2_precpr', '0,0,2,0,2', 3, '0,0,2,0,1,5,0,1,8,0,1,11,0'],
  ['pps2_precpr', '0,0,3,0,2', 1, '0,0,3,0,1,6,0'],
  ['pps4_fourth', '0,0,0,1,4', 1, '0,0,0,1,1'],
  ['pps4_fourth', '0,0,0,1,4', 2, '0,0,0,1,1,1'],
  ['pps4_fourth', '0,0,0,1,4', 3, '0,0,0,1,1,1,1'],
  ['pps4_fourth', '0,0,0,0,4', 2, '0,0,0,0,3,4'],
  ['ppm2_precpr', '(0)(2)(2)(2)', 1, '(0)(2)(2)(1)(4)'],
  ['ppm2_precpr', '(0)(2)(2)(2)', 2, '(0)(2)(2)(1)(4)(1)(6)'],
  ['ppm2_precpr', '(0)(2)(2)(2)', 3, '(0)(2)(2)(1)(4)(1)(6)(1)(8)'],
  ['ppm2_precpr', '(1)(1)(0)(1)', 1, '(1)(1)(0)(0)(4)(0)'],
];
let precBad = [];
for (const [id, s, n, exp] of PREC) {
  let got;
  try { got = P[id].fs(n, s); } catch (e) { got = 'ERR:' + e.message; }
  if (got !== exp) precBad.push(`${id} fs(${n},${s}): ${got} ≠ ${exp}`);
}
ok('3 个新记号 12 条展开与第三批 evidence 逐字一致',
  precBad.length === 0, precBad.length ? precBad.slice(0, 2).join(' / ') : '12 条全一致');

// E2. 新规则确实与旧版不同（防止「新记号只是旧记号的别名」）
ok('pps2_precpr ≠ pps2（precpr 过滤生效）',
  P.pps2_precpr.fs(1, '0,0,2,0,2') !== P.pps2.fs(1, '0,0,2,0,2'));
ok('ppm2_precpr ≠ ppm（4 行才出现差异）',
  P.ppm2_precpr.fs(1, '(0)(2)(2)(2)') !== P.ppm.fs(1, '(0)(2)(2)(2)'));
ok('pps4_fourth ≠ pps4_v2（== 与首段写回 v）',
  P.pps4_fourth.fs(2, '0,0,0,0,4') !== P.pps4_v2.fs(2, '0,0,0,0,4'));

// E3. 名字与注册表（check-names 会另做全表比对）
eq('pps2_precpr name', P.pps2_precpr.name, 'Parented Predecessor Sequence 2 (precpr)');
eq('ppm2_precpr name', P.ppm2_precpr.name, 'Parented Predecessor Matrix 2 (precpr)');
eq('pps4_fourth name', P.pps4_fourth.name, 'fourth weak Parented Predecessor Sequence 4');
eq('pps4_v2 name', P.pps4_v2.name, 'Parented Predecessor Sequence 4 (v2)');

// E4. 已知差异：evidence 里 pps4_fourth 对 "0,0,0,0,0" 给 "0,0,0,0"，
//     本仓库的 SeqNotation.fs() 有 11/07 审查修正的「零/后继短路」，
//     对后继序数直接返回原串。这是保留既有修正的结果，不是新规则实现错误。
eq('后继短路保留：pps4_fourth fs(1,"0,0,0,0,0") 返回原串',
  P.pps4_fourth.fs(1, '0,0,0,0,0'), '0,0,0,0,0');


console.log(`\n${'='.repeat(72)}`);
console.log(`通过 ${pass} / ${pass + fail}${fail ? `，失败 ${fail}` : '  ✅ 全部通过'}`);
if (fail) process.exitCode = 1;
