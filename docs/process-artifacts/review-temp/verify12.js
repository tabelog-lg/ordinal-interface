const J = (x) => JSON.stringify(x);
const line = (t) => console.log('\n=== ' + t + ' ===');
const { execFileSync } = require('child_process');
const MOD = '/data/workspace/build/notations/lels.js';
/** 单个调用放进独立子进程，2.5s 不返回即判定「无返回」 */
function call(expr) {
  const code = `const o=require(${J(MOD)}).lels; process.stdout.write(String(${expr}));`;
  try { return execFileSync(process.execPath, ['-e', code], { timeout: 2500, encoding: 'utf8' }); }
  catch (e) { return `<NO-RETURN ${e.code || e.status || '?'}>`; }
}
const { lels: L } = require('./build/notations/lels');
const C = 20;

// 独立解析 "(a,b)(c,d)"（与 txma 等价，用于结构复算）
function parseMat(s) {
  const rows = []; let i = 0;
  while (i < s.length) {
    const o = s.indexOf('(', i); if (o < 0) break;
    const c = s.indexOf(')', o); if (c < 0) break;
    rows.push(s.slice(o + 1, c).split(',').map(Number));
    i = c + 1;
  }
  return rows;
}
// ymode=1：列数 = 第 2 行最后一个非零列 + 2
function colsOf(rows) {
  if (rows.length < 2) return 2;
  let t = C - 1;
  while (t > 0 && (rows[1][t] ?? 0) === 0) t--;
  return t + 2;
}
const at = (rows, r, j) => (rows[r]?.[j] ?? 0);
function compa(rows, ar, br, y) {
  for (let j = y - 1; j >= 0; j--) {
    if (at(rows, ar, j) < at(rows, br, j)) return -1;
    if (at(rows, br, j) < at(rows, ar, j)) return 1;
  }
  return 0;
}
function par1(rows, r, y) {
  let sum = 0; for (let j = 0; j < y; j++) sum += at(rows, r, j);
  let p = r;
  if (sum !== 0) while (p >= 0 && compa(rows, p, r, y) >= 0) p -= 1;
  return p;
}
// 源码差值表构造的独立复算
function diffTable(rows, y) {
  const d = rows.map(() => new Array(y).fill(0));
  const breaks = [];
  for (let r = 0; r < rows.length; r++) {
    let c = y, bk = -1;
    for (;;) {
      const j = c - 1;
      if (j < 0) { bk = -2; break; }
      if (at(rows, r, j) === 0) d[r][j] = 0;
      else d[r][j] = at(rows, r, j) - at(rows, par1(rows, r, y), j);
      c = j;
      if (d[r][j] !== 0) { bk = j; break; }
    }
    breaks.push(bk);
    if (bk === -2) continue;
    for (;;) {
      const j = c - 1; if (j < 0) break;
      d[r][j] = at(rows, r, j); // ★ 源码：左侧列「抄原值」，不是「项 - 父项」
      c = j;
    }
  }
  return { d, breaks };
}
// 按定义：阶差 = 每项 - 自己父项的对应项（逐列全算）
function diffTableByDef(rows, y) {
  return rows.map((row, r) => {
    const p = par1(rows, r, y);
    return row.slice(0, y).map((v, j) => v === 0 ? 0 : v - at(rows, p < 0 ? 0 : p, j));
  });
}
function compaD(d, ar, br, y) {
  for (let j = y - 1; j >= 0; j--) {
    if ((d[ar]?.[j] ?? 0) < (d[br]?.[j] ?? 0)) return -1;
    if ((d[br]?.[j] ?? 0) < (d[ar]?.[j] ?? 0)) return 1;
  }
  return 0;
}

line('1. LELS：fsLimit / typeOf / pred / fs(0) 基本形态');
console.log('fsLimit(0..5):');
for (let a = 0; a <= 5; a++) {
  const s = L.fsLimit(a);
  console.log(`  a=${a}: ${J(s)}  type=${L.typeOf(s)}  pred=${J(L.pred(s))}  fs(0)=${J(call(`o.fs(0, ${J(s)})`))}`);
}

line('2. LELS：typeOf 与 ex 分支一致性（末行首列为 0 的情形）');
const cases = ['(0)', '(0)(1)', '(0,0)(1,1)', '(0,0)(0,1)', '(0,0,0)(0,0,1)', '(0,0)(1,1)(2,0)', '(0,0)(1,1)(2,1)', '(0,0)(1,1)(2,2)', '(0,0,0)(1,1,1)(2,2,0)'];
for (const s of cases) {
  const rows = parseMat(s), y = colsOf(rows);
  const lastRow = rows[rows.length - 1] || [];
  const out = [];
  for (let n = 0; n <= 3; n++) out.push(`n=${n}:${J(call(`o.fs(${n}, ${J(s)})`))}`);
  console.log(` ${J(s).padEnd(26)} rows=${rows.length} 内部y=${y} 末行首列=${lastRow[0]} type=${J(call(`o.typeOf(${J(s)})`))} pred=${J(call(`o.pred(${J(s)})`))}\n    ${out.join('\n    ')}`);
}

line('3. LELS：fs(n) 规模与单调性');
for (const s of ['(0)(1)', '(0,0)(0,1)', '(0,0)(1,1)', '(0,0)(1,1)(2,0)', '(0,0,0)(1,1,1)(2,2,0)']) {
  console.log(`\n-- ${J(s)} --`);
  let prev = null;
  for (let n = 0; n <= 5; n++) {
    const r = call(`o.fs(${n}, ${J(s)})`);
    const rows = parseMat(r);
    const cols = rows.length ? rows[0].length : 0;
    const inc = prev === null ? '-' : String(L.less(prev, r));
    console.log(`  n=${n}: rows=${String(rows.length).padEnd(3)} cols=${String(cols).padEnd(3)} less(prev,cur)=${inc.padEnd(5)} ${J(r)}`);
    prev = r;
  }
}

line('4. LELS：结构复算（父行 / 差值表 / 源码 vs 定义 / 坏根）');
for (const s of ['(0)(1)', '(0,0)(1,1)', '(0,0)(0,1)', '(0,0)(1,1)(2,0)', '(0,0)(1,1)(2,1)', '(0,0,0)(1,1,1)(2,2,0)']) {
  const rows = parseMat(s), y = colsOf(rows);
  const { d, breaks } = diffTable(rows, y);
  const dDef = diffTableByDef(rows, y);
  const pars = rows.map((_, r) => par1(rows, r, y));
  const unitAt = (j) => (j === 0 ? 0 : j === 1 ? 1 : 0);
  let uc = 0;
  for (let j = y - 1; j >= 0; j--) {
    if (unitAt(j) < d[rows.length - 1][j]) { uc = -1; break; }
    if (d[rows.length - 1][j] < unitAt(j)) { uc = 1; break; }
  }
  const isUnit = d[rows.length - 1][0] === 1 && (uc === 1 || y === 1);
  let p;
  if (isUnit) p = par1(rows, rows.length - 1, y);
  else {
    p = rows.length - 1;
    for (;;) { if (compaD(d, rows.length - 1, p, y) >= 1) break; const q = par1(rows, p, y); if (q === p) break; p = q; }
  }
  const sameD = J(d) === J(dDef);
  console.log(`\n-- ${J(s)} (y=${y}) --`);
  console.log(`  par1(各行)=${J(pars)}  首非零差列 breaks=${J(breaks)}`);
  console.log(`  源码差值表 d=${J(d)}`);
  console.log(`  定义差值表  =${J(dDef)}  两者相同=${sameD}`);
  console.log(`  末行 isUnit=${isUnit} 坏根行 p=${p} 行距 pr=${rows.length - 1 - p}`);
}

line('5. LELS：less 序性质（反自反 / 非对称 / 完全 / 传递），含注释提到的修复点');
{
  const S = ['(0)', '(0)(1)', '(0,0)(0,1)', '(0,0)(1,1)', '(0,0,0)(0,0,1)', '(0,0,0)(1,1,1)', '(0,0)(1,1)(2,0)', '(0,0)(1,1)(2,1)', '(0,0,0)(1,1,1)(2,2,0)'];
  let ir = 0, as = 0, to = 0, tr = 0; const asList = [];
  for (const a of S) { if (L.less(a, a)) ir++; for (const b of S) { const ab = L.less(a, b), ba = L.less(b, a); if (ab && ba) { as++; asList.push([a, b]); } if (!ab && !ba && a !== b) to++; for (const c of S) if (ab && L.less(b, c) && !L.less(a, c)) tr++; } }
  console.log(` 自反=${ir} 双向=${as} 不可比=${to} 传递违反=${tr}`);
  console.log(' 双向样例:', J(asList.slice(0, 5)));
  console.log(' 注释中的修复点:', '(0,0,0)(0,0,1) vs (0)(1):',
    L.less('(0,0,0)(0,0,1)', '(0)(1)'), L.less('(0)(1)', '(0,0,0)(0,0,1)'));
}

line('6. LELS：零/后继/非法输入 / 纯函数性');
for (const s of ['0', '', '(0)', '(0)(0)', '(0,0)(0,0)', 'abc', '(0)(1,1,1)', '(2)(1)']) {
  const t = call(`o.typeOf(${J(s)})`), p = call(`o.pred(${J(s)})`), f0 = call(`o.fs(0, ${J(s)})`), f1 = call(`o.fs(1, ${J(s)})`);
  console.log(` ${J(s).padEnd(16)} type=${J(t)} pred=${J(p)} fs(0)=${J(f0)} fs(1)=${J(f1)}`);
}
{
  const s = '(0,0)(1,1)(2,0)';
  const a = call(`o.fs(3, ${J(s)})`), b = call(`o.fs(3, ${J(s)})`);
  // less 本身无死循环风险，直接调用
  L.less('(0)(1)', s);
  const c = call(`o.fs(3, ${J(s)})`);
  call(`o.fs(2, ${J(s)})`);
  const d = L.less('(0)(1)', s);
  console.log(` 纯函数: fs 两次一致=${a === b} less 后 fs 一致=${a === c} fs 后 less=${d} 基线=${L.less('(0)(1)', s)}`);
  console.log(` fs(3) 输出=${J(a)}`);
}
