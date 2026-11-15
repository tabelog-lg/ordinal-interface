# 审查过程临时文件说明

> 配套压缩包：`审查过程临时文件.zip`（36 个文件，原样平铺，未改内容）
>
> 整理日期：2026-11-08

**结论：临时文件没有被删除过，全部还在**，所以这次一并按原样给你。只有少数「被重跑覆盖的早期版本」不在了，见文末 §4。

这些文件的共同点：都是**为写 11 份审查报告而临时编写的验证脚本、实测输出与中间数据**，不是交付物本身。11 篇报告、基准汇编、上一轮的 zip、`src.zip` 都**已给过**，这次不重复放；安装内容与编译产物按你说的不放（清单见 §3）。

---

## 1. 交付清单

### A. 第 1 轮（0-Y）的采集与独立参考实现

| 文件 | 是什么 |
|---|---|
| `samples.json` | 0-Y 手工样本序列（`1,2`、`1,3`、`1,5`、`1,4,6,4` …），喂给采集脚本和参考实现 |
| `collect_fb.js` | 从 `build/notations/zero_y_dbg.js`（调试版插件）批量导出各样本的**逐层阶差序列**，写成 `fb_impl.json` |
| `fb_impl.json` | 采集结果：每个样本的 `layers`（阶差矩阵）与 `err`。单行 JSON，4.6 KB |
| `ref_0y.py` | 按你给的 0-Y 定义**独立写的 Python 参考实现**（读 `samples.json`、算坏根/山脉图/展开），用来和 `fb_impl.json` 做 71 例差分 |

> 这一组是「71 例差分、逐层阶差序列零差异」那条结论的原始材料。`ref_0y.py` 是唯一一个 Python 文件，其余验证脚本都是 Node。

### B. 验证脚本（`verify*.js`，15 个）

都是「编译后的 TS 插件 vs 按定义独立写的参考器 / Wiki 实例」的差分脚本，按轮次编号：

| 文件 | 对应报告 | 干什么 |
|---|---|---|
| `verify.js` | 0-Y、BMS | Wiki 展开实例逐列对照、`typeOf/pred/fs/less` 全量输出 |
| `verify2.js` | 0-Y、BMS | 偏差量化（`fs` 多几项）、两位数 `y` 推断、无坏根、两列基本列 |
| `verify3.js` | LPrSS、KP Hydra、PSS Hydra | 三记号的 `fsLimit/typeOf/pred/fs` 与 Wiki 实例全量输出 |
| `verify4.js` | 同上 | 独立参考实现差分（LPrSS 90 样本）、KP Hydra 括号串↔PrSS 双射、PSS Hydra 树解析与翻译对照 |
| `verify5.js` | 同上 | 修正后的合法性判定、仅极限式差分、零/后继路径、`fs` 输出合法性 |
| `verify6.js` | 同上 | `less` 序性质（反自反/非对称/完全/传递）、`fsLimit` 一致性 |
| `verify7.js` | PPS 家族 | 120 样本 × 6 差分、Wiki 四个长表达式输出、PPM 实测、共性契约 |
| `verify8.js` | RRSS | `fsLimit/typeOf/pred`、无穷降链 `less` 方向、降链 `fs` 复现、结构复算 |
| `verify9.js` | PPS 家族 | 排除 9 之后 200 样本 × 6 差分、解析缺陷、零表达式、PPM 差异触发、`less` 序性质 |
| `verify10.js` | PPS 家族 | 不一致根因**精确分类**（提升点照抄 / `b=x` 漏降级 / PPS4 扫描兜底缺失） |
| `verify11.js` | RCS、CpS | 参考器差分（CpS 1050 次、RCS 非 fallback 560 次）、坏根专项、接口契约、序性质、纯函数性 |
| `verify12.js` | LELS | `fsLimit/typeOf/pred/fs` 形态、`fs(n)` 规模与单调性、`par1`/差值表/坏根独立复算、`less` 序性质、纯函数性 |
| `verify13_deadlock.js` | RCS、CpS、LELS | **死循环专项**：每个调用丢进独立子进程 + 2.5s 超时，判定「无返回」 |
| `verify14.js` | RCS、LELS | RCS fallback 定量对照与覆盖判定歧义；LELS 差值表逐格差异、坏根「源码 vs 定义」 |
| `verify15.js` | Parented BMS 源码对照 | **C++ 逐行 JS 移植** + 五条协议命令 1049 次全量差分 + UB 专项 + Parented/Bashicu 反例搜索 |

### C. 实测输出（`verify*_output.txt`，15 个）

与上面脚本一一对应的原始 stdout，未做任何删改。几个值得单独看的：

- `verify13_output.txt` — 死循环清单（`0,2,4`、`(0)`、`(0)(0)`、`""`、`abc` 等哪些挂死、哪些正常）
- `verify15_output.txt` — 1049/1049 零差异的原始记录、C++ `txar` 零值死循环、两位数 `y` 推断同错
- `verify10_output.txt` — PPS 三处偏差的根因计数（132 / 65 / 370）
- `verify12_output.txt` — LELS 差值表、坏根复算、`fs(n)` 行数增长表
- `verify14_output.txt` — RCS fallback 增量对照（12 vs 9、13 vs 12）与 LELS `d[2][0]` 2 vs 1

### D. 一个中间转码文件

| 文件 | 是什么 |
|---|---|
| `parented_bms_cpp_utf8.cpp` | 你给的 `Parented BMS.cpp` 是 **GBK** 编码，直接按 UTF-8 读会报错；这是 `iconv -f GBK -t UTF-8` 后的副本（202 行），《Parented_BMS源码对照报告》按行号引用它。**全文已收录在《审查基准材料汇编》D2**，这里给独立文件便于直接编译/复用 |

---

## 2. 复跑须知（重要）

这些脚本**不是开箱即跑**：

1. 它们用 `require('./build/notations/...')` 引用 **TS 编译产物**（`build/` 目录）。按你的要求，编译产物没打包；要复跑需先在源码包上重建：
   ```
   tsc --target ES2020 --module commonjs --outDir build --rootDir src $(所有 .ts)
   ```
2. 工作目录必须是这些脚本所在的根目录（相对路径依赖），Node 20。
3. `collect_fb.js` 额外依赖 `build/notations/zero_y_dbg.js`（源码包里的调试版 0-Y 插件）。
4. `ref_0y.py` 只依赖标准库 + 同目录的 `samples.json` / `fb_impl.json`，不需要 `build/`。
5. `verify13_deadlock.js`、`verify12.js`、`verify15.js` 内部用 `child_process` 起独立子进程，纯 JS，不需要额外库。

---

## 3. 明确没有放进包里的内容

| 项 | 原因 |
|---|---|
| `tsenv/`（22 MB） | **安装内容**：本地 TypeScript 编译环境 |
| `build/`（117 KB） | **编译产物**：TS → CommonJS 的 `.js` 与源映射 |
| `11 篇审查报告`、`审查基准材料汇编.md`、`审查文稿_11篇+基准汇编.zip` | **已经给过你的交付物** |
| `src.zip` | 第 1 轮已交付（把 `src.txt` 改回 `.zip` 的副本） |
| `审查交付/`（224 KB） | 打包时 `cp *.md` 出来的**临时副本目录**，内容就是上面那 12 篇 md，重复，无独立价值 |
| `unpacked/`（100 KB） | 你给的 `src.txt` 解压出的源码包，属**输入材料**，不是我编写的临时文件；需要的话可单独给 |

> `审查交付/` 这个目录我没删，还在工作区里，但它只是副本，所以没打包。

**顺带修了一个交付缺陷**：组织这次打包时发现，上一轮那个 `审查文稿_11篇+基准汇编.zip` 是用系统 `zip` 命令生成的，12 个中文文件名**没带 UTF-8 标记**，部分解压器会显示成乱码。这次一并用 Python 按 UTF-8 文件名重出了同名 zip，**内容（12 篇 md）一字未改，只修文件名编码**，两个 zip 一起给你。本次的临时文件包也用同样方式生成，中文名不会再乱码。

---

## 4. 已经不在了的东西（被覆盖 / 被改掉，无法给你）

诚实列一下，避免你以为还有别的版本：

| 内容 | 怎么没的 |
|---|---|
| `verify11.js` 初版里含 `0,2,4` 的 CpS 专项样本 | 第一次运行挂死（CpS 死循环），我 `edit` 掉了那一个样本，改成由 `verify13_deadlock.js` 单独验证；**改后的文件在包里，改前的版本没留** |
| `verify11_output.txt` 第一次运行的残缺版 | 只有 12 行就被超时打断，重跑后覆盖成现在的 89 行 |
| `verify12.js` 初版 | 直接在主进程调 LELS `fs` 会挂死，整份重写成「每个调用独立子进程 + 超时保护」的版本；**初版没留** |
| `verify12_output.txt` 初版（11 行） | 被重写后的 153 行覆盖 |
| 各轮早期采集的中间 stdout | 重跑时直接 `>` 覆盖；报告里引用的数字都来自包内这一版输出 |

除此之外没有删过任何临时文件——**包里这 36 个就是全部**。

---

## 5. 一句话对应

- 想复核「零差异」类结论 → 跑 `verify*.js`，看同名 `_output.txt`
- 想复核「差分不一致」类结论 → `verify10_output.txt`、`verify14_output.txt`
- 想复核「死循环」类结论 → `verify13_output.txt`
- 想复核「C++ ↔ TS 逐行等价」 → `verify15.js` + `parented_bms_cpp_utf8.cpp`
- 想复核 0-Y 的 Python 独立参考实现 → `ref_0y.py` + `samples.json` + `fb_impl.json`

全部审查过程中，**被审源码 `unpacked/src/` 本身始终未修改**；这些临时文件只做读取和调用。
