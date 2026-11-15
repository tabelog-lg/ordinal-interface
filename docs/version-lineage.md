# ONP2 exe 程序版本谱系（V0 ~ V12）

> 原始依据：[`process-artifacts/scan-result-3.txt`](./process-artifacts/scan-result-3.txt)
> —— 用户提供的程序版本扫描结果（各 exe 的 hash、体积、出现在哪些发行包目录里）。
>
> **本文件的「口径」「总表」「V5 仅改名清单」「资料来源判定」四节逐字收录用户
> 2026-11-15 的总结，未改动**。后面的 §「PPS4 专章」是仓库侧补的实证与对应说明，
> 单独标注。
>
> PPS4 一族从引入到纠正的完整时间线另见 [`pps4-history.md`](./pps4-history.md)。

---

## 一、口径（用户原文）

- **实质新增**：新程序名 + 新 hash，且不是旧文件同 hash 改名。
- **同名实质更新**：同名文件 hash 变化。
- **改名同时更新**：旧名消失、新名接替，但 hash 也变了。
- **仅改名**：旧名消失、新名同 hash 接替，不算实质变化。
- **实质删除**：旧名消失且无同 hash 延续，也不是改名同时更新。

---

## 二、总表（用户原文）

| 版本 | 实质新增 | 同名实质更新 | 改名同时更新 | 仅改名（同 hash） | 实质删除 |
|---|---|---|---|---|---|
| V0 240403 | 初始基线 | — | — | — | — |
| V1 250203 | `Bashicu Matrix Stronf.exe` 44c2d8c；`Parented Bashicu Matrix 4.1.exe` 8769a24；`Parented Primitive Sequence System.exe` 1ba1fbd；`Parented Precedessor Sequence.exe` 8d665ba；`Ultimately Idealized 0-Y Sequence.exe` a2e190d；`序数记号协议2.txt` 36ce330 | `Parented Bashicu Matrix.exe` 1833274→4154807；`先打开序数界面，然后选择序数记号exe.txt` 0 B→36ce330 | 无 | 无 | 无 |
| V2 250313 | `Bashicu Matrix Upgradissimo.exe` 815f7ee；`Linear Eternally Lifting Sequence.exe` 6799dc9 | 无 | 无 | 无 | `Long Primitive Sequence.exe` 35c1c48 |
| V3 250316 | 无 | `Linear Eternally Lifting Sequence.exe` 6799dc9→250f9b9 | 无 | 无 | 无 |
| V4 250414 | `Bashicu Matrix 4.1.exe` 0ab5207 | 无 | 无 | 无 | `Parented Bashicu Matrix 4.1.exe` 8769a24 |
| V5 250425 | `BMS行延伸.exe` 831a6cf | 无 | `Bashicu Matrix Stronf.exe`→`BMS Stronf.exe`，44c2d8c→8b30976 | 见下方 V5 改名清单 | 无 |
| V6 250722 PPM1,2 | `Parented Predecessor Matrix.exe` f4d09ba | `Parented BMS.exe` 4154807→1c27c51 | `BMS行延伸.exe`→`BMS琛屽欢浼告棤ceiling.exe`，831a6cf→4b8f06b；`PPS.exe`→`Parented Predecessor Sequence.exe`，8d665ba→d9179ed | 无 | 无 |
| V7 250722 PPM2 | `Parented Predecessor Matrix 2.exe` 811075c；`Parented Predecessor Sequence 2.exe` 45b2a04 | `Parented Predecessor Matrix.exe` f4d09ba→9f0797d；`Parented Predecessor Sequence.exe` d9179ed→e41e891 | 无 | `BMS琛屽欢浼告棤ceiling.exe`→`BMS行延伸无ceiling.exe`，同为 4b8f06b | 无 |
| V8 250829 | `Coprime Sequence.exe` 0b7bf78；`Multiple Father Sequence System.exe` 710dcf8；`Parented Predecessor Matrix 00T.exe` 77d66ca；`Remainder Retention Sequence System.exe` 40c5511；`Residue Class Sequence.exe` b129f23 | 无 | 无 | 无 | 无 |
| V9 251202 | `Parented Predecessor Matrix 3.exe` a9b651a；`Parented Predecessor Sequence 3.exe` 5dd8fc2 | 无 | 无 | 无 | `Parented Predecessor Matrix 2.exe` 811075c；`Parented Predecessor Sequence 2.exe` 45b2a04 |
| V10 260509 PPS4 | `Parented Predecessor Sequence 4.exe` 81490ac | `Parented Predecessor Matrix 3.exe` a9b651a→d3a575c；`Parented Predecessor Sequence 3.exe` 5dd8fc2→bd457a5 | 无 | 无 | 无 |
| V11 260510 wPPS4,tPPS4,fPPS4 | `Parented Predecessor Sequence 4 fourth.exe` f7a90ab；`Parented Predecessor Sequence 4 third.exe` ecb517d；`Parented Predecessor Sequence 4 weak.exe` a83196a | 无 | 无 | 无 | 无 |
| V12 260510 ePPS4,sPPS4 | `Parented Predecessor Sequence 4 extremely weak.exe` 85d41f0；`Parented Predecessor Sequence 4 second.exe` 7bd2d86 | `Parented Predecessor Sequence 4.exe` 81490ac→d277a40；`Parented Predecessor Sequence 4 third.exe` ecb517d→0c81a80；`Parented Predecessor Sequence 4 weak.exe` a83196a→68026c4 | 无 | 无 | `Parented Predecessor Sequence 4 fourth.exe` f7a90ab |

---

## 三、V5 的仅改名清单（用户原文）

以下均为同 hash 改名，不算实质新增/删除：
`0-Y Sequence→0-Y`、`Ultimately Idealized 0-Y Sequence→0-Y超无提升`、`Bashicu Matrix 4.1→BM4.1`、`Bashicu Matrix Upgradissimo→BMS Upgradissimo`、`Hierarchial Increase Unit Notation→HIUN`、`Linear Eternally Lifting Sequence→LELS(ω进制阵)`、`Long Primitive Sequence System→LPrSS`、`Parented Bashicu Matrix→Parented BMS`、`Parented Primitive Sequence System→Parented PrSS`、`Parented Precedessor Sequence→PPS`、`Simplified Pair Sequence→PSS hydra`、`Simplified Primitive Sequence→KP hydra`、`Single Transfinity Ordinal Sequence→STOS`、`Simplified -2-Y Sequence→Simplified -2-Y`。

---

## 四、资料来源判定（用户原文，逐字）

> 我总结了我这里的程序版本（由那个扫描结果总结来的），上一轮我发的那些更新，
> 大部分基于V12，fPPS4基于V11，PPM2和PPS2基于V7；我无法判断最开始那一批
> 数量最多的都来自哪一个版本，反正这次更新就是对的了。
> 现在这里：pps4是V12版本，由11/1和11/15发送（见我发的文件内容）；
> pps4_v2是V11版本（错误代码），由11/7（大概是这时吧）发送。

**如实保留的两处不确定性**（仓库侧不替用户补全）：

- 首批数量最多的那批反编译产物（对应 27 个 C++ 记号）来自哪个版本，
  **无法判断**——文档里不要给它们编造版本号。
- `pps4_v2` 的发送时间用户写的是「11/7（大概是这时吧）」，是约数。

---

# 五、PPS4 专章（仓库侧补充，非用户原文）

## 5.1 三份反编译产物的实证比对

本轮归档的 [`process-artifacts/workspace-temp/`](./process-artifacts/workspace-temp/README.md)
里正好有三份可直接对照的 `Ex()` 原文。把三份 `Ex()` 按函数切出、归一化空白后比对：

| 来源 | 归档路径 | 降级扫描 | 判定 |
|---|---|---|---|
| **11/1** | `workspace-temp/01_decompiled_slices/fns/Parented Predecessor Sequence 4/10_Ex.c` | `for (c = a[x-1]-3; a[p]-1 <= c; c--)`，命中条件 `<=`，扫完没命中的回退**写在循环体内** | **V12 原版** |
| **11/7** | `workspace-temp/05_pps4_v2/pps4_v2_functions_excerpt.c` | `for (c = a[x-1]-3; -1 < c; c--)`，下界放宽到 0，回退移到循环外 `if (c == -1)` | **V11 宽扫描，错误代码** |
| **11/15** | `workspace-temp/06_pps_precpr_batch/exes/Parented Predecessor Sequence 4.exe.c` | `for (c = a[x-1]-3; a[p]-1 <= c; c--)`，回退在循环体内 | **V12，与 11/1 相同** |

实测结果：

- **11/1 ↔ 11/15**：两份 `Ex()` 各 51 行，归一化后**只差 3 行局部变量类型标注**
  （`undefined4` → `int`，Ghidra 版本差异），逻辑逐字相同。这就是用户说的
  「pps4 是 V12 版本，由 11/1 和 11/15 发送」。
- **11/1 ↔ 11/7**：差在降级扫描的三处（下界、回退位置、比较对象写法），
  属于实质规则差异。11/08 曾据此把宽扫描版扶正为 `pps4`，是**误判**。

## 5.2 与扫描结果里 exe hash 的对应

`scan-result-3.txt` 里 `Parented Predecessor Sequence 4.exe` 有两个版本：

| exe hash | 出现的发行包目录 | 对应总表 |
|---|---|---|
| `81490ac` | `260509 PPS4更新`、`260510 wPPS4,tPPS4,fPPS4` | V10 引入；V11 期间**未变** |
| `d277a40` | `260510 ePPS4,sPPS4` | V12 同名实质更新后的版本 |

也就是说 81490ac 在 V10、V11 两个包里都存在，V12 才被换掉。用户把 11/7 那份
归到 **V11**、把 11/1 与 11/15 两份归到 **V12**，是按「那一批变体所在的发行包」
来划分的；这份文档沿用该口径。若按 exe hash 严格追，V11 期间的 `pps4.exe`
仍是 V10 引入的 81490ac —— 两种说法不冲突，只是划分维度不同。

## 5.3 第三批 8 份 exe.c 的版本来源（用户判定 + 总表印证）

用户判定「大部分基于 V12，fPPS4 基于 V11，PPM2 和 PPS2 基于 V7」。总表恰好能
解释三处看起来矛盾的地方：

| 记号 | 总表里的经历 | 为什么 11/15 的 exe.c 里仍有它 |
|---|---|---|
| `pps4_fourth`（fPPS4） | V11 新增 `f7a90ab`，**V12 实质删除** | 11/15 第三批的 `Parented Predecessor Sequence 4 fourth.exe.c` 来自 **V11** 发行包，不是 V12；仓库按交付保留为独立记号 `pps4_fourth` |
| `pps2_precpr` / `ppm2_precpr` | V7 新增 `45b2a04` / `811075c`，**V9 实质删除** | 11/15 第三批的 `Parented Predecessor Sequence 2.exe.c` / `Parented Predecessor Matrix 2.exe.c` 基于 **V7**，名称与 `name0()` 对齐；这是第三批的真改动来源 |
| 4 个弱化变体（weak / second / third / extremely weak） | V11 引入 third / weak，V12 引入 second / extremely weak 并更新 third / weak | 11/15 第三批里的 4 份与 11/1 切片逻辑逐字相同，属「无实质变化」，见 [`pps-precpr-batch/01-diff-from-previous.md`](./pps-precpr-batch/01-diff-from-previous.md) |

> 结论按用户原话：**「反正这次更新就是对的了」** —— 以 11/15 第三批为最终口径，
> 不再保留 V11 宽扫描实现。首批那批数量最多的产物版本无法判定，文档不作推断。

## 5.4 仓库当前状态

| 项 | 状态 |
|---|---|
| `pps4` | V12，`DEC_SCAN_LE`（下界 `a[p]-1`、回退循环体内），`name` 无后缀 |
| 11/7 的 V11 宽扫描实现 | **已整体删除**：无 `pps4_v2.ts`、无 `DEC_SCAN_LE_WIDE`、无 C++ 基准、注册表无对应项 |
| `pps4_fourth` | 保留（V11 来源的独立变体，`DEC_SCAN_EQ_WIDE`），不是 V11 宽扫描版 |
| 注册表 | 33 个记号 / 35 个内置 |

完整时间线与四次状态变更见 [`pps4-history.md`](./pps4-history.md)。
