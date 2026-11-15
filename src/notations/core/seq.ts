/**
 * 一维序列类记号的共通框架（对应复原版 C++ 的 common.h）。
 *
 * 2026-11-15 第三批（pps-precpr-batch）：以用户交付的 11/15 版为基准，
 * 加入 DEC_SCAN_EQ_WIDE、ppsPrecpr()、ppsEx 的 precprMode / fourthMode 开关，
 * 并把 DEC_SCAN_LE 恢复为 pps4 的模式；同时**保留**了本仓库较新的三处内容：
 *   ① 11/07 审查修正（"0" 零表达式特判、fsLimit 统一 0-based）；
 *   ② 11/08 性能优化（seqCompare / seqCompare1 去掉多余的 502 元素数组）。
 * 因此本文件不是用户交付版的逐字拷贝，见 docs/pps-precpr-batch/STATUS.md。
 *
 * 2026-11-15（第五轮）：V11 宽扫描版被确认是错误代码，删除 DEC_SCAN_LE_WIDE
 * 与对应的记号；wide 分支现在只服务 pps4_fourth。见 docs/pps4-history.md。
 *
 * 内部表示：int a[500]，以 0 作结束哨兵。部分记号为把 0 让给哨兵，
 * 存储时整体 +1（BIAS=1），输出时再 -1。
 * 原程序用全局量 x / y / l / pm[] 在函数间传递尺寸，这里改成类的字段，
 * 语义不变但不会跨调用串味。
 */

export const SEQMAX = 500;

/** C 的 atoi(s + i)：从字符串第 i 个字符起解析一个整数，前导空白跳过，失败返回 0 */
export function atoiAt(s: string, i: number): number {
  while (i < s.length && (s[i] === ' ' || s[i] === '\t' || s[i] === '\n' || s[i] === '\r')) i++;
  let j = i;
  if (s[j] === '+' || s[j] === '-') j++;
  const start = j;
  while (j < s.length && s[j] >= '0' && s[j] <= '9') j++;
  if (j === start) return 0;
  const v = Number.parseInt(s.slice(i, j), 10);
  return Number.isNaN(v) ? 0 : v;
}

/**
 * txar(): "12,3,45" -> number[501]，末尾补 0。
 * bias=1 时每个元素 +1（把 0 让给结束哨兵），输出侧再 -1。
 * 步进用的是原程序的 (int)log10((v + flzero(v))*100+1)，即「数字位数 + 1(逗号)」，
 * 其中 flzero(v) = (v === 0)，用来避免 v=0 时步进为 0 而死循环。
 */
export function txar(s: string, bias = 0): number[] {
  const buf = new Array<number>(501).fill(0);
  // "0" 是协议约定的零表达式（arout 对空序列的输出），不是含一个元素 0 的序列。
  // bias=1 的记号若不特判，会把它读成 [1] 并把 typeOf("0") 误判为后继。
  // 2026-11-07 审查修正，2026-11-15 合并第三批 seq.ts 时保留。
  if (s === '0') return buf;
  const len = s.length;
  let n = 0;
  for (let i = 0; i < len && n < SEQMAX; ) {
    const v = atoiAt(s, i);
    buf[n] = v + bias;
    // ★ 原程序 txar() 里有个 flzero(int) { return x === 0; }，
    //   步进实际是 (int)log10((v + flzero(v)) * 100 + 1)，
    //   即「解析值 v（**不含** bias），v==0 时抬成 1」—— 这是原作者自己
    //   修 v=0 死循环的方式（log10(1)=0 会让 i 不动）。
    //   之前复原成 (v+bias)*100+1 是错的：bias=1 时 v=9/99/999 会多跳一位，
    //   把 "9,1" 解析成只剩 "9"。
    const t = v + (v === 0 ? 1 : 0);
    i += Math.trunc(Math.log10(t * 100 + 1));
    n++;
  }
  return buf;
}

/** 序列输出：a[i]+off，逗号分隔；空序列输出 "0" */
export function arout(a: number[], off = 0): string {
  const g = (i: number) => a[i] ?? 0;
  if (g(0) === 0) return '0';
  const parts: string[] = [];
  for (let i = 0; g(i) !== 0; i++) parts.push(String(g(i) + off));
  return parts.join(',');
}

/** 1 起址 + 空格分隔的变体（Remainder Retention 专用） */
export function arout1(a: number[]): string {
  const g = (i: number) => a[i] ?? 0;
  if (g(1) === 0) return '0';
  const parts: string[] = [];
  for (let i = 1; g(i) !== 0; i++) parts.push(String(g(i)));
  return parts.join(' ');
}

/**
 * limit：输出 1,2,...,n。
 * 原程序写成 while(!(n < i))，会多吐一个元素 —— 这个 off-by-one 原样保留，
 * 以便与 exe 输出逐字节比对。
 */
export function seqLimit(n: number, _bias: number): number[] {
  const a = new Array<number>(501).fill(0);
  for (let i = 0; ; i++) {
    if (n + 1 < i) break;   // 2026-11-07：统一 0-based（原版多吐一个元素）
    a[i] = i + 1;
  }
  return a;
}

/** limit（MFSS 变体）：不多吐元素 */
export function seqLimitExact(n: number, _bias: number): number[] {
  const a = new Array<number>(501).fill(0);
  a[0] = 1;
  for (let i = 1; ; i++) {
    if (n + 1 < i) break;   // 同上
    a[i] = i + 1;
  }
  return a;
}

/** limit（只给一个元素 {1} 的变体，原程序忽略参数） */
export function seqLimitOne(_n: number): number[] {
  const a = new Array<number>(501).fill(0);
  a[0] = 1;
  return a;
}

/**
 * limit：第 a 项 = 1,a+1（例如 (0) 1,1  (1) 1,2  (2) 1,3）
 * —— 0-Y / 0-Y 超无提升 / Coprime / 简化 -2-Y / 余数类 这 5 个记号的
 * 「最大序数的基本列」就是这个，由源 exe 实测确认。
 */
export function seqLimitTwo(n: number): number[] {
  const a = new Array<number>(501).fill(0);
  a[0] = 1;
  a[1] = n + 2;            // 同上：第 n 项 = 1,n+2
  return a;
}

/** type0: 空->1；末元素为最小值->2（后继）；否则->3（极限） */
export function seqType0(s: string, bias: number): string {
  const a = txar(s, bias);
  let n = 0;
  while ((a[n] ?? 0) !== 0) n++;
  if ((a[0] ?? 0) === 0) return '1';
  if ((a[n - 1] ?? 0) === 1) return '2';
  return '3';
}

/** compare0: 逐位比较，a<b 输出 "2"，否则输出 "1" */
export function seqCompare(sa: string, sb: string, bias: number): string {
  // 2026-11-08 性能优化：原实现多分配一个 502 元素数组再把 p 整段复制进去；
  // p[i] ?? 0 直接比即可，读越界与「补 0 缓冲」等价，输出逐字相同。
  const p = txar(sa, bias);
  const q = txar(sb, bias);
  // 原程序靠「读到数组之外」来终止（未定义行为）；这里显式给上界，
  // 完全相等时按 a >= b 返回 "1" —— 与原 exe 在合法输入上的结果一致
  let i = 0;
  while (i < 502 && (p[i] ?? 0) === (q[i] ?? 0)) i++;
  if (i >= 502) return '1';
  return (p[i] ?? 0) < (q[i] ?? 0) ? '2' : '1';
}

/** 1 起址版本（Remainder Retention 专用） */
export function seqCompare1(sa: string, sb: string): string {
  const p = txar1(sa);
  const q = txar1(sb);
  let i = 0;
  while (i < 502 && (p[i] ?? 0) === (q[i] ?? 0)) i++;
  if (i >= 502) return '1';
  return (p[i] ?? 0) < (q[i] ?? 0) ? '2' : '1';
}

/** 1 起址的解析器（对应 Remainder Retention.exe 的 txar） */
export function txar1(s: string): number[] {
  const buf = new Array<number>(501).fill(0);
  const len = s.length;
  let n = 1;
  for (let i = 0; i < len && n < SEQMAX; ) {
    const v = atoiAt(s, i);
    buf[n++] = v;
    i += v > 0 ? Math.trunc(Math.log10(v * 100 + 1)) : 2;
  }
  return buf;
}

/**
 * pare(): Y 系列用 —— 沿 pm 链从 i 往上走，判断 j 是否为 i 的祖先。
 * pm[c] 存的是「父下标 + 1」，-1 表示没有父。
 */
export function pare(i: number, j: number, pm: number[]): number {
  let c = i;
  do {
    if (j === (pm[c] ?? 0) - 1) return 1;
    c = (pm[c] ?? 0) - 1;
  } while (-1 < c);
  return 0;
}

/** max */
export function max2(a: number, b: number): number {
  return a < b ? b : a;
}

// ————————————————————————————————————————————————
//  Parented Predecessor Sequence 家族（PrSS / PPS2 / PPS3 / PPS4 及 4 个弱化版）
//  七份 exe 的 Ex() 骨架完全相同，只有两处不同：
//    (a) 末元素的「降级」方式 -> decMode
//    (b) 提升点是否再抬一档   -> liftMode
// ————————————————————————————————————————————————

export const DecMode = {
  /** PPS2 / PPS3：a[x-1] -= 1 */
  DEC_MINUS1: 0,
  /** PPS4（2026-11-15 第三批：回到 11/1 原版）：向下扫到 a[c] <= a[p]，
   *  下界 a[p]-1、回退写在循环体内 */
  DEC_SCAN_LE: 1,
  /** weak / third：向下扫到 a[c] == a[p] */
  DEC_SCAN_EQ: 2,
  /** second / extremely weak：同上，且遇更小值直接跳到边界 */
  DEC_SCAN_EQ_SKIP: 3,
  // 数值 4 曾是 DEC_SCAN_LE_WIDE（11/7 的 V11 宽扫描版，错误代码）。
  // 2026-11-15 已确认那份不是当前 pps4，本轮连同对应记号一起删除；
  // 保留空号以便与 docs/pps4-history.md 的版本对照表对齐。
  /** PPS4 fourth：条件 a[c]==a[p]、下界 0、回退在循环外。
   *  「下界 0 / 回退循环外」的骨架现在只服务这一个记号 */
  DEC_SCAN_EQ_WIDE: 5,
} as const;
export type DecMode = (typeof DecMode)[keyof typeof DecMode];

/**
 * 原程序 precpr(int*, int*, int)：比较 a[A..A+m] 与 a[B..B+m] 的字典序。
 * 返回 1 = B 侧先出现更小值；2 = A 侧先出现更小值；0 = 前 m+1 项全相等。
 * PPS2 / PPM2 的「precpr 版」用它过滤「是否回落到父值」的判定。
 */
export function ppsPrecpr(a: number[], A: number, B: number, m: number): number {
  const g = (i: number) => a[i] ?? 0;
  for (let k = 0; ; k++) {
    if (m < k) return 0;
    if (g(A + k) < g(B + k)) return 2;
    if (g(B + k) < g(A + k)) return 1;
  }
}

/** ppsEx 的可选变体开关（不影响已有记号） */
export interface PpsExOptions {
  /** 步骤 1 用 precpr 过滤（PPS2 第三批） */
  precprMode?: boolean;
  /** 步骤 3 提升点第一段写回原末元素值 v（PPS4 fourth） */
  fourthMode?: boolean;
}

export function ppsEx(
  a: number[], n: number, x: number, decMode: DecMode, liftMode: boolean,
  opts: PpsExOptions = {},
): void {
  const g = (i: number) => a[i] ?? 0;
  const v = g(x - 1); // 末元素（存储值，真实值 = v-1）
  const p = v - 2; // 父下标
  const L = x - 1 - p; // 每一段的长度

  // --- 步骤 1：若末元素与其父之间存在与父同值的元素，先把末元素拉回父值 ---
  //    precpr 版（第三批 PPS2）：同值还不够，还要求 precpr(&a[p], &a[i], L) != 1，
  //    即「i 侧后缀不小于 p 侧后缀」才回落。原程序里对应 goto LAB 的分支。
  for (let i = x - 2; i > p; i--) {
    if (g(i) === g(p) && (!opts.precprMode || ppsPrecpr(a, p, i, L) !== 1))
      a[x - 1] = g(p);
  }

  // --- 步骤 2：末元素降级 ---
  if (g(x - 1) !== g(p)) {
    if (decMode === DecMode.DEC_MINUS1) {
      a[x - 1] = g(x - 1) - 1;
    } else if (decMode === DecMode.DEC_SCAN_EQ_WIDE) {
      // ★ pps4_fourth：下界 0、"扫完没命中就回退父值"移到循环外（c < 0），
      //   命中条件用严格相等 ==。反编译产物里对应
      //     for(local_c = a[x-1]-3; -1 < local_c; local_c--)
      //   与 if(local_c == -1) a[x-1] = a[a[x-1]-2];
      //   进入本分支时 a[x-1] 仍是原值 v、p = v-2，故 a[a[x-1]-2] == a[p]。
      // 注意：这个「下界 0 / 回退循环外」的骨架原本还被 11/7 的 V11 宽扫描版
      // （DEC_SCAN_LE_WIDE，条件 <=）共用；那份是错误代码，本轮已删除。
      let c = g(x - 1) - 3;
      for (; c >= 0; c--) {
        if (g(c) === g(p)) {
          a[x - 1] = c + 2;
          break;
        }
      }
      if (c < 0) a[x - 1] = g(p);
    } else {
      // DEC_SCAN_LE（当前 pps4）/ DEC_SCAN_EQ / DEC_SCAN_EQ_SKIP（四个弱化变体）。
      // 2026-11-15 第三批把 DEC_SCAN_LE 恢复为 pps4 的正式模式。
      for (let c = g(x - 1) - 3; g(p) - 1 <= c; c--) {
        const hit = decMode === DecMode.DEC_SCAN_LE ? g(c) <= g(p) : g(c) === g(p);
        if (hit) {
          a[x - 1] = c + 2;
          break;
        }
        if (decMode === DecMode.DEC_SCAN_EQ_SKIP && g(c) < g(p)) c = g(p) - 1;
        if (c === g(p) - 1) a[x - 1] = g(p);
      }
    }
  }

  // --- 步骤 3：按段复制 n 次 ---
  for (let c = 0; c < n; c++) {
    for (let j = 0; j < L; j++) {
      const i = x - 1 + c * L + j;
      if ((i - p) % L === 0) {
        // 提升点
        if (opts.fourthMode) {
          // ★ fourth：第一段(c==0)且末元素已降级时写回原末元素值 v，
          //   其余段写 a[i]+L；未降级（a[x-1]==a[p]）时直接复制。
          if (g(x - 1) === g(p)) a[i + L] = g(i);
          else if (c === 0) a[i + L] = v;
          else a[i + L] = L + g(i);
        } else if (!liftMode) a[i + L] = g(i);
        else if (g(x - 1) === g(p)) a[i + L] = g(i);
        else a[i + L] = g(i) + L;
      } else if (v - 1 < g(i - L)) {
        a[i] = g(i - L) + L;
      } else {
        a[i] = g(i - L);
      }
    }
  }
  a[n * L + x - 1] = 0; // 结束哨兵
}
