# PPS/PPM 家族第三批反编译产物（precpr 批次）

2026-11-15 给了一份 `Parented Predecessor.txt`——它其实是个 **zip**（扩展名是
`.txt`，但开头是 `PK\x03\x04`），按 zip 解压得到 **8 份 Ghidra 反编译产物
`.exe.c`**。

这个文件夹记录：这一轮和前面的差异、三处实质新规则的推导、复原后的
`src/notations/` 改动、验证结果。

---

## 一句话结论

8 份里**只有 3 处实质变化**，其余 5 份是前几轮实现的重新导出（Ghidra 版本不同，
符号名／类型标注不同，逻辑逐字相同）：

| 变化 | 文件 | 处理 |
|---|---|---|
| **PPS2 新规则** | `Parented Predecessor Sequence 2.exe.c` | 新增 `pps2_precpr.ts` |
| **PPM2 新规则** | `Parented Predecessor Matrix 2.exe.c` | 新增 `ppm2_precpr.ts` |
| **全新变体** | `Parented Predecessor Sequence 4 fourth.exe.c` | 新增 `pps4_fourth.ts` |
| 无实质变化 | 其余 5 份 pps4 家族 | 不新增文件，见 `01` |

另外有一条容易踩的：**本轮的 `Parented Predecessor Sequence 4.exe.c` 回到了
11/1 的原版**（降级扫描下界 `a[p]-1`），**不是** 11/7 那份 `pps4_v2`（下界 0）。
两份同名不同实现，仓库里现在两份并存。

---

## 文件夹内容

| 文件 | 内容 |
|---|---|
| `README.md` | 本文件：总说明、验证结果 |
| `01-diff-from-previous.md` | 8 份文件逐份与前面的差异；为什么 5 份"不同"其实是 Ghidra 显示差异；`precpr` 函数的来历 |
| `02-new-rules.md` | 3 处新规则的反编译片段对照与推导（含 `precpr2` 的可靠性说明） |
| `03-integration-notes.md` | `src/notations/` 里新增/改了哪些文件、命名、`src/engine/plugins.ts` 还需要加什么 |
| `scripts/` | 4 个诊断脚本：逐函数比对、新旧规则行为差异、大语料 TS↔C++ 对拍 |
| `evidence/` | 上述脚本的原始输出 |

复原产物不在本文件夹里，在 **`src/notations/`**（本轮单独交付）。

---

## 验证结果

| 检查 | 结果 |
|---|---|
| 逐函数比对（8 份 exe.c） | 5 份 pps4 的 `Ex()` 与 11/1 切片归一化后只差类型标注与切片边界；3 份有实质改动 |
| 新旧规则确实不同 | PPS2：穷举长度 5、值 0..4 共 9375 条命令，**693 条**差异；PPS4 fourth vs v2：**1685 条**；PPM2：4 行 1 列穷举 765 条，**69 条** |
| TS ↔ C++ 全量对拍 | 34 个记号 **5640 条**，0 不一致 |
| TS ↔ C++ 新记号大语料 | 3 个新记号 **26395 条**，0 不一致 |
| 插件校验 | 34 个插件 **1810 条**，0 失败 |
| `tsc --noEmit`（仓库 / onp2-ts） | 零错误 |
| `npm run verify` / `check-names` | 全通过 / 34 个名字 0 不一致 |

## 一个必须说清的限制

`precpr2`（PPM2 在 `c0 >= 1` 时用的那个）的 Ghidra 输出里，
`local_14` 是**未初始化**的局部变量，`local_4d8[]` 的索引也可能越界，
属于反编译不可靠区域。这轮没有源 exe 可跑，所以 `ppm2_precpr.ts` 里的
`matPrecpr2()` 是**按语义直译**，只能保证与 C++ 复原版逐条一致，
**不能保证与原始 exe 逐字节一致**。详见 `02-new-rules.md`。

---

## 复现

```bash
# 解压（文件其实是 zip）
python3 -c "import zipfile; zipfile.ZipFile('/data/inputs/Parented Predecessor.txt').extractall('/data/workspace/round3_exe')"

# 逐函数比对
python3 scripts/func_diff.py

# 新旧规则行为差异（需先 cd ONP2 && make）
python3 scripts/compare_new_vs_old.py
python3 scripts/matrix_4rows.py

# TS ↔ C++ 大语料对拍（需先 cd onp2-ts && npm run build / tsc）
node scripts/cross_check_ts_cpp.js
```
