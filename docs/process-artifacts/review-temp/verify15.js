const J = (x) => JSON.stringify(x);
const line = (t) => console.log('\n=== ' + t + ' ===');
const { parentedBms: TS } = require('./build/notations/parented_bms');
const { bashicuMatrix: BM } = require('./build/notations/bashicu_matrix');
const C = 20, V = 300;

// ============================================================
//  Parented BMS.cpp 的逐行 JS 移植（层 B：把 UB 按「原意」修成可运行）
//  state = {X, Y} 对应 C++ 全局 x, y；main 每条命令前重置为 0,0
// ============================================================
function newMat() { return Array.from({ length: V * 2 }, () => new Array(C).fill(0)); }
const g = (a, r, j) => (a[r]?.[j] ?? 0);
function atoi(s) { // C atoi：跳空白、解析可选符号+数字、失败返回 0
  let i = 0; while (i < s.length && /\s/.test(s[i])) i++;
  const m = s.slice(i).match(/^[+-]?\d+/);
  return m ? parseInt(m[0], 10) : 0;
}
/** C++ txar(sr)；guardZero=false 时复现原版 0 值步进死循环 */
function txarCpp(sr, guardZero = true) {
  const ap = new Array(C).fill(0);
  const l = sr.length;
  let i = 0, j = 0;
  while (j < l && i < 1000) {
    const v = atoi(sr.slice(j));
    ap[i] = v;
    const step = Math.trunc(Math.log10(v * 100 + 1));
    if (step === 0 && !guardZero) return { ap, deadloop: true, i, j, v };
    j += step === 0 ? 2 : step; // ★ 层 B 护栏：C 原版此处 j += 0 → 死循环
    i++;
  }
  return { ap, deadloop: false };
}
/** C++ txma(s)：逐字符把 ( ) 改成 , 推进；只重置调用方给的 state */
function txmaCpp(s, state, guardZero = true) {
  const a = newMat();
  const s2 = s.split('');
  for (let i = 0; i < V; i++) {
    const open = s2.indexOf('('); if (open < 0) break;
    const close = s2.indexOf(')'); if (close < 0) break;
    const sr = s2.slice(open + 1, close).join('');
    const { ap, deadloop } = txarCpp(sr, guardZero);
    if (deadloop) return { a, deadloop: true, sr };
    for (let j = 0; j < C; j++) a[i][j] = ap[j] ?? 0;
    if (state.X === 1) state.Y = (sr.length >> 1) + 1;   // ★ C++ y=strlen(sr)/2+1
    state.X++;
    s2[open] = ',';
    const q = s2.indexOf(')');
    if (q < 0 || q + 1 >= s2.length) break;
    s2[q] = ',';
  }
  return { a, deadloop: false };
}
function aroutCpp(row, y) {
  const p = []; for (let j = 0; j < y; j++) p.push(String(row[j] ?? 0));
  return '(' + p.join(',') + ')';
}
function maoutCpp(a, X, Y) {
  let out = ''; for (let r = 0; r < X; r++) out += aroutCpp(a[r] || [], Y);
  return out;
}
/** C++ Ex(a,n)：原样逐行 */
function ExCpp(a, n, state) {
  let { X, Y } = state;
  let t = 0; while (g(a, X - 1, t) !== 0) t++; t -= 1;
  const r = g(a, X - 1, t) - 1;
  const l = X - 1 - r;
  if (X === 2 && Y !== 1) Y -= 1;
  for (let j = t; j < Y; j++) a[X - 1][j] = g(a, r, j);
  for (let i = X; i < X + n * l + 1; i++) {
    if (Math.trunc((i - r) / l) * l === i - r) {
      for (let j = 0; j < Y; j++) a[i][j] = j < t ? g(a, i - l, j) + l : g(a, i - l, j);
    } else {
      for (let j = 0; j < Y; j++) a[i][j] = g(a, i - l, j) >= g(a, X - 1, t) ? g(a, i - l, j) + l : g(a, i - l, j);
    }
  }
  state.X = X + n * l - 1; state.Y = Y;
}
/** 协议命令 1~5 的 C++ 移植 */
function cmd1_limit(n) {
  const c = newMat();
  for (let i = 0; i < n; i++) c[1][i] = 1;
  if (n === 0) return '(0)(0)';
  return maoutCpp(c, 2, n);
}
function cmd2_type(s) {
  const state = { X: 0, Y: 0 };
  if (s.length < 3) return '1';
  const { a } = txmaCpp(s, state);
  let fl = 1;
  for (let j = 0; j < state.Y; j++) if (g(a, state.X - 1, j) !== 0) fl = 0;
  return fl === 1 ? '2' : '3';
}
function cmd3_pred(s) {
  const state = { X: 0, Y: 0 };
  const { a } = txmaCpp(s, state);
  if (state.X === 1) return '0';
  return maoutCpp(a, state.X - 1, state.Y);
}
function cmd4_expand(n, s) {
  const state = { X: 0, Y: 0 };
  const { a } = txmaCpp(s, state);   // C++ 这里应拷到 cc；层 B 直接用 a
  if (n === 0) return maoutCpp(a, state.X - 1, state.Y);
  ExCpp(a, n, state);
  return maoutCpp(a, state.X, state.Y);
}
function compCpp(aa, bb) { // C++ comp：读 V=300 个 int（跨行连续内存）
  let i = 0;
  for (; i < V; i++) if ((aa[i] ?? 0) !== (bb[i] ?? 0)) break;
  if ((aa[i] ?? 0) < (bb[i] ?? 0)) return -1;
  if ((aa[i] ?? 0) > (bb[i] ?? 0)) return 1;
  return 0;
}
function flattenFrom(a, r) { // 从第 r 行首起连续 300 个 cell（对应 comp(*(c+r), d)）
  const out = [];
  for (let k = 0; k < V; k++) out.push(g(a, r + Math.floor(k / C), k % C));
  return out;
}
function cmd5_less(sa, sb) {
  if (sb.length < 3) return false; // cout '1'
  if (sa.length < 3) return true;  // cout '2'
  const st = { X: 0, Y: 0 };
  const A = txmaCpp(sa, st).a;
  const xA = st.X;
  st.X = 0;                        // ★ C++ 只重置 x，y 不清零
  const B = txmaCpp(sb, st).a;
  const xB = st.X;
  let i = 0;
  const rowB = () => flattenFrom(B, i);
  const rowA = () => flattenFrom(A, i);
  while (compCpp(rowB(), rowA()) === 0 && i < Math.max(xA, xB)) i++;
  const zp = compCpp(rowB(), rowA());
  const out1 = (zp === -1 || (zp === 0 && xA >= xB)); // cout '1' → a>=b
  return !out1;                                      // less = cout '2'
}

// ============================================================
//  差分
// ============================================================
const mats = [
  '(0)(1)', '(0)(1,1)', '(0,0)(1,1)', '(0,0)(1,1)(2,2)',
  '(0,0,0)(1,1,1)(2,2,2)', '(0)(1,1,1)(2,1,1)', '(0,0)(1,1)(2,0)',
  '(0,0)(1,1)(2,1)', '(0,0,0)(1,1,1)(2,2,0)', '(0,0)(0,1)',
  '(0)(0)', '(0,0)(0,0)', '(0)(2)', '(0,0)(1,2)', '(0,0)(2,1)',
  // 两位数行（检验 y=strlen(sr)/2+1 的原生缺陷是否一致）
  '(0)(10)', '(0,0)(10,11)', '(0)(10,11,12)', '(0,0,0)(10,11,12)',
];
let seed = 20261107;
function rnd() { seed = (seed * 1103515245 + 12345) & 0x7fffffff; return seed / 0x7fffffff; }
for (let t = 0; t < 60; t++) {
  const rows = 2 + Math.floor(rnd() * 3);
  const cols = 1 + Math.floor(rnd() * 3);
  const parts = [];
  for (let r = 0; r < rows; r++) {
    const row = [];
    for (let j = 0; j < cols; j++) row.push(r === 0 ? 0 : 1 + Math.floor(rnd() * 5));
    parts.push('(' + row.join(',') + ')');
  }
  // 首行必须与其余行列数一致，否则 txma 的 y 推断会错乱（两者都错，仍比对）
  mats.push(parts.join(''));
}

line('1. 命令 1 fsLimit：C++ 移植 vs TS');
{
  let ok = 0, bad = 0;
  for (let n = 0; n <= 8; n++) {
    const c = cmd1_limit(n), t = TS.fsLimit(n);
    if (c === t) ok++; else { bad++; console.log(`  n=${n} cpp=${J(c)} ts=${J(t)}`); }
  }
  console.log(` 一致=${ok} 不一致=${bad}`);
}

line('2. 命令 2 typeOf：C++ 移植 vs TS');
{
  let ok = 0, bad = 0; const badList = [];
  for (const s of [...mats, '', '0', '(0)', 'abc']) {
    const c = cmd2_type(s), t = TS.typeOf(s);
    if (c === t) ok++; else { bad++; badList.push({ s, c, t }); }
  }
  console.log(` 一致=${ok} 不一致=${bad}`);
  for (const b of badList.slice(0, 8)) console.log('   ', J(b.s), 'cpp=', b.c, 'ts=', b.t);
}

line('3. 命令 3 pred：C++ 移植 vs TS');
{
  let ok = 0, bad = 0; const badList = [];
  for (const s of [...mats, '', '0', '(0)', 'abc']) {
    const c = cmd3_pred(s), t = TS.pred(s);
    if (c === t) ok++; else { bad++; badList.push({ s, c, t }); }
  }
  console.log(` 一致=${ok} 不一致=${bad}`);
  for (const b of badList.slice(0, 8)) console.log('   ', J(b.s), 'cpp=', J(b.c), 'ts=', J(b.t));
}

line('4. 命令 4 expand / fs(n)：C++ 移植 vs TS（核心 Ex 逐行等价性）');
{
  let ok = 0, bad = 0, skip = 0; const badList = [];
  for (const s of mats) for (let n = 0; n <= 5; n++) {
    let c, t;
    try { c = cmd4_expand(n, s); } catch (e) { skip++; continue; }
    try { t = TS.fs(n, s); } catch (e) { t = 'ERR ' + e.message; }
    if (c === t) ok++; else { bad++; if (badList.length < 10) badList.push({ s, n, c, t }); }
  }
  console.log(` 一致=${ok} 不一致=${bad} 跳过=${skip} 总比较=${mats.length * 6}`);
  for (const b of badList) console.log('   ', J(b.s), 'n=' + b.n, '\n     cpp=', J(b.c), '\n     ts =', J(b.t));
}

line('5. 命令 5 compare0 / less：C++ 移植 vs TS');
{
  let ok = 0, bad = 0; const badList = [];
  const S = mats.slice(0, 20);
  for (const a of S) for (const b of S) {
    const c = cmd5_less(a, b), t = TS.less(a, b);
    if (c === t) ok++; else { bad++; if (badList.length < 8) badList.push({ a, b, c, t }); }
  }
  console.log(` 一致=${ok} 不一致=${bad}`);
  for (const x of badList) console.log('   ', J(x.a), 'vs', J(x.b), 'cpp=', x.c, 'ts=', x.t);
}

line('6. C++ 原版 txar 的 0 值步进死循环（层 A：不护栏）');
for (const sr of ['0,1', '0', '0,0,1', '1,1', '10,11,12', '9,3']) {
  const r = txarCpp(sr, false);
  console.log(` sr=${J(sr).padEnd(14)} deadloop=${r.deadloop} ${r.deadloop ? `卡在 i=${r.i} j=${r.j} v=${r.v}` : `ap=${J(r.ap.slice(0, 6))}`}`);
}

line('7. y=strlen(sr)/2+1 的两位数缺陷：C++ 与 TS 是否同错');
for (const s of ['(0)(10,11,12)', '(0,0)(10,11)', '(0)(10)', '(0)(1,2,3)']) {
  const st = { X: 0, Y: 0 }; txmaCpp(s, st);
  const tsY = (() => { const r = require('./build/notations/core/matrix').txma(s, 20, 0); return r.cols; })();
  console.log(` ${J(s).padEnd(20)} C++ y=${st.Y}  TS cols=${tsY}  fs(1): cpp=${J(cmd4_expand(1, s))} ts=${J(TS.fs(1, s))}`);
}

line('8. 与 Bashicu Matrix（非 Parented）的 Ex 差异（确认两个插件不同源）');
for (const s of ['(0)(1)', '(0,0)(1,1)', '(0,0)(1,1)(2,2)', '(0,0)(1,1)(2,0)']) {
  console.log(` ${J(s).padEnd(22)} parented=${J(TS.fs(1, s))}  bashicu=${J(BM.fs(1, s))}`);
}

line('9. name0 身份对应');
console.log(' C++ puts("Parented Bashicu Matrix")  vs  TS name =', J(TS.name));
