# 第三批 precpr 批次：落地状态与差异判定

> 本文件是**后加的导航层说明**。本目录其余 12 个文件（4 份 md、4 份 evidence、
> 4 个脚本）是用户 2026-11-15 交付的原始资料，**逐字归档、未改写**。
> 配套：[`../pps4-v2.md`](../pps4-v2.md)（PPS4 两版关系）、
> [`../CHANGELOG.md`](../CHANGELOG.md)（本轮完整改动清单）、
> [`../performance.md`](../performance.md)（上一轮性能优化，本轮完整保留）。

---

## 一、用户交付了什么

| 包（扩展名 `.txt`，实际是 ZIP） | 内容 |
|---|---|
| `docs-pps-precpr-batch.txt` | 本目录 12 个文件：逐份差异、三处新规则推导、集成注意事项、诊断脚本与原始输出 |
| `src-notations.txt` | `src/notations/` 40 个文件（含 `core/` 5 个），其中 4 个新记号、6 个本轮改过、其余为随包附带的旧版上下文 |

用户同时明确了三件事：

1. **2026-11-08 把 `pps4_v2` 扶正为 `pps4` 是错误决定**——11/15 最新的
   `Parented Predecessor Sequence 4.exe.c` 回到了 11/1 原版（下界 `a[p]-1`）。
2. **任何代码不再「做 v2」**：`pps4` 必须是 11/1 原版；11/7 那份宽扫描实现
   按用户交付包作为**独立记号 `pps4_v2`** 并存，不再冒充主记号。
3. **保留上一轮（11/08）的代码优化**：性能 A/B 组、展开树连续展开护栏、
   全记号测速工具与文档，一条都不能丢。

---

## 二、哪些是「真正不一样的」（逐文件判定）

把用户包的 40 个文件与落地前的仓库（`1f429127` + 11/08 性能轮）逐字节比对：

| 类别 | 数量 | 判定 |
|---|---|---|
| 用户包有、仓库无 | **4** | `ppm2_precpr.ts` / `pps2_precpr.ts` / `pps4_fourth.ts` / `pps4_v2.ts` — 全部按交付原样落地 |
| 同名且逐字相同 | **20** | 不动 |
| 同名但内容不同 | **16** | 其中只有 **3 个是本轮真改动**，其余 **13 个是用户包较旧造成的回退差异** |

### 2.1 本轮真正落地的 3 个同名文件

| 文件 | 用户包新内容 | 处理 |
|---|---|---|
| `core/seq.ts`（11/15，10,950 B） | `DecMode` 加 `DEC_SCAN_EQ_WIDE: 5`；恢复 `DEC_SCAN_LE: 1`；导出 `ppsPrecpr()`；`ppsEx()` 加可选 `opts`（`precprMode` / `fourthMode`） | **合并**（见 §三），不是逐字覆盖 |
| `pps4.ts`（535 B） | 回到 11/1 原版 `DEC_SCAN_LE` | 按交付原样落地 |
| `index.ts`（11/15，2,869 B） | 注册表 30 → 34，加 4 条 import / 4 个注册项 | 按交付原样落地 |

### 2.2 13 个「看起来不同、其实不该覆盖」的文件

用户包这批顶层记号文件的时间戳是 11/07 21:14（早于 11/07 15:52 UTC 的
审查修正提交），`core/{bms,matrix,notation}.ts` 甚至是 11/01 12:13 的第一版。
直接覆盖会**回退**掉两类已经验证过的改动：

| 回退项 | 涉及文件 |
|---|---|
| 11/07 审查修正：`"0"` 零表达式特判、`fsLimit` 统一 0-based、零/后继 `fs` 短路、死循环护栏、互素判定改 gcd、两位数解析 | `core/seq.ts`（部分）、`core/notation.ts`、`core/matrix.ts`、`coprime.ts`、`kp_hydra.ts`、`lels.ts`、`lprss.ts`、`ppm00t.ts`、`pss_hydra.ts`、`remainder_retention.ts`、`stos.ts`、`zero_y.ts` |
| 11/08 性能优化：`matrixCompare` 去 slice、`txma` 线性快路径、`matrixParse` 合并解析、`pm` 按需重置（`usePm`）、`bmsPar/bmsAsmt` 去 `fill(0)` | `core/matrix.ts`、`core/notation.ts`、`core/bms.ts`、`zero_y.ts`、`zero_y_super_non_lifting.ts` |

**这些文件保持仓库现有版本，一个字节都没动。** 用户文档 `03-integration-notes.md`
说「其余 31 个记号文件一个字节都没动」，指的是用户自己 11/7 的基线；本仓库在
那之后多了两轮修正与优化，所以不能照字面直接拷贝。

---

## 三、`core/seq.ts` 的合并策略（关键）

以用户 11/15 版为基准，重新补回仓库较新的 4 处内容：

| # | 补回内容 | 来源 |
|---|---|---|
| ① | `txar()` 的 `if (s === '0') return buf;` 零表达式特判 | 11/07 审查修正 A3 |
| ② | `seqLimit` / `seqLimitExact` / `seqLimitTwo` 的 0-based 修正 | 11/07 审查修正 A1 |
| ③ | `seqCompare` / `seqCompare1` 去掉多余的 502 元素数组 | 11/08 性能优化 A2 |
| ④ | 版本注释：`DEC_SCAN_LE` 是当前 `pps4`，`DEC_SCAN_LE_WIDE` 是独立记号 `pps4_v2` | 11/15 版本归位 |

用户交付版的新规则（`ppsPrecpr` / `opts` / `DEC_SCAN_EQ_WIDE` / `fourthMode`）
**全部保留**。`opts` 默认 `{}`，不传时 `ppsEx()` 的行为与旧版逐字相同——
已用同进程 A/B 验证（见 §五）。

> 因此 `src/notations/core/seq.ts` 不是用户交付版的逐字拷贝，这是本轮唯一
> 需要人工合并的文件。文件头注释里写明了合并来源。

---

## 四、配套改动（不在用户交付包内）

| 位置 | 改动 |
|---|---|
| `src/engine/plugins.ts` | `NOTATION_NAMES` 加 4 条、`BUILTINS` 加 4 条（用户文档给了 3 条，第 4 条是恢复的 `pps4_v2`） |
| `index.html` | 「其余 30 个记号」→ 34 |
| `tests/verify_notations.mjs` | A7 改写为版本归位；B 组把两版 PPS4 期望值分别固化在 `pps4` / `pps4_v2`；C 组 30 → 34；D1 快照哈希重算为 `1844714721`；新增 E 组 12 条展开用例 + 3 条差异断言 + 4 条名字断言。**95 → 115 条** |
| `docs/restored/cpp/common.h` | 恢复 `DEC_SCAN_LE: 1` 与 default 分支里的 `DEC_SCAN_LE` 判定；注释标明 `LE_WIDE` 归 `pps4_v2` |
| `docs/restored/cpp/notations/pps4.cpp` | 改回 `DEC_SCAN_LE` |
| `docs/restored/cpp/notations/pps4_v2.cpp` | 从 `pps4-v2-changes/changed-files/cpp/` 的 11/7 副本恢复（Makefile 用通配符，自动纳入） |
| `docs/pps4-v2.md`、`docs/pps4-v2-changes/STATUS.md` | 状态改写：11/08 扶正是误判，11/15 两版并存 |
| 各导引文档 | 计数 30 → 34（复原记号）/ 32 → 36（内置）/ 30 → 31（C++ 复原版） |

### C++ 基准的覆盖限制（如实说明）

用户 11/15 的两个包**只含 TS 源码与文档**，第三批 3 个新记号的 C++ 复原版
（`pps2_precpr.cpp` / `pps4_fourth.cpp` / `ppm2_precpr.cpp`）**不在交付范围**。
本仓库 `docs/restored/cpp/notations/` 现有 **31 个**文件（原 30 + 恢复的
`pps4_v2.cpp`），没有为 3 个新记号凭空编写 C++ 基准——那样会与「exe 反编译
产物」的性质混淆。若日后拿到对应 `.cpp`，按同样套路补进 `notations/` 即可
（`Makefile` 用 `wildcard`，无需登记）。

---

## 五、验证结果

| 检查 | 结果 |
|---|---|
| **原有 30 个记号的输出快照**（8 语料 × `typeOf`/`pred`/`fs(0..3)` + 64 组 `less`） | **29 个逐字不变，只有 `pps4` 按预期回到 11/1 原版** |
| 4 个新增/恢复记号的展开与 `evidence/behavior-diff-*.txt` 逐条对照 | ✅ 12/12 一致 |
| `pps4` / `pps4_v2` 的命令 4 在 C++ 复原版与 TS 两侧 | ✅ 逐条一致（6/6） |
| `tsc --noEmit` | 零错误 |
| `npm run verify` / `check-names` | 全通过 / **34 个名字 0 不一致** |
| `npm run verify:notations` | **115 / 115** |
| `npm run integration` | 34 个记号初始化 0 失败 |
| 前端 `main.ts` / `selftest.ts` esbuild 打包 | 通过 |
| `npm run bench:notations` 全 34 记号 | **0 异常**（11/08 的连续展开护栏继续生效） |
| 仓库内文件名全 ASCII / 导引文档相对链接 | 0 个非 ASCII / 0 个失效 |

### 一处已知差异（不是实现错误）

`evidence/behavior-diff-seq.txt` 里 `pps4_fourth` 对
`4 1 0,0,0,0,0` 给 `0,0,0,0`；本仓库给 `0,0,0,0,0`（原串）。
原因：本仓库 `SeqNotation.fs()` 有 11/07 审查修正的「零/后继 `fs` 短路」
（A4 组），对后继序数直接返回原表达式，避免产出负数/空串并保护序数尺
`firstExceeding` 的谓词单调性。用户那套独立工程没有这个短路。
`tests/verify_notations.mjs` 的 E4 把这一行为固化为断言，并注明来源。

---

## 六、沿用原文档的限制说明

`README.md` / `02-new-rules.md` 已写明：`ppm2_precpr.ts` 里的
`matPrecpr2()` 是对 Ghidra 输出（`local_14` 未初始化、`local_4d8[]` 可能越界）
的**按语义直译**，只能保证与用户提供的 C++ 复原版逐条一致，
**不能保证与原始 exe 逐字节一致**。本轮没有源 exe 可跑，未对这一支做额外
复核；若日后拿到 exe，优先用命令 4 在 `c0 >= 1` 的输入上验证。

其余三个新记号（PPS2 precpr / PPS4 fourth）与 5 份无实质变化的 pps4 家族
exe.c 的归一化逐函数对照，见 `01-diff-from-previous.md` 与
`evidence/func-diff.txt`。

---

## 七、复现

```bash
npm install
npm run verify:notations       # 115 条，含 A7 / B / E 组
npm run check-names            # 34 个名字 0 不一致
npm run bench:notations        # 全 34 记号测速
cd docs/restored/cpp && make   # 31 个 C++ 复原版
```

> 本目录 `01`~`04`、`evidence/`、`scripts/` 全部是用户 11/15 的原始交付，
> 其中路径、计数（31 / 33）与「两版并存」的描述是**当时状态**；
> 当前路径与计数请以本文件为准。
