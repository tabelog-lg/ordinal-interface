# 第三批 3 个 C++ 复原基准

补齐 `docs/restored/cpp/notations/` 里缺的 3 个记号。远端 `STATUS.md` §四 写过
「用户 11/15 的两个包只含 TS 源码与文档，这 3 个不在交付范围，不凭空编写」——
它们其实在复原时已经写好并跑过 `make`，只是当时没随包发出。现补上。

## 文件

| 文件 | 对应 TS 记号 | `name0()` 输出 |
|---|---|---|
| `pps2_precpr.cpp` | `src/notations/pps2_precpr.ts` | `Parented Predecessor Sequence 2 (precpr)` |
| `pps4_fourth.cpp` | `src/notations/pps4_fourth.ts` | `fourth weak Parented Predecessor Sequence 4` |
| `ppm2_precpr.cpp` | `src/notations/ppm2_precpr.ts` | `Parented Predecessor Matrix 2 (precpr)` |

三个 `name0()` 与远端 TS 的 `NOTATION_NAMES` **逐字一致**（实测握手输出核对过）。

## 放到哪 / 要不要改框架

直接放进 **`docs/restored/cpp/notations/`**，和现有 30 个 `.cpp` 并列即可：

- `Makefile` 用 `$(wildcard notations/*.cpp)`，**无需登记任何文件**；
- 三个文件都是**自包含实现**：各自写 `Ex()`，只调用框架里早已有的
  `seqLimit` / `seqType0` / `seqPrecursor` / `seqCompare` / `seqExpand` 与
  `matrix_bms.h` 的 `txma` / `maout` / `matrixType0` / `matrixPrecursor` /
  `matrixCompare` / `dumpMat`。**不依赖 `common.h` 的任何新增枚举**
  （不需要 `DEC_SCAN_LE_WIDE`，也不碰第五轮删掉的数值 4 / `DEC_SCAN_EQ_WIDE: 5`）。
- 因此 `common.h`、`matrix_bms.h`、`main.cpp`、`Makefile` **一个字节都不用改**。

顺带要改的只有文档计数（不是代码）：`docs/restored/cpp/README.md` 和 `Makefile`
注释里的「30 个」→「33 个」，`docs/restored/README.md` 同步；`cpp/test.py` 是
最早 27 个记号的自洽脚本，本来就不覆盖这 3 个，不必动。

## 实编译

把远端 `main` 的 `docs/restored/cpp/` 整目录取出，放入这 3 个 `.cpp` 后 `make -j4`：

```
notations/*.cpp        30 → 33 个
bin/                   30 → 33 个可执行
退出码 0
警告                    仅 3 条 `ppm.cpp` / `ppm00t.cpp` / `ppm3.cpp` 的
                       `static int *base` 未使用（远端原有，与本次无关）
```

`g++ -O2 -std=c++17 -Wall`，即远端 Makefile 的默认 `CXXFLAGS`。

## 逐条对拍（C++ 基准 ⇄ 远端 TS 实现）

TS 侧用远端 `src/notations/` 经 esbuild 打包成 CJS（33 个记号），C++ 侧用上面
`make` 产出的可执行，同批命令流分别喂两边、跳过两行握手后逐行比对。

| 语料 / 命令 | 条数 | 不一致 |
|---|---|---|
| 极限表达式的 `fs(n)`（n=0..3）+ 全量 `typeOf` / `pred` + 400 对 `less` | **34978** | **0** |
| 多列矩阵补测（`c0 >= 1`，触发 `precpr2` 分支）+ `typeOf` / `pred` | **3920** | **0** |

序列语料是长度 5、值 0..4 的全组合（3125 个），矩阵语料含 2~4 行 × 2~3 列
（1408 个）。「极限表达式」按 TS 的 `typeOf(expr) === '3'` 筛选。

### 有两类差异是预期的，不是这 3 个 cpp 的问题

把**全部**命令一起比会看到 5267 条不一致，逐条查下来只有两种成因，都是
远端 11/07 审查修正带来的**框架层**差异，现有 30 个 C++ 复原版同样如此：

1. **命令 1 差一格索引**：C++ 侧 `fsLimit` 是 1-based（exe 原口径，
   `fsLimit(0) = 0`），远端 TS 统一改成 0-based（`fsLimit(0) = 0,1`）。
   差异 5 条/记号，全部落在命令 1。
2. **零 / 后继表达式的 `fs` 短路**：远端 TS 的 `SeqNotation.fs()` /
   `MatrixNotation.fs()` 在 `typeOf !== '3'` 时返回**原表达式**（A4 组，
   为保护 `firstExceeding` 的谓词单调性），C++ 忠实按 exe 展开。
   `STATUS.md` §五 记的 `pps4_fourth` 对 `4 1 0,0,0,0,0` 给原串就是这一类。

按「TS 判为极限才比命令 4」过滤后，两类差异全部消失，得上面的 0 不一致。

### 432 条 C++ 卡死

多列补测里有 432 条命令 4 让 C++ 侧超时（逐条回退确认过，不是整块高估），
全是**列数不齐 / 末行退化**的多列矩阵，例如 `(0,0)(1,0)`、`(0,0,3)(1)`。
原因是原 exe 不校验输入定义域，`precpr2()` 沿父链上溯不收敛；C++ 忠实复原
所以同样卡住，TS 侧有 11/07 的护栏能返回。这是原程序固有行为，未加防护，
以保持与其余 30 个 C++ 复原版一致的口径。

## 沿用远端的可靠性限制

`ppm2_precpr.cpp` 的 `precpr2()` 是对 Ghidra 输出的**按语义直译**——
反编译里 `local_14` 未初始化、`local_4d8[]` 索引可能越界，属不可靠区域。
文件头注释已标明。上面的对拍只能证明它与远端 TS 逐条一致，**不能证明与原始
exe 逐字节一致**；这一支没有源 exe 复核过。若日后拿到 exe，按远端
`pps-precpr-batch/STATUS.md` §六 的建议，优先用命令 4 在 `c0 >= 1` 的输入上验证。

## 复现

```bash
# 1) 放进远端仓库的 cpp 目录
cp pps2_precpr.cpp pps4_fourth.cpp ppm2_precpr.cpp docs/restored/cpp/notations/
cd docs/restored/cpp && make            # 33 个可执行

# 2) 用仓库自带的对拍工具（C++ 复原版当 exe 替身）
cd ../../
python tools/crosscheck.py --exe-dir docs/restored/cpp/bin --exe-ext "" --exe-by-id \
  --only pps2_precpr,pps4_fourth,ppm2_precpr
```

`tools/crosscheck.py` 的用法见 `docs/crosscheck.md`。注意它默认按 exe 的
1-based 命令 1 取语料，与 TS 的 0-based 会有一格偏移，判读时按
`IMPLEMENTATION-NOTES.md` §1 第 3 项的口径处理。
