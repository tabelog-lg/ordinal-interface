const J = (x) => JSON.stringify(x);
const line = (t) => console.log('\n=== ' + t + ' ===');
const { residueClass: RCS } = require('./build/notations/residue_class');
const C = 20;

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
function colsOf(rows) { if (rows.length < 2) return 2; let t = C - 1; while (t > 0 && (rows[1][t] ?? 0) === 0) t--; return t + 2; }
const at = (rows, r, j) => (rows[r]?.[j] ?? 0);
function compa(rows, ar, br, y) { for (let j = y - 1; j >= 0; j--) { if (at(rows, ar, j) < at(rows, br, j)) return -1; if (at(rows, br, j) < at(rows, ar, j)) return 1; } return 0; }
function par1(rows, r, y) { let sum = 0; for (let j = 0; j < y; j++) sum += at(rows, r, j); let p = r; if (sum !== 0) while (p >= 0 && compa(rows, p, r, y) >= 0) p--; return p; }
function diffTable(rows, y) {
  const d = rows.map(() => new Array(y).fill(0)); const breaks = [];
  for (let r = 0; r < rows.length; r++) {
    let c = y, bk = -1;
    for (;;) { const j = c - 1; if (j < 0) { bk = -2; break; } if (at(rows, r, j) === 0) d[r][j] = 0; else d[r][j] = at(rows, r, j) - at(rows, par1(rows, r, y), j); c = j; if (d[r][j] !== 0) { bk = j; break; } }
    breaks.push(bk); if (bk === -2) continue;
    for (;;) { const j = c - 1; if (j < 0) break; d[r][j] = at(rows, r, j); c = j; }
  }
  return { d, breaks };
}
function diffTableByDef(rows, y) {
  return rows.map((row, r) => {
    const p = par1(rows, r, y);
    const out = row.slice(0, y).map((v, j) => v === 0 ? 0 : v - at(rows, p < 0 ? 0 : p, j));
    while (out.length < y) out.push(0);
    return out;
  });
}
function compaD(d, ar, br, y) { for (let j = y - 1; j >= 0; j--) { if ((d[ar]?.[j] ?? 0) < (d[br]?.[j] ?? 0)) return -1; if ((d[br]?.[j] ?? 0) < (d[ar]?.[j] ?? 0)) return 1; } return 0; }

line('1. LELS：差值表「源码 vs 定义（阶差 = 项 − 父项逐列全算）」逐格差异');
const matCases = ['(0,0)(1,1)(2,2)', '(0,0,0)(1,1,0)(2,2,0)', '(0,0,0)(1,1,1)(2,2,0)', '(0,0)(1,1)(2,0)', '(0,0)(1,1)(2,1)'];
for (const s of matCases) {
  const rows = parseMat(s), y = colsOf(rows);
  const { d, breaks } = diffTable(rows, y);
  const dd = diffTableByDef(rows, y);
  const pars = rows.map((_, r) => par1(rows, r, y));
  const diffs = [];
  for (let r = 0; r < rows.length; r++) for (let j = 0; j < y; j++) if (d[r][j] !== dd[r][j]) diffs.push({ r, j, src: d[r][j], def: dd[r][j] });
  console.log(` ${J(s).padEnd(28)} y=${y} par1=${J(pars)} breaks=${J(breaks)}`);
  console.log(`   源码 d=${J(d)}`);
  console.log(`   定义 d=${J(dd)}`);
  console.log(`   逐格差异(${diffs.length})=${J(diffs)}`);
}
// 实际 fs(1) 由主脚本已测，这里补取一次
const { lels: L } = require('./build/notations/lels');
console.log('\n 对应 fs(1) 实测:');
for (const s of matCases) console.log(`   ${J(s).padEnd(28)} → ${J(L.fs(1, s))}`);

line('2. LELS：坏根「源码 p」vs「定义：祖先链中最右阶差 < 末行阶差者」');
for (const s of matCases) {
  const rows = parseMat(s), y = colsOf(rows);
  const { d } = diffTable(rows, y);
  const x = rows.length - 1;
  // 源码：isUnit 分支 / compaD 循环
  const unitAt = (j) => (j === 0 ? 0 : j === 1 ? 1 : 0);
  let uc = 0;
  for (let j = y - 1; j >= 0; j--) { if (unitAt(j) < d[x][j]) { uc = -1; break; } if (d[x][j] < unitAt(j)) { uc = 1; break; } }
  const isUnit = d[x][0] === 1 && (uc === 1 || y === 1);
  let pSrc;
  if (isUnit) pSrc = par1(rows, x, y);
  else { pSrc = x; for (;;) { if (compaD(d, x, pSrc, y) >= 1) break; const q = par1(rows, pSrc, y); if (q === pSrc) break; pSrc = q; } }
  // 定义：沿 par1 祖先链，由右往左找第一个 compaD(x, q)===1
  const chain = []; let q = par1(rows, x, y);
  while (q >= 0 && q !== (chain.length ? chain[chain.length - 1] : -2)) { chain.push(q); const nq = par1(rows, q, y); if (nq === q) break; q = nq; }
  const pDef = chain.find(t => compaD(d, x, t, y) === 1);
  console.log(` ${J(s).padEnd(28)} 末行d=${J(d[x])} isUnit=${isUnit} 源码p=${pSrc} 定义p=${pDef === undefined ? '无' : pDef} 一致=${pSrc === pDef}`);
}

line('3. RCS：覆盖判定两种读法的反例（序列区间 vs 祖先链）');
for (const s of ['1,2,3,5,7,9', '1,3,5,7,9', '1,2,4,6,8']) {
  const a = s.split(',').map(Number), m = a.length, last = a[m - 1];
  let par = -1; for (let j = m - 2; j >= 0; j--) if (a[j] < last) { par = j; break; }
  const k = last - a[par];
  const chain = []; let q = par; while (q >= 0) { chain.push(q); let np = -1; for (let j = q - 1; j >= 0; j--) if (a[j] < a[q]) { np = j; break; } q = np; }
  const cls = (arr) => [...new Set(arr.map(v => ((v % k) + k) % k))].sort();
  const seg = a.slice(par);
  const ancVals = chain.map(i => a[i]);
  console.log(` ${J(s).padEnd(16)} k=${k} 父=${a[par]} 祖先=${J(ancVals)} 祖先余数=${J(cls(ancVals))} 区间[${a[par]}..末]余数=${J(cls(seg))}`);
  console.log(`   序列区间读法: idx0 覆盖=${cls(a).length === k}; 祖先链读法: 任一祖先覆盖=${chain.some(i => cls(a.slice(i)).length === k)}  实测 fs(1)=${J(RCS.fs(1, s))}`);
}

line('4. RCS：fallback 分支——定义 s vs 源码隐含 s、增量对照');
for (const s of ['1,3,5,7,9', '1,3,6,9,12', '1,4,7,10,13', '1,2,3,5,7,9']) {
  const a = s.split(',').map(Number), m = a.length, last = a[m - 1];
  let par = -1; for (let j = m - 2; j >= 0; j--) if (a[j] < last) { par = j; break; }
  const k = last - a[par];
  const fb = new Array(m).fill(0); fb[0] = -1;
  for (let i = 1; i < m; i++) { if (a[i] === 1) fb[i] = -1; else { for (let j = i; j >= 0; j--) if (a[j] < a[i]) { fb[i] = j; break; } } }
  const chain = []; let q = par; while (q >= 0) { chain.push(q); q = fb[q]; }
  const ancRes = new Set(chain.map(i => ((a[i] % k) + k) % k));
  let sDef = null; for (let c = 0; c < k; c++) if (!ancRes.has(c)) { sDef = c; break; }
  // 源码 r_stat 复算
  let r = 1 - k;
  for (;;) { let j = m - 1; while (j >= 0 && a[j] % k !== r + k) j = fb[j]; if (j === -1) break; r++; }
  const rStat = r;
  const incSrc = last - rStat - 1;             // 源码复制增量 = r-1，r = last - rStat
  const incDef = last - (sDef ?? 0) - 1;        // 定义外推：delta = 末项 - s - 1
  console.log(` ${J(s).padEnd(20)} k=${k} 祖先余数=${J([...ancRes].sort())} 定义s([0,k)最小缺失)=${sDef} 源码r_stat=${rStat} 源码增量=${incSrc} 定义增量=${incDef} 差=${incSrc - incDef}`);
  console.log(`   [0,-k) 按字面(k>0)=空区间；按 -k=k 解读=[0,${k})  实测 fs(1)=${J(RCS.fs(1, s))}  fs(2)=${J(RCS.fs(2, s))}`);
}
