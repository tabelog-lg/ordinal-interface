# 三处新规则的推导

记号共同骨架（PPS 家族）先记在这里，下面只写差异部分：

```c
v = a[x-1];           // 末元素（内部存储值，真实值 = v-1，bias=1）
p = v - 2;            // 父下标
L = (x-1) - p;        // 段长
// 步骤 1：判定末元素是否「回落到父值」
// 步骤 2：末元素降级
// 步骤 3：按段长 L 复制 n 轮（越过量级的项抬升 L），末尾写 0 哨兵
```

---

## 1. PPS2 precpr 版 → `pps2_precpr.ts`

### 反编译片段

```c
iVar1 = a[x-1];  iVar3 = iVar1 - 2;  iVar4 = (x-1) - iVar3;
local_10 = x - 2;
do {
  if (local_10 <= iVar3) {          // 扫到父下标，收尾
    if (a[x-1] != a[iVar3]) a[x-1] -= 1;      // 步骤 2
    /* 步骤 3：按段复制（与旧版逐字相同） */
    a[n*iVar4 + x-1] = 0;  return;
  }
  if (a[local_10] == a[iVar3]) {
    uVar5 = precpr(&a[iVar3], &a[local_10], iVar4);
    if ((int)uVar5 == 1) goto LAB_00401f27;   // → bVar2 = false
    bVar2 = true;
  } else {
LAB_00401f27:
    bVar2 = false;
  }
  if (bVar2) a[x-1] = a[iVar3];    // 回落到父值
  local_10--;
} while (true);
```

`precpr(A, B, m)`（序列版，步长 1 个 int）：

```c
for (c = 0; ; c++) {
  if (m < c) return 0;
  if (A[c] < B[c]) return 2;
  if (B[c] < A[c]) return 1;       // B 侧后缀更小
}
```

### 推导

- `goto LAB` 等价于布尔取反：`precpr == 1` → `bVar2 = false` → **不**回落；
  `precpr` 为 0 或 2 → `bVar2 = true` → 回落。
- 循环体执行 `i = x-2, x-3, ..., p+1`（`i == p` 时进入收尾分支），
  与旧版 `for (i = x-2; p < i; i--)` 的范围一致。
- 所以唯一变化就是判定条件从 `a[i] == a[p]` 变成
  `a[i] == a[p] && precpr(&a[p], &a[i], L) != 1`。

### TS 落点

`src/notations/core/seq.ts` 里给 `ppsEx()` 加了可选 `opts.precprMode`，
并导出 `ppsPrecpr(a, A, B, m)`。`pps2_precpr.ts` 用
`ppsEx(a, n, x, DEC_MINUS1, false, { precprMode: true })`。
现有 10 个记号不传 opts，行为完全不变。

### 实测差异

穷举长度 5、元素 0..4 的序列，命令 4 共 9375 条，**693 条**与旧 `pps2` 不同：

```
4 1 0,0,2,0,2   precpr = 0,0,2,0,1,5,0     pps2 = 0,0,2,0,0,5,0
4 2 0,0,2,0,2   precpr = 0,0,2,0,1,5,0,1,8,0  pps2 = 0,0,2,0,0,5,0,0,8,0
```

---

## 2. PPM2 precpr 版 → `ppm2_precpr.ts`

### 反编译片段（`descendOrFall` 对应的部分）

```c
/* c0 < 1 分支 */
for (r = x-2; pr < r; r--) {
  if (a[r][c0] == a[pr][c0] &&
      precpr(&a[pr][c0], &a[r][c0], L) != 1) bVar2 = true;
  else bVar2 = false;
  if (bVar2) local_28 = 0;    // 0 = 回落；初值 1 = 降级
}

/* c0 >= 1 分支：沿 c0-1 列的父链上溯，用 precpr2 */
for (...) {
  if (a[r][c0] == a[pr][c0] &&
      precpr2(&a[pr][c0], &a[r][c0], L) != 1) bVar2 = true;
  ...
}
```

矩阵版 `precpr`（步长 `0x14 * 4 = 80` 字节 = 20 个 int = 一行）：
比较 `m[pr+k][c0]` 与 `m[r+k][c0]`（k = 0..L）的字典序，
返回 1 = `m[r+k][c0]` 侧先出现更小值。

`precpr2` 沿 `c0-1` 列的父链上溯收集行号，再从链尾与 marker 位置往回比较
`m[chain[k]-1][c0]`。

### ⚠️ `precpr2` 的可靠性

Ghidra 输出的 `precpr2` 里：

- `int local_14;` **没有初始化**，只在
  `if ((longlong)local_10 - param_2 == -4) local_14 = local_18;` 时赋值。
  若链上没走到 `param_2` 对应位置，`local_14` 就是栈上的垃圾值。
- `local_4d8[303]` 的索引 `local_18 - local_1c` / `local_14 - local_1c`
  可能越界。
- 指针算术里混着全局 `x`，`param_1` / `param_2` 是「矩阵某列的地址」而非基址，
  Ghidra 把它展成了很绕的形式。

这轮没有源 exe 可跑，所以 `ppm2_precpr.ts` 的 `matPrecpr2()` 是**按语义直译**：
沿父链收集行号 → 记录 `r` 在链上的位置 → 从链尾往回比较两段。
它能保证与 C++ 复原版逐条一致（大语料对拍 0 不一致），
**但不能保证与原始 exe 逐字节一致**。若日后拿到 exe，优先用命令 4 在
`c0 >= 1` 的输入上复核这一支。

### 实测差异

穷举 4 行 1 列、值 0..3 的矩阵，命令 4 共 765 条，**69 条**与旧 `ppm` 不同：

```
4 1 (0)(2)(2)(2)   precpr = (0)(2)(2)(1)(4)     ppm = (0)(2)(2)(2)(4)
4 1 (1)(1)(0)(1)   precpr = (1)(1)(0)(0)(4)(0)  ppm = (1)(1)(0)(1)(4)(0)
```

注意：2~3 行的常规矩阵语料下两者**完全等价**（42436 条 0 差异），
差异要 4 行以上才出现——这也是为什么第一眼看会以为没改。

### TS 落点

`ppm2_precpr.ts` 继承 `Ppm`，只覆盖 `descendOrFall(nc, c0, pr)`；
`copyRow()`（复制阶段）、`limit` / `typeOf` / `pred` / `less`、协议外壳
全部沿用 `Ppm`。跟 `ppm3.ts` 覆盖 `copyRow` 是同一个套路。

---

## 3. PPS4 fourth → `pps4_fourth.ts`

### 三处规则

**步骤 2（降级）**：

```c
for (c = a[x-1]-3; -1 < c; c--) {
  if (a[c] == a[a[x-1]-2]) { a[x-1] = c+2; break; }   // 注意是 == 不是 <=
}
if (c == -1) a[x-1] = a[p];                            // 回退在循环外
```

外层 `if (a[x-1] != a[p])` 保证进入时 `a[x-1]` 仍是原值 `v`，
而 `p = v-2`，所以 `a[a[x-1]-2] == a[p]`。
与 11/7 v2 的结构相同（下界 0、回退循环外），**只把 `<=` 换成 `==`**。

**步骤 3（复制阶段的提升点）**：

```c
if ((i - p) % L == 0) {
  if (c == 0) {                        // 第一段
    if (a[x-1] == a[p]) a[i+L] = a[i];
    else                a[i+L] = v;   // ★ 写回原末元素值，不是 a[i]+L
  } else {
    if (a[x-1] == a[p]) a[i+L] = a[i];
    else                a[i+L] = L + a[i];
  }
}
```

`c` 是段号（0..n-1）。其余分支（非提升点）与家族基线一致。

### TS 落点

`DecMode` 加 `DEC_SCAN_EQ_WIDE: 5`（条件 `==`、下界 0、回退循环外），
`ppsEx()` 加 `opts.fourthMode`（步骤 3 第一段写回 `v`）。
`pps4_fourth.ts` 组合两者。现有记号不传 opts，不受影响。

### 实测差异

```
                          fourth            pps4_v2          pps4_second
4 2 0,0,0,0,4    = 0,0,0,0,3,4      0,0,0,0,3,3      —
4 1 0,0,0,1,4    = 0,0,0,1,1        0,0,0,1,3        —
4 1 0,0,0,0,0    = 0,0,0,0          0,0,0,0,0,5,5,5,5（second）
```

穷举长度 5、值 0..4：vs `pps4_v2` **1685 条**差异，
vs `pps4_second` **4615 条**差异，确认是独立变体。

---

## 命名

| id | `name`（TS） | exe 的 `name0()` |
|---|---|---|
| `pps2_precpr` | `Parented Predecessor Sequence 2 (precpr)` | `Parented Predecessor Sequence 2` |
| `ppm2_precpr` | `Parented Predecessor Matrix 2 (precpr)` | `Parented Predecessor Matrix 2` |
| `pps4_fourth` | `fourth weak Parented Predecessor Sequence 4` | 同左 |

前两个加 `(precpr)` 后缀是因为 exe 打印的名字与已有记号**完全同名**（PPM3 撞
PPM 名是同一类情况），不加后缀列表里会出现两条同名。
`pps4_fourth` 本来就是新名字，原样保留。
