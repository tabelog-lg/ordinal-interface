# 这一轮 8 份 exe.c 与前面的逐份差异

`Parented Predecessor.txt` 按 zip 解压得到 8 份 `.exe.c`。全部是 Ghidra 反编译
产物，共用同一套 ONP2 协议外壳（命令 1~5、`name0()`、`main()` 结构一致）。

## 文件总表

| zip 内文件 | 大小 | `name0()` 打印 | 旧 inputs 里对应 | 结论 |
|---|---|---|---|---|
| `Parented Predecessor Sequence 2.exe.c` | 94,471 | `Parented Predecessor Sequence 2` | `Parented Predecessor Sequence.exe.c` (92,734) | **改名 + 新规则** |
| `Parented Predecessor Sequence 4.exe.c` | 94,502 | `Parented Predecessor Sequence 4` | 同名 (94,425, 11/7 的 v2) | **回到 11/1 原版** |
| `...4 weak.exe.c` | 94,472 | `weak Parented Predecessor Sequence 4` | 同名 (93,199) | 逐字相同 |
| `...4 second.exe.c` | 94,991 | `second extremely weak Parented Predecessor Sequence 4` | 同名 (93,718) | 逐字相同 |
| `...4 third.exe.c` | 94,808 | `third weak Parented Predecessor Sequence 4` | 同名 (93,535) | 逐字相同 |
| `...4 extremely weak.exe.c` | 94,654 | `extremely weak Parented Predecessor Sequence 4` | 同名 (93,381) | 逐字相同 |
| `...4 fourth.exe.c` | 95,224 | `fourth weak Parented Predecessor Sequence 4` | — | **全新变体** |
| `Parented Predecessor Matrix 2.exe.c` | 108,409 | `Parented Predecessor Matrix 2` | `Parented Predecessor Matrix.exe.c` (103,427) | **改名 + 新规则** |

「改名」指文件名与 `name0()` 对齐了：旧 `Parented Predecessor Sequence.exe.c`
打印的是 `Parented Predecessor Sequence 2`，旧
`Parented Predecessor Matrix.exe.c` 打印的是 `Parented Predecessor Matrix 2`。
本轮把文件名改成后者。

## 为什么 5 份"看起来不同"其实没变

`scripts/func_diff.py` 的原始输出在 `evidence/func-diff.txt`。把每个文件按
`// xxx(...)` 注释切成函数、归一化空白后比较，会看到几类**假差异**：

1. **`txar(char*)`**：`std::log10<int>(...)` 在旧导出里是 demangled 名，本轮是
   mangled 符号 `_text__ZSt5log10...`。表达式、变量、控制流完全相同。
2. **`arout(int*)` / `compare0` 里夹带的 `main`**：旧导出写 `&_ZSt4cout` /
   `&_ZSt3cin`，本轮写 `&std::cout` / `&std::cin`。同一个符号的两种写法。
3. **局部变量类型**：`undefined4 local_c;` → `int local_c;`。Ghidra 版本差异。
4. **`comp` / `max2` / `compare0` 的等价改写**：
   - `max2`：`if (a<b) a=b; return a;` ↔ `if (b<=a) b=a; return b;`（同义）
   - `compare0`：`if (r!=-1 && (r!=0 || l<x)) print '2'; else print '1';`
     ↔ `if (r==-1 || (r==0 && x<=l)) print '1'; else print '2';`（布尔取反，同义）
5. **切片边界噪音**：按「下一个 `// ` 注释」切函数体时，紧跟 `Ex()` 的
   `__tcf_0()`（CRT 静态析构注册）没有 Ghidra 的 `// xxx(...)` 标记，被并进了
   `Ex` 切片尾部。

把这些去掉后，5 份 pps4 家族的 `Ex()` 与 11/1 的
`fns/*/10_Ex.c` 切片**逐字相同**（只有 `undefined4`→`int` 的类型标注差异）。
文件大小普遍 +1200~1300 B 也是这些显示差异造成的，不是逻辑膨胀。

顺带确认：`precpr(int*, int*, int)` 这个函数在**前几轮的 PPS/PPM 反编译产物里
本来就有定义**（共 8 份 exe.c 里出现），只是一直没被调用。本轮的 PPS2 / PPM2
才真正开始调用它。所以它不算"新增函数"，算"开始使用"。

## 三处实质变化（摘要）

### 1. PPS2：步骤 1 加 `precpr` 过滤

```diff
- for (i = x-2; p < i; i--)
-     if (a[i] == a[p]) a[x-1] = a[p];        // 同值即回落
+ for (i = x-2; p < i; i--)
+     if (a[i] == a[p] && precpr(&a[p], &a[i], L) != 1)
+         a[x-1] = a[p];                       // 同值 + 后缀不小于才回落
```

反编译产物里用 `goto LAB_00401f27` 实现这个 `&&`：`precpr == 1` 时跳到
`bVar2 = false` 的分支。详见 `02-new-rules.md`。

### 2. PPM2：同样的过滤，分两个函数

`descendOrFall()` 里：
- `c0 < 1` 用 `precpr(&m[pr][c0], &m[r][c0], L)`（逐行比较同一列）
- `c0 >= 1` 用 `precpr2(...)`（沿 `c0-1` 列的父链上溯后比较）

`precpr2` 是本轮**真正新增**的函数（旧 PPM 里没有）。旧版 PPM 的
`descendOrFall` 只判断 `m[r][c0] == m[pr][c0]`。

### 3. PPS4 fourth：全新变体

`name0()` 打印 `fourth weak Parented Predecessor Sequence 4`，之前 30 个记号、
11/7 的 v2、以及四个已有变体里都没有。规则是 PPS4 家族的又一套组合，
详见 `02-new-rules.md`。

## 与 11/7 那份 pps4_v2 的关系（重要）

| | 11/1 原版 | 11/7 v2 | **本轮 pps4** |
|---|---|---|---|
| 文件 | `fns/Parented Predecessor Sequence 4/10_Ex.c` | 已覆盖前的 94,425 B 版 | 94,502 B |
| 降级扫描下界 | `a[p]-1` | `-1`（下标 0） | **`a[p]-1`** |
| 降级条件 | `a[c] <= a[p]` | `a[c] <= a[a[x-1]-2]` | `a[c] <= a[p]` |
| 回退位置 | 循环体内 | 循环外 `if (c == -1)` | 循环体内 |

本轮 pps4 **等于 11/1 原版**，不等于 v2。仓库里 `pps4.ts`（原版）与
`pps4_v2.ts`（11/7 宽扫描）并存，本轮不需要为它新增文件。

## 与四个已有变体的关系

把本轮 `Ex()` 与 weak / second / third / extremely weak 的 `Ex()` 归一化后比较，
四个都不同；`fourth` 是第五份实现，不是其中任何一个。
