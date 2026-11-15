# 第三批 precpr 批次：落地状态与差异判定

> 本文件是**后加的导航层说明**。本目录其余 12 个文件（4 份 md、4 份 evidence、
> 4 个脚本）是用户 2026-11-15 交付的原始资料，**逐字归档、未改写**。
>
> **时效**：本文件记录第三批（11/15 第四轮）的落地过程，并在第五轮
> （同日稍后，删除 V11 错误代码、补发版本谱系）做了状态更新。带「第五轮」
> 标注的段落是最终状态，其余为第四轮当时的动作记录。
>
> 配套：[`../pps4-history.md`](../pps4-history.md)（PPS4 完整历史）、
> [`../version-lineage.md`](../version-lineage.md)（V0~V12 谱系）、
> [`../CHANGELOG.md`](../CHANGELOG.md)（逐轮改动清单）、
> [`../performance.md`](../performance.md)（11/08 性能优化，本轮完整保留）。

---

## 一、用户交付了什么

| 包（扩展名 `.txt`，实际是 ZIP） | 内容 |
|---|---|
| `docs-pps-precpr-batch.txt` | 本目录 12 个文件：逐份差异、三处新规则推导、集成注意事项、诊断脚本与原始输出 |
| `src-notations.txt` | `src/notations/` 40 个文件（含 `core/` 5 个），其中 4 个新记号、6 个本轮改过、其余为随包附带的旧版上下文 |

第四轮时用户明确了三件事：

1. **2026-11-08 把 `pps4_v2` 扶正为 `pps4` 是错误决定**——11/15 最新的
   `Parented Predecessor Sequence 4.exe.c` 回到了 11/1 原版（下界 `a[p]-1`）。
2. **任何代码不再「做 v2」**：`pps4` 必须是 11/1 原版；按当时交付包，
   11/7 那份宽扫描实现作为独立记号 `pps4_v2` 并存，不再冒充主记号。
3. **保留上一轮（11/08）的代码优化**：性能 A/B 组、展开树连续展开护栏、
   全记号测速工具与文档，一条都不能丢。

**第五轮追加**：用户明确「把 `pps4_v2` 删掉吧，我之前说了那是错误代码」，
并补发程序版本谱系（V0~V12）。于是 11/7 那份 V11 宽扫描实现被**整体删除**，
不再以任何形式保留。版本判定见 §二·2.3 与
[`../version-lineage.md`](../version-lineage.md)。

---

## 二、哪些是「真正不一样的」（逐文件判定）

把用户包的 40 个文件与落地前的仓库（`1f429127` + 11/08 性能轮）逐字节比对：

| 类别 | 数量 | 判定 |
|---|---|---|
| 用户包有、仓库无 | **4** | `ppm2_precpr.ts` / `pps2_precpr.ts` / `pps4_fourth.ts` / `pps4_v2.ts` — 第四轮全部按交付原样落地；**第五轮删除了 `pps4_v2.ts`**（V11 错误代码），其余 3 个保留 |
| 同名且逐字相同 | **20** | 不动 |
| 同名但内容不同 | **16** | 其中只有 **3 个是本轮真改动**，其余 **13 个是用户包较旧造成的回退差异** |

### 2.1 本轮真正落地的 3 个同名文件

| 文件 | 用户包新内容 | 处理 |
|---|---|---|
| `core/seq.ts`（11/15，10,950 B） | `DecMode` 加 `DEC_SCAN_EQ_WIDE: 5`；恢复 `DEC_SCAN_LE: 1`；导出 `ppsPrecpr()`；`ppsEx()` 加可选 `opts`（`precprMode` / `fourthMode`） | **合并**（见 §三），不是逐字覆盖 |
| `pps4.ts`（535 B） | 回到 11/1 原版 `DEC_SCAN_LE` | 按交付原样落地 |
| `index.ts`（11/15，2,869 B） | 注册表 30 → 34，加 4 条 import / 4 个注册项 | 按交付原样落地；第五轮删掉 1 条 → **33** |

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

### 2.3 第五轮追加：8 份 exe.c 的版本来源判定

用户 2026-11-15 第五轮给出（逐字）：

> 上一轮我发的那些更新，大部分基于V12，fPPS4基于V11，PPM2和PPS2基于V7；
> 我无法判断最开始那一批数量最多的都来自哪一个版本，反正这次更新就是对的了。
> 现在这里：pps4是V12版本，由11/1和11/15发送（见我发的文件内容）；
> pps4_v2是V11版本（错误代码），由11/7（大概是这时吧）发送。

| 记号 | 来源版本 | 说明 |
|---|---|---|
| `pps4`（本轮 `...4.exe.c`） | **V12** | 与 11/1 切片归一化后只差 `undefined4→int` 类型标注；正确口径 |
| 11/7 宽扫描实现 | **V11** | **错误代码，第五轮整体删除**；发送日期用户标为约数 |
| `pps4_fourth`（fPPS4） | **V11** | 总表 V12 里该 exe 被实质删除，但 11/15 第三批的 exe.c 里有它，按交付保留为独立记号 |
| `pps2_precpr` / `ppm2_precpr` | **V7** | 总表 V9 里这两个 exe 被实质删除，但 11/15 第三批的 exe.c 基于 V7 重新导出 |
| 4 个弱化变体 | 大部分 V12 | 与 11/1 切片逻辑逐字相同，属「无实质变化」，见 `01-diff-from-previous.md` |
| 首批数量最多的那批产物 | **无法判断** | 文档不推断版本号 |

完整总表与扫描原始结果见 [`../version-lineage.md`](../version-lineage.md)
与 [`../process-artifacts/scan-result-3.txt`](../process-artifacts/scan-result-3.txt)。

---

## 三、`core/seq.ts` 的合并策略（关键）

以用户 11/15 版为基准，重新补回仓库较新的 4 处内容：

| # | 补回内容 | 来源 |
|---|---|---|
| ① | `txar()` 的 `if (s === '0') return buf;` 零表达式特判 | 11/07 审查修正 A3 |
| ② | `seqLimit` / `seqLimitExact` / `seqLimitTwo` 的 0-based 修正 | 11/07 审查修正 A1 |
| ③ | `seqCompare` / `seqCompare1` 去掉多余的 502 元素数组 | 11/08 性能优化 A2 |
| ④ | 版本注释：`DEC_SCAN_LE` 是当前 `pps4` | 11/15 版本归位；第五轮补注「数值 4 的 V11 模式已删除」 |

用户交付版的新规则（`ppsPrecpr` / `opts` / `DEC_SCAN_EQ_WIDE` / `fourthMode`）
**全部保留**。`opts` 默认 `{}`，不传时 `ppsEx()` 的行为与旧版逐字相同——
已用同进程 A/B 验证（见 §五）。

> 因此 `src/notations/core/seq.ts` 不是用户交付版的逐字拷贝，这是本轮唯一
> 需要人工合并的文件。文件头注释里写明了合并来源。

---

## 四、配套改动（不在用户交付包内）

| 位置 | 第四轮动作 | 第五轮最终状态 |
|---|---|---|
| `src/engine/plugins.ts` | `NOTATION_NAMES` / `BUILTINS` 各加 4 条 | **各 3 条**（删 `pps4_v2`）；33 个复原记号 / 35 个内置 |
| `index.html` | 「其余 30 个记号」→ 34 | → **33** |
| `tests/verify_notations.mjs` | A7 改写、B 组两版期望值、C 组 30→34、D1 哈希 `1844714721`、新增 E 组；95 → 115 条 | **109 条**；A7 断言「V11 已从注册表彻底清除」、B 组只留 V12、D1 哈希 **`1857537815`**（33 记号） |
| `docs/restored/cpp/common.h` | 恢复 `DEC_SCAN_LE: 1` | 第五轮删掉 `DEC_SCAN_LE_WIDE` 枚举值与 `case` 分支，数值 4 留空号 |
| `docs/restored/cpp/notations/pps4.cpp` | 改回 `DEC_SCAN_LE` | 不变 |
| `docs/restored/cpp/notations/pps4_v2.cpp` | 从 11/7 归档副本恢复 | **第五轮删除**；当时 `cpp/notations/` 回到 30 个，第六/七轮补齐 3 个 precpr 基准后为 **33 个** |
| `docs/pps4-v2.md`、`docs/pps4-v2-changes/STATUS.md` | 状态改写为「两版并存」 | 第五轮改写为「V11 已删除」，并新建 [`../pps4-history.md`](../pps4-history.md) |
| 各导引文档 | 30 → 34 / 32 → 36 / 30 → 31 | **30 → 33 / 32 → 35 / 30 → 30**（C++ 基准数在第六/七轮再由 30 → **33**，见下） |

### C++ 基准：第六/七轮已补齐（33 个）

本节原写「3 个新记号暂无 C++ 基准、**不在交付范围**，不凭空编写」——那是
11/15 第四、五轮的事实。用户 11/15 第六/七轮补发了
`cpp-basis-3.zip.txt`，说明它们**当时就已写好并跑过 `make`，只是没随包发出**。
现已逐字落地：

| 新增 | 对应 TS 记号 |
|---|---|
| `docs/restored/cpp/notations/pps2_precpr.cpp` | `pps2_precpr.ts` |
| `docs/restored/cpp/notations/pps4_fourth.cpp` | `pps4_fourth.ts` |
| `docs/restored/cpp/notations/ppm2_precpr.cpp` | `ppm2_precpr.ts` |

`common.h` / `matrix_bms.h` / `main.cpp` / `Makefile` **一个字节未改**（三个文件
自包含，不依赖任何新增枚举）；`Makefile` 用 `wildcard`，无需登记。
`cpp/notations/` **30 → 33 个**，`make -j4` 退出码 0、`bin/` 33 个可执行。

**本仓库独立验证**：TS ⇄ 新 C++ 3610 条逐条对拍，只有 2 条不一致，全是
`type0("0")` 的已知框架差异（TS 判零、exe/C++ 判后继，11/07 审查修正 A3）；
命令 4 展开 1878 条 / 命令 3 / 命令 5 全部 **0 不一致**。用户交付包的更大规模
证据是 34978 条与 3920 条，均 0 不一致。全量比时另有两类框架差异（命令 1 的
1-based vs 0-based、零/后继 `fs` 短路返回原串）与 432 条 C++ 卡死（原程序不
校验输入定义域），都不是这 3 个 `.cpp` 的问题。逐项见
[`../process-artifacts/INTAKE-2026-11-15-delta.md`](../process-artifacts/INTAKE-2026-11-15-delta.md)。

`ppm2_precpr.cpp` 的 `precpr2()` 仍是**按语义直译**、未经源 exe 复核，限制见本文件 §六。

---

## 五、验证结果（第五轮最终值）

| 检查 | 结果 |
|---|---|
| **34 → 33 的同进程 A/B 快照** | 共同 **33 个记号输出逐字不变**，只有 `pps4_v2` 被移除 |
| 第四轮的原有 30 个记号快照 | 29 个逐字不变，只有 `pps4` 按预期回到 V12 原版 |
| 3 个新记号的展开与 `evidence/behavior-diff-*.txt` 逐条对照 | ✅ 12/12 一致 |
| `pps4` 的命令 4 在 C++ 复原版与 TS 两侧 | ✅ 逐条一致 |
| `tsc --noEmit` | 零错误 |
| `npm run verify` / `check-names` | 全通过 / **33 个名字 0 不一致** |
| `npm run verify:notations` | **109 / 109** |
| `npm run integration` | 33 个记号初始化 0 失败 |
| 前端 `main.ts` / `selftest.ts` esbuild 打包 | 通过 |
| `docs/restored/cpp && make` | **33 个可执行，0 错误**（第六/七轮补齐 3 个 C++ 基准后） |
| `npm run bench:notations` 全 33 记号 | **0 异常**（11/08 的连续展开护栏继续生效） |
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
`evidence/func-diff.txt`。三份 `Ex()` 原文现在都能在
[`../process-artifacts/workspace-temp/`](../process-artifacts/INTAKE-2026-11-15.md) 里直接查到。

---

## 七、复现

```bash
npm install
npm run verify:notations       # 109 条，含 A7 / B / E 组
npm run check-names            # 33 个名字 0 不一致
npm run bench:notations        # 全 33 记号测速
cd docs/restored/cpp && make   # 33 个 C++ 复原版
```

> 本目录 `01`~`04`、`evidence/`、`scripts/` 全部是用户 11/15 的原始交付，
> 其中路径、计数（31 / 33）与「两版并存」的描述是**第四轮当时状态**；
> 当前路径与计数请以本文件与 [`../pps4-history.md`](../pps4-history.md) 为准。
> C++ 基准数另于第六/七轮由 30 → **33**，见 §四 与
> [`../process-artifacts/INTAKE-2026-11-15-delta.md`](../process-artifacts/INTAKE-2026-11-15-delta.md)。
