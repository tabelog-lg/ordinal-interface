# 第三批 PPS/PPM（precpr 批次，2026-11-15）的临时材料

这一轮的输入是 `Parented Predecessor.txt` —— **它其实是个 zip**（扩展名
`.txt`，开头 `PK\x03\x04`），解压得 8 份 Ghidra 反编译产物 `.exe.c`。
这里收的是解析、比对、复原过程中产生/用到的非工程文件。

⚠️ **`/tmp` 本轮又被清空了（第三次）**。本目录里除 `exes/` 外，能直接取回的
脚本与证据来自已交付的 `docs/pps-precpr-batch.zip`；另有 5 个只存在于 `/tmp`
的脚本按对话记录重建，逐份标注如下。

---

## `exes/`（8 份，逐字原文，未改动）

从 `/data/inputs/Parented Predecessor.txt` 解压出的 8 份 `.exe.c`。性质和
`01_decompiled_slices/core/` 一样，是**从你的输入派生的中间材料**，不是我写的
代码 —— 按收录范围它们落在里面，所以收了。

| 文件 | 大小 | `name0()` |
|---|---|---|
| `Parented Predecessor Sequence 2.exe.c` | 94,471 | `Parented Predecessor Sequence 2` |
| `Parented Predecessor Sequence 4.exe.c` | 94,502 | `Parented Predecessor Sequence 4` |
| `...4 weak.exe.c` | 94,472 | `weak Parented Predecessor Sequence 4` |
| `...4 second.exe.c` | 94,991 | `second extremely weak Parented Predecessor Sequence 4` |
| `...4 third.exe.c` | 94,808 | `third weak Parented Predecessor Sequence 4` |
| `...4 extremely weak.exe.c` | 94,654 | `extremely weak Parented Predecessor Sequence 4` |
| `...4 fourth.exe.c` | 95,224 | `fourth weak Parented Predecessor Sequence 4` |
| `Parented Predecessor Matrix 2.exe.c` | 108,409 | `Parented Predecessor Matrix 2` |

解压命令记在 `docs/pps-precpr-batch/README.md`，落点是
`/data/workspace/round3_exe/`（工作区里的临时目录，不在任何工程里）。

---

## `scripts/`（9 个）

### 直接从 `docs/pps-precpr-batch/scripts/` 取回（4 个，正式归档的副本）

| 脚本 | 用途 |
|---|---|
| `func_diff.py` | 把 8 份 exe.c 与 `/data/inputs` 前几轮产物按 `// xxx(...)` 注释切成函数逐个比对 → `evidence/func-diff.txt` |
| `compare_new_vs_old.py` | 穷举长度 5、值 0..4 的序列，查 PPS2 / PPS4 fourth 与旧版的行为差异 → `evidence/behavior-diff-seq.txt` |
| `matrix_4rows.py` | 穷举 4 行 1 列矩阵，查 PPM2 与旧 ppm 的差异（**69 条**，2~3 行时是 0） → `evidence/behavior-diff-mat.txt` |
| `cross_check_ts_cpp.js` | 大语料 TS ↔ C++ 对拍（3 个新记号 26395 条，0 不一致） → `evidence/cross-check.txt` |

按 `05_pps4_v2/` 的先例，这里保留副本：它们本来就是工作区里的临时文件，
符合本包收录范围；那边是正式归档、带用法说明。

### 按对话记录重建（5 个，原本只在 `/tmp`）

| 脚本 | 原本 | 重建说明 |
|---|---|---|
| `compare_sequential.py` | `/tmp/r3cmp.py` | 第一版对比脚本，**每条命令单独 spawn 一次进程，约 3000 次启动导致超时**。保留它作为"为什么改成批量"的证据 |
| `compare_batch.py` | `/tmp/r3cmp2.py` | 超时后改的批量版：一次喂全部命令，一次读全部 stdout。结论：PPS4 fourth vs pps4/v2 差异、PPS2 vs 旧版在短序列下 0 差异 |
| `matrix_2to3rows.py` | `/tmp/r3mat.py` | 2~3 行矩阵穷举 **21218 个表达式 / 42436 条命令，差异 0 条**。这个"0 差异"一度让人以为 PPM2 没改，后来 `matrix_4rows.py` 用 4 行才找到 69 条 |
| `cross_check_py_failed.py` | `/tmp/r3cross.py` | 想用 Python `from index import NOTATIONS` 直接导入 CJS 编译产物，报 `ModuleNotFoundError`。保留以说明为什么最后用 Node 写 `cross_check_ts_cpp.js` |
| `ppm2_instrumented.cpp` | `/tmp/ppm2_dbg.cpp` | `ONP2/notations/ppm2_precpr.cpp` 的插桩版，加 `hits` / `ret1` 计数与一行 `fprintf(stderr)`，用来确认 `precpr` / `precpr2` 判定真的被触发。实测：`(0)(0)(1)` → `hits=1 ret1=0 descend=0`、`(0,0)(1,0)(2,1)` → `hits=1 ret1=0 descend=0` |

---

## `evidence/`（4 份原始输出）

`func-diff.txt`、`behavior-diff-seq.txt`、`behavior-diff-mat.txt`、
`cross-check.txt`。与 `docs/pps-precpr-batch/evidence/` 内容相同，这里留一份
让本包自洽（不用跳到另一个 zip 就能看结论）。

---

## 没有重建 / 明确排除的

- `/tmp/ppm2_dbg` —— 插桩版编译出的可执行文件，编译产物，排除。
- `/tmp/v5.mjs`、`/tmp/cn5.mjs` —— esbuild 打包出来的一次性验证产物，
  编译产物，排除。
- `/tmp/exdiff.txt` 之类 —— 中间输出，内容已并入 `evidence/`。
- `ONP2/notations/pps2_precpr.cpp`、`pps4_fourth.cpp`、`ppm2_precpr.cpp`
  —— 这三个是**工程文件**（C++ 复原版基准），在 `ONP2.zip` 里，不属临时文件。
- `src/notations/` 与 `docs/pps-precpr-batch/` —— 本轮已单独交付的两个 zip，
  不在这里重复放。
- `/data/inputs/Parented Predecessor.txt` —— 原始输入，你手上本来就有。

---

## 一个前提

`func_diff.py`、`compare_new_vs_old.py` 依赖
`/data/workspace/core/`、`fns/` 里的旧版函数切片（在本包
`01_decompiled_slices/` 里）和 `/data/inputs/` 里的前几轮 exe.c。
**前几轮的 `Parented Predecessor Sequence 4.exe.c` 在 11/7 已被覆盖过一次**，
本轮 `exes/` 里那份又是"回到 11/1 原版"的第三份；`01_decompiled_slices/core/`
里的 `.core.c` 切片是 11/1 版本唯一的完整基准，跑比对前别删。
