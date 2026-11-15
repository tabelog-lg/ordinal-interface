# 状态提示（2026-11-15 第五轮更新）

> 本文件是**后加的导航层说明**；本目录其余文件是 2026-11-07 那轮修正的
> 历史快照，逐字保留、未改写。

## 当前状态（2026-11-15 第五轮之后）

用户最终判定：**本归档所述的 11/7 宽扫描实现属于 V11，是错误代码**。
正确的 `pps4` 是 V12（11/1 与 11/15 两份 exe.c 逐字相同）。仓库里的两次中间状态
（11/08 扶正为唯一 `pps4`、11/15 第四轮恢复为独立记号 `pps4_v2` 并存）**都已纠正**：

| 本归档（11/7 快照）的写法 | 当前状态 |
|---|---|
| 新增记号 `pps4_v2`，注册表 30 → 31 | **V11 整体删除**，注册表 **33**（另含第三批 3 个 precpr 记号） |
| `src/notations/pps4_v2.ts` | **已删除**；`src/notations/pps4.ts` 是 V12（`DEC_SCAN_LE`） |
| `docs/restored/cpp/notations/pps4_v2.cpp` | **已删除**；第五轮当时 `cpp/notations/` 回到 30 个，第六/七轮补齐 3 个 precpr 基准后为 **33 个** |
| TS `name = 'Parented Predecessor Sequence 4 (v2)'` | 不存在；`pps4` 的 `name` 无后缀 |
| `DecMode` 加 `DEC_SCAN_LE_WIDE: 4` | **枚举值与 `case` 分支都已删除**，数值 4 留空号；`DEC_SCAN_EQ_WIDE: 5` 只服务 `pps4_fourth` |
| 命令 5 / 注册表 / 内置总数 33 | 内置总数 **35**（2 + 33） |
| `changed-files/repo/src/notations/pps4_v2.ts` 等副本 | 仅为 11/7 当时的文件副本，**不代表任何当前代码** |

完整时间线见 [`../pps4-history.md`](../pps4-history.md)，版本谱系见
[`../version-lineage.md`](../version-lineage.md)，两版规则的技术对照见
[`../pps4-v2.md`](../pps4-v2.md)。

## 技术结论仍然成立

本归档里的**两版 `Ex()` 逐函数对照、546 条命令对拍的 53 条差异、以及
`txar()` 步进公式的推导**依然有效——它们记录的是两版规则本身，
与「哪一版叫 `pps4` / 哪一版该保留」无关。11/08 的替换清单也照实保留，
它记录的是当时（错误）的判定方向，不是当前状态。

## 复现脚本的路径前提（本轮已补齐）

[`scripts/ex_slice_diff.py`](./scripts/README.md) 依赖两份原文：

| 依赖 | 本轮之前 | 现在 |
|---|---|---|
| 11/1 旧版函数切片 `01_decompiled_slices/core/Parented Predecessor Sequence 4.core.c` | 不在本仓库 | [`../process-artifacts/workspace-temp/01_decompiled_slices/core/`](../process-artifacts/workspace-temp/01_decompiled_slices/core/) |
| 11/7 新版 exe.c 的函数区摘录 | 不在本仓库 | [`../process-artifacts/workspace-temp/05_pps4_v2/pps4_v2_functions_excerpt.c`](../process-artifacts/workspace-temp/05_pps4_v2/pps4_v2_functions_excerpt.c) |

用户 2026-11-15 第五轮把两个工作区临时文件集发过来了，本体已逐字归档
（见 [`../process-artifacts/INTAKE-2026-11-15.md`](../process-artifacts/INTAKE-2026-11-15.md)），
不再需要「把临时包放回工作区」。11/1 那份完整 exe.c 仍已被 11/7 版覆盖，
包里的函数切片 / 摘录是唯一留存的原文。

> 目录名与 `01`~`04` 的标题保留「v2 / 另一版本」等字样，是为了与
> 11/7 的原始交付一致；请按本文件理解其时效性，不要按归档里的路径去找代码。
