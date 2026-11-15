# 过程性资料总索引

> 本目录收录项目进行期间产生的**说明性文档**、工作区临时文件清单，
> 以及 **2026-11-15 第五轮起两个临时文件集与版本扫描结果的本体**
> （第六/七轮又补了 `07_cpp_basis_and_remote_audit/` 增量）。
> 它们回答的是「复原时依据了哪些中间材料、哪些东西已经不在了」，
> 与 [`../README.md`](../README.md) 里的正式文档互补。
>
> **本目录不参与构建，也不被任何测试引用。** 想只保留工程，可整体忽略。

---

## 〇、第五轮入库（2026-11-15，先看这个）

### 第六/七轮增量（同日稍后）

用户又发来两个包：`cpp-basis-3.zip.txt`（4 个文件）与
`ordinal-interface-temp-files-delta.zip.txt`（13 个文件）。前者是**代码**，
后者是**过程材料**：

| 内容 | 落地 / 归档位置 |
|---|---|
| 3 个 C++ 复原基准 `pps2_precpr.cpp` / `pps4_fourth.cpp` / `ppm2_precpr.cpp` | 已落地到 [`../restored/cpp/notations/`](../restored/cpp/README.md)，`cpp/notations/` **30 → 33**，`make -j4` 产出 33 个可执行 |
| 两份原始说明（`cpp-basis-3` 的 `README.md`、delta 顶层 `README.md`） | [`cpp-basis-3-README.md`](./cpp-basis-3-README.md)、[`temp-files-delta-README.md`](./temp-files-delta-README.md)（逐字） |
| `07_cpp_basis_and_remote_audit/`（12 文件：目录 README + 5 脚本 + 6 份原始输出） | [`workspace-temp/07_cpp_basis_and_remote_audit/`](./workspace-temp/07_cpp_basis_and_remote_audit/README.md) |
| 本轮入库说明与独立验证结果 | [`INTAKE-2026-11-15-delta.md`](./INTAKE-2026-11-15-delta.md) |

`workspace-temp/` 从 405 → **417 个文件**；本目录合计 **463 个文件**。
第六轮的远端快照审计（commit `7d023f6`，646 文件）与第七轮的 C++⇄TS 对拍
（34978 条 / 3920 条均 0 不一致）证据都在 `07_/evidence/`。



此前本文件写着「**这里只有说明，没有过程产物本体**」——**这句话已经过时**。
用户第五轮把两个临时文件集与一份扫描结果发过来了，本体逐字归档：

| 包 / 文件 | 条目数 | 归档位置 |
|---|---|---|
| `ordinal-interface-temp-files.txt`（实际是 ZIP） | **405** | [`workspace-temp/`](./workspace-temp/README.md) |
| `审查过程临时文件.txt`（实际是 ZIP） | **36** | [`review-temp/`](./review-temp/README.md) |
| `扫码结果3.txt`（纯文本 19,351 B） | 1 | [`scan-result-3.txt`](./scan-result-3.txt) |

逐项说明见 [`INTAKE-2026-11-15.md`](./INTAKE-2026-11-15.md)。
两个包内自带的说明文档是**原包内视角**写的（路径指向原 ZIP、含当时正确但现已
过时的「不在本仓库」表述），一律原样保留，由本文件与 `INTAKE` 给出当前状态。

`workspace-temp/` 是此前 383 条目版本的**扩展版**：多了
`06_pps_precpr_batch/` 22 个文件（11/15 第三批的 8 份 exe.c、9 个诊断脚本、
4 份原始输出与目录 README）。

**最关键的三份 PPS4 原文**（[`../pps4-history.md`](../pps4-history.md) 的实证依据）：

```
workspace-temp/01_decompiled_slices/fns/Parented Predecessor Sequence 4/10_Ex.c   ← 11/1，V12
workspace-temp/05_pps4_v2/pps4_v2_functions_excerpt.c                            ← 11/7，V11（错误代码）
workspace-temp/06_pps_precpr_batch/exes/Parented Predecessor Sequence 4.exe.c     ← 11/15，V12
```

`scan-result-3.txt` 是用户 V0~V12 版本谱系的原始依据，总表逐字收录在
[`../version-lineage.md`](../version-lineage.md)。

---

## 一、此前的来源包与 4 份原件

三个扩展名 `.txt`、实际是 ZIP（`PK\x03\x04`）的包，是上一轮整理工作区时打包的：

| 包 | 条目数 | 性质 | 本仓库收录了什么 |
|---|---|---|---|
| `ordinal-interface-temp-files.txt` | 383（第五轮更新为 405） | 反编译切片 + 废弃草稿 + 漏删探针 + 重建的诊断脚本 + PPS4 v2 临时材料 | 4 份说明文档中的 3 份（下方 ①②③）；**第五轮起本体也全部入库** |
| `pps4-v2-changes.txt` | 22 | **PPS4 两版对照的历史归档**（11/7 快照） | 全量落在 [`../pps4-v2-changes/`](../pps4-v2-changes/README.md)，另加 [`STATUS.md`](../pps4-v2-changes/STATUS.md) |
| `workspace-extras.txt` | 322 | 交付物副本 + 下载缓存 + 远端仓库快照 | 说明文档 ④ |

### 本目录原有的 4 份原件（原包内视角，逐字保留）

| 文件 | 原包内位置 | 内容 |
|---|---|---|
| [`temp-files.md`](./temp-files.md) | `temp/README.md` | 383 个条目的逐项说明：27 个 `.core.c`、338 个按函数切片、废弃草稿、`lels_probe.mjs`、`04_diagnostics_rebuilt/`、`05_pps4_v2/`；以及「明确没有收录的」清单 |
| [`diagnostics-rebuilt.md`](./diagnostics-rebuilt.md) | `temp/04_diagnostics_rebuilt/README.md` | 6 个重建诊断脚本的用途与跑法、`lels_orig_patched.cpp` 的两个坑（必须 `-O0`、`cc` 未初始化）、以及「没有重建的」清单 |
| [`pps4-v2-temp.md`](./pps4-v2-temp.md) | `temp/05_pps4_v2/README.md` | PPS4 v2 那轮的中间文件；**文末有 2026-11-15 补注**，说明切片已入库、版本判定已变 |
| [`workspace-extras.md`](./workspace-extras.md) | `extras/README.md` | 交付物副本、两个 tarball 缓存、两份远端快照（`ghrepo` / `ghrepo2`）的差异，以及已删除且无法恢复的临时文件清单 |

> 这 4 份文中路径指向原 ZIP 的目录结构，不是本仓库路径。本文件是它们的导航层。

---

## 二、过程产物：现在在哪 / 仍找不回什么

### 已入库（第五轮）

| 类别 | 原包内路径 | 数量 | 现在的位置 |
|---|---|---|---|
| Ghidra 反编译核心切片 | `temp/01_decompiled_slices/core/` | 27 个 `*.core.c` | [`workspace-temp/01_decompiled_slices/core/`](./workspace-temp/01_decompiled_slices/core/) |
| 按函数切开的反编译产物 | `temp/01_decompiled_slices/fns/` | 338 个 `.c`，27 个子目录 | [`workspace-temp/01_decompiled_slices/fns/`](./workspace-temp/01_decompiled_slices/fns/) |
| 11/7 新版 PPS4 函数区摘录 | `temp/05_pps4_v2/pps4_v2_functions_excerpt.c` | 1 | [`workspace-temp/05_pps4_v2/`](./workspace-temp/05_pps4_v2/) |
| 诊断脚本与原始输出 | `temp/04_diagnostics_rebuilt/`、`temp/05_pps4_v2/`、`temp/06_pps_precpr_batch/`、`temp/07_cpp_basis_and_remote_audit/` | 6 + 3 + 9 + 5 个脚本、若干 `.txt` | 同上四个子目录；3 个 PPS4 脚本另有正式副本在 [`../pps4-v2-changes/scripts/`](../pps4-v2-changes/scripts/README.md) |
| 第三批 8 份 exe.c | `temp/06_pps_precpr_batch/exes/` | 8 | [`workspace-temp/06_pps_precpr_batch/exes/`](./workspace-temp/06_pps_precpr_batch/exes/) |
| 废弃草稿 / 漏删探针 | `temp/02_abandoned_draft/`、`temp/03_stray_probes/` | 2 | `workspace-temp/` 同名子目录（纯残留，`lels_probe.mjs` 的 import 路径是错的，跑不通） |
| 审查过程验证脚本与输出 | `审查过程临时文件.zip` | 36 | [`review-temp/`](./review-temp/README.md)；复跑需先重建 `build/`，见包内 `README.md` §2 |
| 远端快照审计 + 3 个 C++ 基准对拍 | `ordinal-interface-temp-files-delta.zip` | 12 | [`workspace-temp/07_cpp_basis_and_remote_audit/`](./workspace-temp/07_cpp_basis_and_remote_audit/README.md)；复跑依赖 `cpp_verify/bin/` 与 `ts_verify/index.cjs`（编译产物，未收） |

**11/1 旧版 PPS4 基准**：那份完整 `Parented Predecessor Sequence 4.exe.c` 已被
11/7 新版覆盖，逐字抽出的函数切片
`workspace-temp/01_decompiled_slices/core/Parented Predecessor Sequence 4.core.c`
仍是唯一留存的旧版原文。
[`../pps4-v2-changes/scripts/ex_slice_diff.py`](../pps4-v2-changes/scripts/ex_slice_diff.py)
依赖它——现在东西就在本仓库里，跑之前别删即可，不必再「放回工作区」。

### 仍未入库 / 已找不回

| 类别 | 说明 |
|---|---|
| 交付物副本、下载缓存、远端快照 | `workspace-extras.txt` 里的 `deliverables/` / `download-cache/` / `snapshots/`：前几轮已交付或 git 历史可重新取得，纯备份，无独占价值；详见 [`workspace-extras.md`](./workspace-extras.md) |
| 浏览器无头截图、裁剪图 | `shot-*.png` / `crop-*.png` / `view-*.png`，`/tmp` 被清空后只剩文字记录 |
| 性能基准原始数据 | `bench-before.txt` / `bench-after*.txt`——结论已进根 README 的性能对比表，优化前数值只能从表里反推 |
| 各类一次性探针 / 打包冒烟脚本 / API 缓存 | 同上 |
| LELS 插桩调试版与备份 | `/tmp/lels_orig_dbg.cpp` 等 |

> `/tmp` 在这个项目里被环境清空过三次（`04_` / `05_` / `06_` 各自重建一轮），
> 后三节的脚本是按对话记录复原的，内容一致但不是原始文件本身。

---

## 三、反编译切片覆盖的 27 个记号

`core/` 与 `fns/` 的 27 个子目录一一对应，命名即 exe 的 `name0()` 输出：

```
0-Y                              0-Y Super Non-Lifting
BM4.1                            BMS Row-Extend Non-Ceiling
BMS Stronf                       BMS Upgradissimo
Bashicu Matrix                   Coprime Sequence
HIUN                             LELS (Base-omega Array)
Multiple Father Sequence System  Parented BMS
Parented PrSS                    Parented Predecessor Matrix 00T
Parented Predecessor Matrix 3    Parented Predecessor Matrix
Parented Predecessor Sequence 3  Parented Predecessor Sequence 4 extremely weak
Parented Predecessor Sequence 4 second
Parented Predecessor Sequence 4 third
Parented Predecessor Sequence 4 weak
Parented Predecessor Sequence 4  Parented Predecessor Sequence
Remainder Retention Sequence System
Residue Class Sequence           STOS
Simplified -2-Y
```

每个目录按序号切出 `arout` / `txar` / `txma` / `maout` / `limit` / `type0` /
`precursor` / `expand` / `compare0` / `par` / `asmt` / `Ex` 等函数。
当时用它们得出的结论是：**27 个记号共用同一份骨架**，Bashicu 系五六个记号的
`expand` 只差几行。这是 [`../ONP2-protocol-and-restoration.md`](../ONP2-protocol-and-restoration.md)
与 `src/notations/core/` 共通框架的由来。

> 这 27 个是**第一批 C++ 记号**；网页版另有 3 个来自 VB / C# 复原
> （KP Hydra、LPrSS、PSS Hydra）。**首批这批产物对应哪个发行包版本无法判断**
> ——用户 2026-11-15 明确说过这一点，见
> [`../version-lineage.md`](../version-lineage.md) §四，不要替它编造版本号。
>
> PPS4 一族的版本沿革与最终判定见 [`../pps4-history.md`](../pps4-history.md)：
> 当前只有 `pps4`（V12），11/7 的 V11 宽扫描实现是错误代码、已整体删除。

---

## 四、与其他文档的关系

| 想找 | 去哪 |
|---|---|
| **PPS4 完整历史（最终判定）** | [`../pps4-history.md`](../pps4-history.md) |
| **V0~V12 版本谱系 / 扫描原始结果** | [`../version-lineage.md`](../version-lineage.md)、[`./scan-result-3.txt`](./scan-result-3.txt) |
| **第五轮入库清单** | [`./INTAKE-2026-11-15.md`](./INTAKE-2026-11-15.md) |
| **第六/七轮入库清单**（3 个 C++ 基准 + 远端审计增量） | [`./INTAKE-2026-11-15-delta.md`](./INTAKE-2026-11-15-delta.md) |
| 实现基准、改了什么 / 没改什么 | [`../IMPLEMENTATION-NOTES.md`](../IMPLEMENTATION-NOTES.md) |
| 11 份实现审查报告与基准原文 | [`../reviews/README.md`](../reviews/README.md) |
| PPS4 两版规则的技术对照（历史） | [`../pps4-v2.md`](../pps4-v2.md) |
| 11/7 那轮的完整归档与状态 | [`../pps4-v2-changes/README.md`](../pps4-v2-changes/README.md) → [`STATUS.md`](../pps4-v2-changes/STATUS.md) |
| 第三批 precpr 资料与落地清单 | [`../pps-precpr-batch/README.md`](../pps-precpr-batch/README.md) → [`STATUS.md`](../pps-precpr-batch/STATUS.md) |
| 可编译的 C++ / C# / VB 复原源码 | [`../restored/README.md`](../restored/README.md) |
| 26 个 exe 的对拍工具与报告判读 | [`../crosscheck.md`](../crosscheck.md)、[`../../tools/README.md`](../../tools/README.md) |
| 每轮改了哪些文件 | [`../CHANGELOG.md`](../CHANGELOG.md) |
| 全部文档的总导航 | [`../README.md`](../README.md) |
