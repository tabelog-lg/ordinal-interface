# 2026-11-15（第六、七轮）：增量材料入库说明

> **2026-11-21 状态更新**：`07_` 增量与其它临时文件本体已移出仓库，统一整理进
> 随附的《临时文件全量整理》包。下文归档路径是当时状态。

> 用户本轮发来两个文件，都是**扩展名 `.txt`、实际是 ZIP**：
> `cpp-basis-3.zip.txt`（4 个文件）与
> `ordinal-interface-temp-files-delta.zip.txt`（13 个文件）。
> 本文件说明它们落在哪里、改了什么、以及**更正了此前哪几处"暂无 / 不在本仓库"的说法**。

---

## 一、两份原始说明（逐字归档，未改写）

| 原文 | 归档位置 |
|---|---|
| `cpp-basis-3.zip.txt` 里的 `README.md`（5,539 B） | [`cpp-basis-3-README.md`](./cpp-basis-3-README.md) |
| `ordinal-interface-temp-files-delta.zip.txt` 顶层 `README.md`（4,088 B） | [`temp-files-delta-README.md`](./temp-files-delta-README.md) |

> 这两份是**原包内视角**写的，其中「远端 `main` 是 646 文件 / 30 个 C++ 基准」
> 是第六、七轮当时的状态；本仓库落地 3 个 `.cpp` 后已变成 33 个 C++ 基准。
> 当前状态以本文件与 [`../restored/cpp/README.md`](../restored/cpp/README.md) 为准。

---

## 二、`cpp-basis-3`：3 个 C++ 复原基准（**已落地为可编译代码**）

这是本轮唯一的**代码改动**，不是纯文档。此前
[`../pps-precpr-batch/STATUS.md`](../pps-precpr-batch/STATUS.md) §四写过
「用户 11/15 的两个包只含 TS 源码与文档，这 3 个 C++ 基准不在交付范围，
不凭空编写」——用户说明它们**当时就已写好并跑过 `make`，只是没随包发出**，现补上。

| 新增文件 | 对应 TS 记号 | `name0()` |
|---|---|---|
| `docs/restored/cpp/notations/pps2_precpr.cpp` | `src/notations/pps2_precpr.ts` | `Parented Predecessor Sequence 2 (precpr)` |
| `docs/restored/cpp/notations/pps4_fourth.cpp` | `src/notations/pps4_fourth.ts` | `fourth weak Parented Predecessor Sequence 4` |
| `docs/restored/cpp/notations/ppm2_precpr.cpp` | `src/notations/ppm2_precpr.ts` | `Parented Predecessor Matrix 2 (precpr)` |

**三个文件逐字按交付落地**，`common.h` / `matrix_bms.h` / `main.cpp` / `Makefile`
一个字节未改——它们都是自包含实现，只调用框架里已有的函数，不依赖任何新增枚举
（包括第五轮删掉的 `DEC_SCAN_LE_WIDE` 与只服务 `pps4_fourth` 的 `DEC_SCAN_EQ_WIDE`）。
`Makefile` 用 `$(wildcard notations/*.cpp)`，无需登记。

> `pps4_fourth.cpp` 头注释里的「同 `pps4_v2` 但用 `==` 而非 `<=`」是 11/15 交付时
> 的写法，逐字保留。仓库里早已没有 `pps4_v2` 记号或 C++ 基准，见
> [`../pps4-history.md`](../pps4-history.md)。

### 本仓库内的独立验证（不照抄交付包的数字）

| 检查 | 结果 |
|---|---|
| `make -j4`（`g++ -O2 -std=c++17 -Wall`） | 退出码 0，`notations/*.cpp` **30 → 33**，`bin/` **33 个可执行**；警告仅 3 条 `ppm*.cpp` 的 `static int *base` 未使用（远端原有） |
| 三个 `name0()` 与 TS `NOTATION_NAMES` | 握手输出逐字一致 |
| **TS ⇄ 新 C++ 逐条对拍**（本仓库语料，3610 条） | **不一致 2 条**，全部是 `type0("0")`：TS 判零（`1`）、C++/exe 判后继（`2`），属 11/07 审查修正确定的框架层差异，现有 30 个 C++ 复原版同样如此 |
| 其中命令 4 展开 | **1878 条，0 不一致** |
| 其中命令 3 `pred` / 命令 5 `compare0` | 806 条 / 120 条，**均 0 不一致**（命令 5 按协议 `1/2/0` ↔ TS boolean 归一后比对） |
| 命令 4 中 C++ 卡死 | **78 条**，全是多列矩阵列数不齐 / 末行退化，原 exe 不校验定义域、C++ 忠实复原所以同样卡住；TS 侧有 11/07 护栏能返回 |

对拍语料：序列长度 1..4、值 0..3 全组合（340 个），矩阵 2~4 行 × 1~3 列
（126 个）；仅对 TS `typeOf === '3'` 的极限表达式比命令 4（避开零/后继 `fs` 短路差异）。
用户交付包里另有更大规模的对拍证据（34978 条 / 3920 条，均 0 不一致），见 §三。

**两类已知框架差异**（不是这 3 个 cpp 的问题，写在这里供判读）：

1. 命令 1 `fsLimit`：C++/exe 是 1-based，本仓库 TS 统一 0-based（11/07 审查修正 A1）。
2. 零 / 后继表达式的 `fs`：本仓库 TS 返回原表达式（A4 组，保护 `firstExceeding`
   谓词单调性），C++ 忠实按 exe 展开。

### 沿用交付包的可靠性限制

`ppm2_precpr.cpp` 的 `precpr2()` 是对 Ghidra 输出的**按语义直译**——反编译里
`local_14` 未初始化、`local_4d8[]` 索引可能越界，属不可靠区域。上面的对拍只能
证明它与本仓库 TS 逐条一致，**不能证明与原始 exe 逐字节一致**；这一支没有源 exe
复核过。若日后拿到 exe，优先用命令 4 在 `c0 >= 1` 的输入上验证。

---

## 三、`ordinal-interface-temp-files-delta`：第七节增量归档

按交付包 README 的建议，把 `07_cpp_basis_and_remote_audit/` 整目录并入第五轮
已归档的 `临时文件全量整理/`（原 405 个 → **417 个文件**）：

```
docs/process-artifacts/临时文件全量整理/07_cpp_basis_and_remote_audit/
├── README.md                    逐项说明、复跑依赖、排除项（原包内视角，逐字）
├── scripts/          5 个      remote_snapshot_audit.py + 4 个 cpp_basis_*.cjs
└── evidence/         6 份      remote-snapshot.txt / full-diff.txt /
                                limit-filtered.txt / multicol-chunked*.txt /
                                multicol-precise.txt
```

`07/README.md` 逐字保留，其中「合并后 405 + 11 = 416」是按它自己的口径
（11 个文件 = 5 脚本 + 6 输出，`README.md` 算「说明」不算「文件」）；
按文件系统条目数则是 **417**（多算目录内那份 README）。两种说法不冲突。

两轮做了什么：

| 轮次 | 内容 | 关键证据 |
|---|---|---|
| 第六轮「再看一下远端情况」 | codeload 下载 `main` 快照（commit `7d023f62dd957147b6b6373eb45a5912dddda636`），逐文件清点 | `evidence/remote-snapshot.txt`：736 条目 / 646 文件、33 个记号（无 `pps4_v2`）、30 个 C++ 基准（无 `pps4_v2.cpp`）、真实 exe 对拍 26 记号 / 5626 条 |
| 第七轮「补 3 个 C++ 基准」 | 3 个 `.cpp` 实编译 + ⇄ TS 逐条对拍 | `full-diff.txt` 5267 条差异（归因后只有两类框架差异）→ `limit-filtered.txt` **34978 条 0 不一致**；`multicol-precise.txt` **3920 条比对 / 432 条 C++ 卡死 / 0 不一致** |

**快照与本仓库的关系**：`7d023f6` 的 646 文件就是第五轮交付包推上远端后的状态
（`process-artifacts/` 448 个文件、33 记号、30 个 C++ 基准）。本轮落地 3 个 `.cpp`
后，`cpp/notations/` 变成 33 个，仓库文件数 646 → **664**（3 个 `.cpp` + 12 个 `07_` 文件 + 3 份新增说明）。

### 复跑依赖（未随包交付）

`07/scripts/*.cjs` 硬编码 `cpp_verify/bin/{...}` 与 `ts_verify/index.cjs`，
都是编译产物，按既定口径不打包。重建步骤写在
`临时文件全量整理/07_cpp_basis_and_remote_audit/README.md`（见随附《临时文件全量整理》包）
的「复跑依赖」一节。`remote_snapshot_audit.py` 只依赖下载的 `remote_main.zip`（缓存，未收）。

### 明确未收录

下载缓存 `remote_main.zip`（1.1 MB）、远端内容副本（`remote_snapshot/` /
`remote_full/` / `remote_key/` / `remote_clean/`）、工程文件副本（`cpp_verify/` /
`ts_verify/`）、编译产物（`cpp_verify/bin/` / `ts_verify/index.cjs`）、
已单独交付的 `cpp-basis-3.zip` 本体、以及若干内联 heredoc 中间态。
清单见 [`temp-files-delta-README.md`](./temp-files-delta-README.md)。

---

## 四、本轮更正的「暂无 / 不在本仓库」说法

| 位置 | 原说法 | 改为 |
|---|---|---|
| [`../pps-precpr-batch/STATUS.md`](../pps-precpr-batch/STATUS.md) §四 | 3 个新记号「暂无 C++ 基准」「不凭空编写」，`cpp/notations/` 30 个 | **33 个已齐**，逐字落地、实编译与对拍结果 |
| [`../restored/README.md`](../restored/README.md) / [`../restored/cpp/README.md`](../restored/cpp/README.md) / `cpp/Makefile` | 30 个 C++ 复原版 | **33 个** |
| 根 [`../../README.md`](../../README.md) / [`../README.md`](../README.md) 目录树 | `cpp/ 30 个`、第三批 3 个暂无 C++ 基准 | **33 个**、删除「暂无」 |
| [`README.md`](./README.md) 总索引 | 只登记 405 + 36 + 扫描结果 | 补 `07_` 节、两份原文与 delta 入库说明 |
| [`../pps4-history.md`](../pps4-history.md) §五 | `cpp/notations/` 回到 30 个 | 加时效注记：第五轮是 30，第六/七轮补齐 3 个 precpr 基准后为 33（与 `pps4_v2` 无关） |

所有历史归档原件（11/7 快照、第三批 12 份、`reviews/`、第五轮 4 份说明）仍**逐字未改写**，
只在导航层加状态说明。

---

## 五、复现

```bash
cd docs/restored/cpp && make -j4        # 33 个可执行，退出码 0
cd ../../../
python tools/crosscheck.py --exe-dir docs/restored/cpp/bin --exe-ext "" --exe-by-id \
  --only pps2_precpr,pps4_fourth,ppm2_precpr
```

> `tools/crosscheck.py` 默认按 exe 的 1-based 命令 1 取语料，与本仓库 TS 的
> 0-based 会有一格偏移；判读按
> [`../IMPLEMENTATION-NOTES.md`](../IMPLEMENTATION-NOTES.md) §1 第 3 项的口径处理。
> 本目录所有文件不参与构建、不被任何测试引用，想只保留工程可整体忽略。
