# 状态提示（2026-11-15 更新）

> 本文件是**后加的导航层说明**；本目录其余文件是 2026-11-07 那轮修正的
> 历史快照，逐字保留、未改写。

## 当前状态（2026-11-15 第三批之后）

11/08 曾把本归档所述的 11/7 宽扫描实现「扶正为唯一 `pps4`」并删除 11/1 原版，
**那是错误决定**。用户 11/15 提供的最新反编译产物里
`Parented Predecessor Sequence 4.exe.c` 回到了 11/1 原版。现已归位：

| 本归档（11/7 快照）的写法 | 当前状态（11/15） |
|---|---|
| 新增记号 `pps4_v2`，注册表 30 → 31 | `pps4`（原版）与 `pps4_v2`（宽扫描）**并存**，注册表 **34** |
| `src/notations/pps4_v2.ts` | 存在，作为独立记号；`src/notations/pps4.ts` 装的是 11/1 原版 |
| `docs/restored/cpp/notations/pps4_v2.cpp` | 已从本归档的 `changed-files/` 副本恢复进 `cpp/notations/` |
| TS `name = 'Parented Predecessor Sequence 4 (v2)'` | 仍是该独立记号的 `name`；`pps4` 的 `name` 无后缀 |
| `DecMode` 加 `DEC_SCAN_LE_WIDE: 4`，与 `DEC_SCAN_LE` 并存 | 两者确实并存，另加 `DEC_SCAN_EQ_WIDE: 5`（`pps4_fourth`） |
| 命令 5 / 注册表 / 内置总数 33 | 内置总数 **36**（2 + 34） |
| `changed-files/repo/src/notations/pps4_v2.ts` 等副本 | 仅为当时的文件副本；当前 `pps4_v2.ts` 是用户 11/15 交付版 |

## 技术结论仍然成立

本归档里的**两版 `Ex()` 逐函数对照、546 条命令对拍的 53 条差异、以及
`txar()` 步进公式的推导**依然有效——它们记录的是两版规则本身，
与「哪一版叫 `pps4`」无关。当前版本关系见
[`../pps4-v2.md`](../pps4-v2.md)，第三批资料见
[`../pps-precpr-batch/`](../pps-precpr-batch/README.md)。

## 复现脚本的路径前提

[`scripts/ex_slice_diff.py`](./scripts/README.md) 依赖工作区临时包里的旧版函数切片
`01_decompiled_slices/core/Parented Predecessor Sequence 4.core.c`，
以及 11/7 新版 `Parented Predecessor Sequence 4.exe.c`。两者都**不在本仓库**
（清单见 [`../process-artifacts/README.md`](../process-artifacts/README.md)），
跑之前需要按该文档把临时包放回工作区。

> 目录名与 `01`~`04` 的标题保留「v2 / 另一版本」等字样，是为了与
> 11/7 的原始交付一致；请按本文件理解其时效性，不要按归档里的路径去找代码。
