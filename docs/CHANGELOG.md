# 变更记录

> 按时间倒序。代码层面的修正与取舍详见 [`IMPLEMENTATION-NOTES.md`](./IMPLEMENTATION-NOTES.md)；
> 本文件记录**每轮动了哪些文件、资料从哪里来**，便于对照交付包与工作区存档。

---

## 2026-11-23（第十一轮）：记号标识口径、画布配色、项目口径（去掉原应用版本号）

用户提出三件事：① 记号列表的标识只给 Omega2 / Omega^Omega 打「内置」，其余不打，用户上传的改标「自定义」；
② 序数尺与展开树的画布底色是 `#F0F0F0`，从原应用继承来的纯红 / 纯绿文字在浅底上不搭配（原应用是纯黑底）；
③ 项目口径改成「原应用序数界面的网页重制版」，不再挂 `序数界面1 v1.5.4` 这类版本号。

### 1) 记号标识：`src/ui/plugins.ts`、`src/engine/plugins.ts`、`index.html`

- `src/engine/plugins.ts` 新增导出 `TAGGED_BUILTIN_IDS = ['builtin:omega2', 'builtin:omegaOmega']`，
  口径写进注释：只有这两个逐行移植的示例记号打「内置」；33 个复原记号**不打标**（同样是自带实现，
  再标一次只是噪声）；用户上传的打「自定义」。
- `src/ui/plugins.ts` 的列表渲染按上表取标签，无标签时不再插入空 `<span>`；
  用户上传的分支由「用户上传」改成「自定义」（`.tag` 灰色小字样式不变，「内置」仍是 `.builtin` 绿色）。
- `index.html` 「选择序数记号」页的说明同步改写：只有两个示例记号带「内置」标，其余 33 个不打标，
  自己上传的标「自定义」。
- 代码结构没动：`BUILTINS` 注册表仍是 35 条、`PluginEntry.builtin` 语义不变（决定能否删除），
  标签只是显示层口径 —— 所以 `npm run check-names`（33 个名字一致）与 `verify:notations` 109/109 不受影响。

### 2) 画布配色：`src/core/state.ts`、`index.html`

- 默认配色改为**同色系的深色版本**，语义（红 = 0 / 后继，绿 = 极限）不变：
  `normalColor` `#ff0000` → **`#b00020`**（深红，在 `#F0F0F0` 上对比度约 6.5:1）、
  `limitColor` `#00ff00` → **`#1b5e20`**（深绿，约 6.9:1），底色 `#F0F0F0` 不动。
  原程序用纯红 / 纯绿是因为它的 PictureBox 底色是纯黑，浅灰底上纯红纯绿只有 ~3:1、看着像故障色。
- 加了 `migrateLegacyColors()`：`loadSettings()` 里若读到的配色**仍是两个旧默认值**
  （`#ff0000` + `#00ff00`），换成新默认值并存回；用户自己调过的配色（哪怕只改了一个）一概不动。
  旧版配置文件的导入路径（`importLegacyConfig`）保持原样 —— 那是用户从原应用带过来的显式选择。
- `index.html` 设置页三个 `<input type="color">` 的 `value` 属性同步成新默认值（首屏未装载 settings 前的初值）。
- 画布绘制逻辑没改：`rulerView.ts` / `treeView.ts` 照旧读 `settings.normalColor` / `limitColor` / `bgColor`。
  设置页本身仍是黑底（`#222` 按钮 + 纯红 / 纯绿文字），那是在深底上，反差没问题，本轮未动。

### 3) 项目口径：去掉「序数界面1 v1.5.4」

- `index.html`：`<title>` → `序数界面 · 网页重制版`；页头 `序数界面 <span class="ver">v1.5.4</span>`
  → `序数界面 <span class="sub">网页重制版</span>`；`src/style.css` 里 `.ver` 规则改名 `.sub`。
- `package.json` / `package-lock.json`：`version` `1.5.4` → `1.0.0`，
  `description` → `原应用「序数界面」的网页重制版 —— 大可数序数记号可视化浏览器（ONP2 协议）`。
- `README.md` 标题 → `# 序数界面 · 网页重制版`，开头改写成「原应用 …… 的网页重制版」；
  记号计数一段改成新口径（35 个记号：2 个带「内置」、33 个不打标、自己上传的标「自定义」）；
  致谢里「原程序：序数界面1 v1.5.4」→「原应用：序数界面」。
- `README_EN.md` 标题 → `# Ordinal Interface — Web Remake`，内文与 Credits 同步。
- `src/main.ts` 文件头注释 → `序数界面 —— 网页重制版入口。`，正文「原程序」→「原应用」。
- 移植依据两份文档的标题也去掉了版本号：`docs/ONP2-protocol-and-restoration.md`
  （`# 序数界面 —— 还原说明 & ONP2 协议`）、`docs/original-vb-project.md`
  （`# Ordinal Interface —— 序数界面（还原版）`）；`docs/README.md` 首段「网页版移植」→「网页重制版」。

### 4) 明确没改的

- `docs/restored/vb/**` 里 `Me.Text = "序数界面1 v1.5.4"`、`AssemblyInfo.vb` 的 `AssemblyTitle` 等
  是**原程序还原产物的原文**，改了就不再是"还原"，保持原样。
- `docs/version-lineage.md`、`docs/crosscheck.md`、`docs/pps4-history.md` 等引用的是
  **原应用各发行包**的版本号（V0~V12、exe 名），属于资料来源，照旧。
- `historical-materials/` 是归档区，不动。
- `dist/` 已重新构建（`npm run build`），产物随之更新，但它是 gitignore 的构建输出，不入库。

### 5) 验证

`tsc --noEmit` 零错误；`npm run verify` 全部通过；`npm run check-names` 33 个记号 / 名字不一致 0 个；
`npm run verify:notations` 109/109；`npm run build` 成功。

---

## 2026-11-22（第十轮）：仓库目录拍平 + 两块仓库外工作区（`historical-materials/`、`engineering-workspace/`）

用户把仓库内容上移到了工作区根目录（`.git/`、`src/`、`docs/` … 现在直接位于
`<workspace>/` 下，不再多套一层 `ordinal-interface/`），并在同级放了两块**不进版本库**的工作区：
`historical-materials/`（历史资料）与 `engineering-workspace/`（过程产物）。

### 1) 代码与数据：零改动

`src/`、`tools/`、`tests/`、`index.html`、`package.json` 等**一个字节未动**；
本轮只改 `.gitignore` 与文档。仓库内跟踪文件仍是 211 个。

### 2) `.gitignore`

新增（两块工作区现在就在仓库根下，不加会变成未跟踪目录）：

```
/historical-materials/
/engineering-workspace/
/.duipai/          # 对拍工具生成的 TS 适配器打包目录
__pycache__/       # tools/crosscheck.py 的字节码缓存
*.pyc
```

### 3) `historical-materials/` 去重整理

两份「同内容、一份是压缩包一份是解压目录」的，按「历史版本只留压缩包」+「条目名会不会解压乱码」
二选一，**逐文件 SHA-256 核对通过后才删**：4611 文件 / 131.7 MB → 222 文件 / 35.1 MB
（删除 4389 文件 / 96.6 MB）。目录说明、删除明细与恢复办法写在
`historical-materials/README.md`；机器可读清单在
`engineering-workspace/2026-11-22-history-cleanup/`（`deleted-files.sha256`、`deleted-plan.json`）。

### 4) `engineering-workspace/`

新增 `README.md`，是**给后续 agent 的约定**：不主动读历史资料、临时文件放本目录且一次改动一个
子目录、命名用英文 kebab-case、改动工程本体必须记进本 CHANGELOG 等。
现有内容重组为 `2026-11-22-crosscheck-original-app/`（上一轮的复跑现场）与
`2026-11-22-history-cleanup/`（本轮整理记录）。

---

## 2026-11-22（第九轮）：`EXE_MAP` 26 → 33（改用发行包 exe 复跑），结果入 `crosscheck.md`

用户指出：`duipai` 那 26 个 exe 不是权威来源（其中 `pps4` 停在 V10 的 `81490ac`），
应该用 `原应用/` 下 13 个发行包（V0 `240403` ~ V12 `260510 ePPS4,sPPS4`）里的原始 exe，
并提醒版本谱系在仓库文档里已有大量记载。

### 1) 代码：只动 `tools/crosscheck.py` 的映射表

- `EXE_MAP` **26 → 33 条**，补齐 4 个 PPS4 弱化变体 + `pps4_fourth` + `pps2_precpr` /
  `ppm2_precpr`，每条都注明取自发行包的哪一版（`pps4` 取 V12 `d277a40` 而非 V10/V11 的 `81490ac`）；
- 缺 exe 的行为不变：只打一行「跳过：找不到 …」并记进报告，**只有 26 个 exe 也能照常跑**；
- 文件头与选项说明同步改写（覆盖范围、`--no-mutate`、exe 崩溃弹窗与 `SetErrorMode` 提示）。
- `src/`、`tests/` **未动**；复跑与归因脚本放在仓库外的工作区
  `engineering-workspace/2026-11-22-crosscheck-original-app/`（不进版本库；同日目录重组前叫
  `_crosscheck_by_original_app/`）。

### 2) 复跑口径

- exe 来源：13 个发行包，按 [`version-lineage.md`](./version-lineage.md) 逐记号挑版本，
  覆盖 **33 / 33** 个记号（本轮起内置表已含这 33 条，无需再传 `--exe-map`）；
- 参数：`--no-mutate --limit-n 8 --fs-ns 0,1,2,3,5 --pairs 40`，逐记号串行；
- 结果：4664 条命令，一致 4107，不一致 426，**TS 单侧异常 0**，exe 侧崩溃 131；
- 426 条不一致全部归到四类已文档化的框架差异（命令 1 索引 222、零/后继 `fs` 短路 148、
  `typeOf("0")` 11、LELS 的 `less` 11），**没有一条需要改记号**。

### 3) 顺带核出的事实

| 事实 | 依据 |
|---|---|
| `duipai` 的 26 个 exe 里 25 个与发行包同哈希，只有 `pps4` 是 V10 的 `81490ac` | 逐文件 `sha256` |
| 有版本分叉、必须挑版本的只有 13 个记号（6 个中途更新过 + 5 个 PPS4 变体 + 2 个 precpr），其余 20 个全程同哈希 | 发行包扫描结果 |
| `reviews/audit-crosscheck-summary.json` 是 11/07 的 TS 快照跑的（当时 `fsLimit` 还是 1-based），与今天的仓库不可比 | 该快照 `core/seq.ts` 为 `a[1] = n + 1`、`if (n < i) break` |
| exe 崩溃全部发生在「0 / 后继表达式调 `fs`」上，与 TS 加短路的原因同一类 | `commands.jsonl` 逐条命令 |

### 4) 文档

- [`crosscheck.md`](./crosscheck.md)：新增「用发行包里的原始 exe 复跑（33 个记号，2026-11-22）」
  一节（版本选取表、四类归因、崩溃清单、与归档报告不可比的原因）；映射表标题与行数
  **26 → 33**，并在「三步跑起来」补上 `--no-mutate` 与弹窗提示。
- [`tools/README.md`](../tools/README.md)、[`../README.md`](../README.md)（两处）、
  [`docs/README.md`](./README.md)（四处）、[`performance.md`](./performance.md)、
  [`process-artifacts/README.md`](./process-artifacts/README.md)、[`../INTEGRATION.md`](../INTEGRATION.md)：
  把「26 个 exe」的说法统一改成本轮口径（33 条映射 / 发行包版本选取），导航层 0 失效链接。
- 历史记录（`reviews/README.md`、`INTAKE-*.md`、本文件旧条目）里描述归档产物的「26 个记号」
  保留原样，那是当时那轮的事实。

---

## 2026-11-21（第八轮）：临时文件全量移出 docs，单独整理交付

用户发来 `temp-files-all.zip.txt`（实为 ZIP，内含 4 个来源包共 722 个文件），
提出两点：① 仓库 docs 不该塞全量临时文件，只留必要的；② 把全部临时文件整理好后
单独发回，并连助手工作区里编写时的临时文件一并发来、附一份说明 md。

### 1) docs 精简

`docs/process-artifacts/` 移出 `workspace-temp`（417）与 `review-temp`（36），
共 **453 文件 / 1.8 MB**；只保留 10 份必要说明：`README.md`、两份 `INTAKE`、
4 份原包说明（`temp-files.md` / `diagnostics-rebuilt.md` / `pps4-v2-temp.md` /
`workspace-extras.md`）、`scan-result-3.txt`，以及两份原包说明副本
（`cpp-basis-3-README.md` / `temp-files-delta-README.md`）。
仓库文件总数 **664 → 211**。

所有指向已移出本体的引导 md 链接改为随附包内路径，
`README.md` / `docs/README.md` / `docs/CHANGELOG.md` / 两份 `INTAKE` /
`docs/pps4-history.md` / `docs/pps-precpr-batch/STATUS.md` / `docs/pps4-v2-changes/` /
`docs/restored/cpp/README.md` / `docs/version-lineage.md` 等同步更新，导航层 0 失效链接。
正式文档的技术结论、代码与测试数据**未改动**。

### 2) 随附《临时文件全量整理》包

4 个来源包合并成一棵树：主包 01~06、增量 07 提到根层、审查 36 个平铺文件归入
`08_审查过程验证/`、`workspace-extras` 改名 `09_工作区附加/`、助手工作区临时文件
归入 `10_本次工作区临时文件/`。**只改文件夹名称与层级**，722 个原文件逐字未动
（SHA-256 逐文件核对一致）；新增 2 份引导 md（包总索引、工作区临时文件说明），
不改动任何原包说明的内容。

### 3) 验证

`tsc --noEmit` 零错误、`verify` 全通过、`check-names` 33 个 0 不一致、
`verify:notations` 109/109、`integration` 33 个 0 失败、前端打包通过、
`docs/restored/cpp && make -j4` 33 个可执行 0 错误、导航层 0 失效链接、
仓库内 0 个非 ASCII 文件名、交付包解压后重跑同样全绿。

---

## 2026-11-15（第六、七轮）：3 个 C++ 复原基准补齐 + 远端快照审计材料入库

来源：用户本轮发来两个扩展名 `.txt`、实际是 ZIP 的包 ——
`cpp-basis-3.zip.txt`（4 文件）与 `ordinal-interface-temp-files-delta.zip.txt`（13 文件）。
第六轮「再看一下远端情况」、第七轮「补 3 个 C++ 基准」的临时材料一并交付。

### 1) 代码：3 个 C++ 复原基准落地（唯一代码改动）

第五轮曾如实写明「第三批 3 个新记号暂无 C++ 基准、用户交付包只含 TS 源码，
不凭空编写」。用户说明它们**当时就已写好并跑过 `make`，只是没随包发出**，
现逐字落地：

| 新增 | 对应 TS 记号 | `name0()` |
|---|---|---|
| `docs/restored/cpp/notations/pps2_precpr.cpp` | `pps2_precpr.ts` | `Parented Predecessor Sequence 2 (precpr)` |
| `docs/restored/cpp/notations/pps4_fourth.cpp` | `pps4_fourth.ts` | `fourth weak Parented Predecessor Sequence 4` |
| `docs/restored/cpp/notations/ppm2_precpr.cpp` | `ppm2_precpr.ts` | `Parented Predecessor Matrix 2 (precpr)` |

`common.h` / `matrix_bms.h` / `main.cpp` / `Makefile` **一个字节未改**（三个文件
自包含，不依赖任何新增枚举，含已删除的 `DEC_SCAN_LE_WIDE` 与只服务 `pps4_fourth`
的 `DEC_SCAN_EQ_WIDE`）；`Makefile` 用 `$(wildcard notations/*.cpp)` 自动纳入。
`cpp/notations/` **30 → 33**，`make -j4`（`g++ -O2 -std=c++17 -Wall`）退出码 0、
`bin/` 33 个可执行；警告仅 3 条 `ppm*.cpp` 的 `static int *base` 未使用（原工程固有）。
`cpp/test.py` 是最早 27 个记号的自洽脚本，本就不覆盖这 3 个，未动。

> `pps4_fourth.cpp` 头注释里的「同 `pps4_v2` 但用 `==` 而非 `<=`」是 11/15 交付时
> 的写法，逐字保留；仓库里已无 `pps4_v2` 记号或 C++ 基准。见
> [`pps4-history.md`](./pps4-history.md)。

### 2) 本仓库独立验证（不照抄交付包数字）

| 检查 | 结果 |
|---|---|
| 三个 `name0()` 与 TS `NOTATION_NAMES` | 握手输出逐字一致 |
| **TS ⇄ 新 C++ 逐条对拍** 3610 条 | **不一致 2 条**，全是 `type0("0")`：TS 判零（`1`）、C++/exe 判后继（`2`），属 11/07 审查修正确定的框架层差异（现有 30 个 C++ 复原版同样如此） |
| 命令 4 展开 / 命令 3 `pred` / 命令 5 `compare0` | 1878 / 806 / 120 条，**均 0 不一致**（命令 5 按协议 `1/2/0` ↔ TS boolean 归一） |
| 命令 4 中 C++ 卡死 | **78 条**，全是多列矩阵列数不齐 / 末行退化，原 exe 不校验定义域、C++ 忠实复原所以卡住；TS 侧有 11/07 护栏能返回 |

语料：序列长度 1..4、值 0..3 全组合（340 个），矩阵 2~4 行 × 1~3 列（126 个）；
仅对 TS `typeOf === '3'` 的极限表达式比命令 4。用户交付包另有更大规模证据：
`07_/evidence/limit-filtered.txt` **34978 条 0 不一致**、
`multicol-precise.txt` **3920 条 / 432 条 C++ 卡死 / 0 不一致**；
`full-diff.txt` 的 5267 条差异归因后只有两类框架差异（命令 1 的 1-based vs
0-based、零/后继 `fs` 短路返回原串）。

**沿用限制**：`ppm2_precpr.cpp` 的 `precpr2()` 是对 Ghidra 输出的按语义直译
（`local_14` 未初始化、`local_4d8[]` 可能越界），对拍只能证明与 TS 一致，
**不能证明与原始 exe 逐字节一致**；这一支没有源 exe 复核过。

### 3) 过程材料入库（逐字，未改写）

| 内容 | 位置 |
|---|---|
| `07_cpp_basis_and_remote_audit/`（12 文件：目录 README + 5 脚本 + 6 份原始输出） | `process-artifacts/临时文件全量整理/07_cpp_basis_and_remote_audit/`（见随附《临时文件全量整理》包） |
| `cpp-basis-3` 的 `README.md`（5,539 B） | [`process-artifacts/cpp-basis-3-README.md`](./process-artifacts/cpp-basis-3-README.md) |
| delta 顶层 `README.md`（4,088 B） | [`process-artifacts/temp-files-delta-README.md`](./process-artifacts/temp-files-delta-README.md) |
| 新增入库说明（含本仓库独立验证） | [`process-artifacts/INTAKE-2026-11-15-delta.md`](./process-artifacts/INTAKE-2026-11-15-delta.md) |

`临时文件全量整理/` 405 → **417 文件**，`process-artifacts/` 共 **463 文件**，
仓库总计 646 → **664 文件**。两份原文是「原包内视角」，其中「远端 646 文件 /
30 个 C++ 基准」是第六/七轮当时的状态，由导航层说明当前状态。

第六轮远端快照审计：commit `7d023f62dd957147b6b6373eb45a5912dddda636`、
736 条目 / 646 文件、33 记号（无 `pps4_v2`）、30 个 C++ 基准（无 `pps4_v2.cpp`）
—— 即第五轮交付包推上远端后的状态；本轮落地 3 个 `.cpp` 后 C++ 基准变成 33。

**未纳入**：下载缓存 `remote_main.zip`（1.1 MB）、远端内容副本、工程文件副本
（`cpp_verify/` / `ts_verify/`）、编译产物（`cpp_verify/bin/` / `ts_verify/index.cjs`）、
已单独交付的 `cpp-basis-3.zip` 本体、内联 heredoc 中间态。复跑依赖与重建步骤见
`07_/README.md` 的「复跑依赖」一节。

### 4) 文档更新（计数 30 → 33）

`README.md` / `docs/README.md`（含 C 节「只收说明」的旧表述）、
[`restored/README.md`](./restored/README.md)、
[`restored/cpp/README.md`](./restored/cpp/README.md)（新增「3 个 C++ 复原基准补齐」一节）、
`restored/cpp/Makefile` 注释、
[`pps-precpr-batch/STATUS.md`](./pps-precpr-batch/STATUS.md) §四（把「暂无 C++ 基准 /
不凭空编写」改为「33 个已齐」+ 实编译与对拍结果）、
[`crosscheck.md`](./crosscheck.md)（C++ 替身自测补 `--only` 用法与 1-based 判读提示）、
[`pps4-history.md`](./pps4-history.md) 与
[`pps4-v2-changes/STATUS.md`](./pps4-v2-changes/STATUS.md)（「回到 30 个」加第六/七轮时效注记）、
[`process-artifacts/README.md`](./process-artifacts/README.md) 与
[`INTAKE-2026-11-15.md`](./process-artifacts/INTAKE-2026-11-15.md)。
所有历史归档原件仍逐字未改写。

### 5) 全套验证

`tsc --noEmit` 零错误、`verify` 全通过、`check-names` 33 个 0 不一致、
`verify:notations` **109/109**、`integration` 33 个记号 0 失败、前端打包通过、
`docs/restored/cpp && make -j4` **33 个可执行 0 错误**、
`tools/crosscheck.py` 语法通过、文件名全 ASCII、导航层相对链接 0 失效。
TS 侧代码与注册表**未改动**，33 个记号输出快照哈希仍为 `1857537815`。

---

## 2026-11-15（第五轮）：删除 V11 错误代码、补齐版本谱系与过程材料

来源：用户同日稍后发来的三个文件 —— `ordinal-interface-temp-files.txt`、
`审查过程临时文件.txt`（两个扩展名 `.txt`、实际是 ZIP 的**临时文件集**）与
`扫码结果3.txt`（程序版本扫描原始结果）；以及用户总结的 **V0~V12 版本谱系**。

用户明确：**「现在把 pps4_v2 删掉吧，我之前说了那是错误代码」**；
并要求「把 docs 更新一下，**对于 pps4 的历史你应该写清楚**」。

### 1) 版本判定（用户口径，逐字保留）

> 上一轮我发的那些更新，大部分基于V12，fPPS4基于V11，PPM2和PPS2基于V7；
> 我无法判断最开始那一批数量最多的都来自哪一个版本，反正这次更新就是对的了。
> 现在这里：pps4是V12版本，由11/1和11/15发送（见我发的文件内容）；
> pps4_v2是V11版本（错误代码），由11/7（大概是这时吧）发送

口径定义、V0~V12 总表、V5 仅改名清单逐字收录在新文档
[`version-lineage.md`](./version-lineage.md)；扫描原文归档为
[`process-artifacts/scan-result-3.txt`](./process-artifacts/scan-result-3.txt)。
两处不确定性如实保留：首批数量最多的那批产物版本无法判断；
11/7 是用户标注的约数。

### 2) 三份 `Ex()` 的实证比对（本轮新做）

两个临时包里正好有三份可直接对照的原文，归一化空白后比对：

| 来源 | 路径（`process-artifacts/临时文件全量整理/` 下） | 判定 |
|---|---|---|
| 11/1 | `01_decompiled_slices/fns/Parented Predecessor Sequence 4/10_Ex.c` | V12，下界 `a[p]-1`、回退循环体内 |
| 11/7 | `05_pps4_v2/pps4_v2_functions_excerpt.c` | V11，下界 0、回退循环外 → **错误代码** |
| 11/15 | `06_pps_precpr_batch/exes/Parented Predecessor Sequence 4.exe.c` | V12，下界 `a[p]-1` |

**11/1 ↔ 11/15：各 51 行，只差 3 行 `undefined4`→`int` 类型标注，逻辑逐字相同**；
11/1 ↔ 11/7 有降级扫描三处实质差异。结论与用户判定一致。

### 3) 删除 V11 错误代码（整体，不留残件）

| 位置 | 动作 |
|---|---|
| `src/notations/pps4_v2.ts` | 删除 |
| `src/notations/index.ts` | 去 import / 注册项，34 → **33** |
| `src/engine/plugins.ts` | 去 `NOTATION_NAMES` / `BUILTINS` 条目，内置 36 → **35** |
| `index.html` | 34 → 33 |
| `src/notations/core/seq.ts` | 删 `DEC_SCAN_LE_WIDE: 4` 及 wide 分支里的 `<=` 支；wide 分支现在只服务 `pps4_fourth`（`DEC_SCAN_EQ_WIDE: 5`），数值 4 留空号并注明 |
| `docs/restored/cpp/common.h` | 删枚举值与 `case` 分支 |
| `docs/restored/cpp/notations/pps4_v2.cpp` | 删除，`cpp/notations/` 回到 **30 个** |
| `tests/verify_notations.mjs` | A7 断言「V11 已从注册表彻底清除」；B 组只留 V12 期望值；C 组 33；D1 哈希 `1844714721` → **`1857537815`**；E2/E3 去掉 v2 对照；**115 → 109 条** |
| `tools/crosscheck.py`、`docs/crosscheck.md` | 去掉 `--exe-map pps4_v2` 复验提示，改为「无对应 exe，默认跳过」 |

**`pps4_fourth` 保留**：它是 V11 来源的**独立变体**（`name0()` 是新名字、
条件 `==`、步骤 3 首段写回 `v`），不是 V11 宽扫描版。它复用「下界 0 /
回退循环外」这个家族共有的骨架，不等于它就是错误代码。

### 4) 两个临时文件集本体入库

此前 [`process-artifacts/README.md`](./process-artifacts/README.md) 写着
「这里只有说明，没有过程产物本体」、多处文档写「切片不在本仓库，跑之前要放回工作区」。
用户把本体发来后逐字归档，**这些说法全部改写**：

| 包 | 条目 | 归档位置 |
|---|---|---|
| `ordinal-interface-temp-files.txt` | **405**（此前 383 条目版本的扩展版，多 `06_pps_precpr_batch/` 22 个） | `process-artifacts/临时文件全量整理/`（见随附《临时文件全量整理》包） |
| `审查过程临时文件.txt` | **36** | `process-artifacts/临时文件全量整理/08_审查过程验证/`（见随附《临时文件全量整理》包） |
| `扫码结果3.txt` | 19,351 B | [`process-artifacts/scan-result-3.txt`](./process-artifacts/scan-result-3.txt) |

中文文件名 `临时文件说明.md` 按仓库 ASCII 约定改名为 `临时文件全量整理/08_审查过程验证/临时文件说明.md`，
**内容一字未改**；入库清单见
[`process-artifacts/INTAKE-2026-11-15.md`](./process-artifacts/INTAKE-2026-11-15.md)。
两包内自带的说明文档是「原包内视角」，其中过时的「不在本仓库」表述原样保留，
由导航层文档说明当前状态。

### 5) 新写 / 改写的文档

| 文档 | 内容 |
|---|---|
| [`version-lineage.md`](./version-lineage.md)（新） | 口径定义、V0~V12 总表、V5 改名清单、资料来源判定（逐字）+ PPS4 专章（实证、exe hash 对应、third/fourth/PPM2/PPS2 的版本来源） |
| [`pps4-history.md`](./pps4-history.md)（新） | **PPS4 完整历史**：版本锚点、四次状态变更时间线、两版规则差异、为什么 fourth 不是 v2、当前代码落点、复核命令 |
| [`pps4-v2.md`](./pps4-v2.md) | 改为「两版 `Ex()` 的技术对照（历史归档）」，状态层指向 `pps4-history.md`；技术内容（546 条对拍、txar 推导）逐字保留 |
| [`pps4-v2-changes/STATUS.md`](./pps4-v2-changes/STATUS.md) | 状态改为「V11 整体删除」；复现脚本的依赖改为指向已入库的 `临时文件全量整理/` |
| [`pps-precpr-batch/STATUS.md`](./pps-precpr-batch/STATUS.md) | 33 记号最终状态、第五轮版本来源判定、计数与哈希更新 |
| [`process-artifacts/`](./process-artifacts/README.md) | 总索引、`temp-files.md`、`pps4-v2-temp.md`、`pps4-v2-changes/scripts/README.md` 里「不在本仓库」的说法同步改写 |
| 各导引文档 | 计数 34 → **33**（复原记号）/ 36 → **35**（内置）/ 31 → **30**（C++ 复原版） |

### 6) 完整保留的内容

11/08 的 A/B 组性能优化、`tree.ts` 连续展开护栏、`bench:notations`、
[`performance.md`](./performance.md) 与全部性能回归；第四轮的 3 个 precpr 新记号
（`pps2_precpr` / `ppm2_precpr` / `pps4_fourth`）及 `core/seq.ts` 的合并成果；
所有历史归档（`pps4-v2-changes/` 的 11/7 快照、`pps-precpr-batch/` 的 12 份原件、
`reviews/`、`process-artifacts/` 原有 4 份说明）**逐字未改写**，只在导航层加状态说明。

### 7) 验证

| 检查 | 结果 |
|---|---|
| 34 → 33 同进程 A/B 快照 | 共同 **33 个记号输出逐字不变**，只有 `pps4_v2` 被移除 |
| `tsc --noEmit` | 零错误 |
| `verify` / `check-names` | 全通过 / **33 个名字 0 不一致** |
| `verify:notations` | **109 / 109** |
| `integration` | 33 个记号初始化 0 失败 |
| `docs/restored/cpp && make` | **30** 个可执行，0 错误 |
| 前端打包 / 导引链接 / ASCII 文件名 | 通过 / 0 失效 / 0 个非 ASCII |

---

## 2026-11-15（第四轮）：第三批 precpr 记号落地、PPS4 版本归位

> **时效提示**：本节是第四轮当时（同日稍早）的记录，其中「34 个记号 / 36 个内置 /
> 31 个 C++ 复原版 / 115 条回归 / 两版并存」都已被第五轮推翻或更新。
> 当前状态见上面的第五轮与 [`pps4-history.md`](./pps4-history.md)。

来源：用户 11/15 交付的两个 ZIP（扩展名均为 `.txt`）：
`docs-pps-precpr-batch.txt`（4 份 md + 4 份 evidence + 4 个脚本，逐字归档为
[`pps-precpr-batch/`](./pps-precpr-batch/README.md)）与
`src-notations.txt`（`src/notations/` 40 个文件）。
用户明确三点：① 11/08 把 `pps4_v2` 扶正为 `pps4` 是**错误决定**；
② 任何代码不再「做 v2」，按交付包来；③ **保留 11/08 的全部代码优化**。
逐文件判定、合并策略与限制见 [`pps-precpr-batch/STATUS.md`](./pps-precpr-batch/STATUS.md)。

### 1) 哪些是「真正不一样的」

40 个交付文件 vs 落地前仓库：**4 个新增**、**20 个逐字相同**、**16 个同名不同**。
16 个里只有 **3 个是本轮真改动**，其余 **13 个是用户包较旧造成的回退差异**
（时间戳 11/07 21:14 甚至 11/01 12:13），覆盖会回退 11/07 审查修正与 11/08 性能优化，
**一律不覆盖**。

| 本轮真改动 | 处理 |
|---|---|
| [`../src/notations/core/seq.ts`](../src/notations/core/seq.ts)（11/15，10,950 B） | **合并**：取用户新规则（`DEC_SCAN_EQ_WIDE: 5`、`ppsPrecpr()`、`ppsEx` 的 `precprMode`/`fourthMode`、恢复 `DEC_SCAN_LE`），补回仓库较新的 4 处内容（`"0"` 零表达式特判、`fsLimit` 0-based、`seqCompare` 去 502 数组、版本注释） |
| [`../src/notations/pps4.ts`](../src/notations/pps4.ts) | 按交付原样：回到 11/1 原版 `DEC_SCAN_LE` |
| [`../src/notations/index.ts`](../src/notations/index.ts) | 按交付原样：注册表 30 → 34 |

### 2) 新增 / 恢复的 4 个记号

| id | `name` | 规则 |
|---|---|---|
| `pps2_precpr` | `Parented Predecessor Sequence 2 (precpr)` | 步骤 1 加 `precpr` 后缀比较过滤 |
| `ppm2_precpr` | `Parented Predecessor Matrix 2 (precpr)` | `descendOrFall` 分 `precpr` / `precpr2` 两支 |
| `pps4_fourth` | `fourth weak Parented Predecessor Sequence 4` | `DEC_SCAN_EQ_WIDE` + 步骤 3 首段写回 `v` |
| `pps4_v2` | `Parented Predecessor Sequence 4 (v2)` | 11/7 宽扫描实现恢复为**独立记号**，不再冒充 `pps4` |

### 3) 配套改动

| 位置 | 改动 |
|---|---|
| [`../src/engine/plugins.ts`](../src/engine/plugins.ts) | `NOTATION_NAMES` + `BUILTINS` 各加 4 条；计数 30 → 34 / 32 → 36 |
| [`../index.html`](../index.html) | 「其余 30 个记号」→ 34 |
| [`../tests/verify_notations.mjs`](../tests/verify_notations.mjs) | A7 改写为版本归位；B 组把两版 PPS4 期望值分别固化；C 组 30 → 34；D1 快照哈希 `1506148283` → **`1844714721`**；新增 E 组（12 条展开 + 3 条差异断言 + 4 条名字断言 + 1 条短路说明）。**95 → 115 条** |
| [`../docs/restored/cpp/common.h`](./restored/cpp/common.h) | 恢复 `DEC_SCAN_LE: 1` 与 default 分支判定；`LE_WIDE` 归 `pps4_v2` |
| [`../docs/restored/cpp/notations/pps4.cpp`](./restored/cpp/notations/pps4.cpp) | 改回 `DEC_SCAN_LE` |
| `docs/restored/cpp/notations/pps4_v2.cpp` | 从 `pps4-v2-changes/changed-files/cpp/` 的 11/7 副本恢复（**第五轮已删除**） |
| [`./pps4-v2.md`](./pps4-v2.md)、[`./pps4-v2-changes/STATUS.md`](./pps4-v2-changes/STATUS.md) | 状态改写：11/08 扶正是误判，11/15 两版并存 |
| 各导引文档 | 计数 30 → 34 / 32 → 36（内置）/ 30 → 31（C++）；[`crosscheck.md`](./crosscheck.md) 补 PPS4 版本口径与 `--exe-map` 复验提示 |
| [`./bench-baseline.json`](./bench-baseline.json) | 追加 `full_round3_34_notations`（34 记号全量测速原始数据） |
| [`../tools/crosscheck.py`](../tools/crosscheck.py) | 注释：34 个记号、默认跳过 8 个、PPS4 版本口径提示 |

### 4) 完整保留的 11/08 优化

`core/matrix.ts`（`txmaFast` 快路径 + 回退、`matrixParse` 合并解析、`matrixCompare` 去 slice）、
`core/notation.ts`（`usePm` / `pred` 空数组）、`core/bms.ts`（去 `fill(0)`）、
两个 `zero_y*.ts` 的 `usePm = true`、`src/core/tree.ts` 的连续展开护栏、
`tests/bench_notations.mjs` + `npm run bench:notations`、`docs/performance.md`
与全部性能回归（D 组）——**一个字节都没动**。

### 5) 验证

| 检查 | 结果 |
|---|---|
| 原 30 个记号的输出快照（8 语料 × 6 次调用 + 64 组 `less`） | **29 个逐字不变，只有 `pps4` 按预期回到 11/1 原版** |
| 4 个新增/恢复记号的展开 vs `evidence/behavior-diff-*.txt` | **12/12 一致** |
| `pps4` / `pps4_v2` 命令 4 在 C++ 复原版 ⇄ TS | 6/6 一致 |
| `tsc --noEmit` | 零错误 |
| `verify` / `check-names` | 全通过 / **34 个名字 0 不一致** |
| `verify:notations` | **115 / 115** |
| `integration` | 34 个记号初始化 0 失败 |
| `bench:notations` 全 34 记号 | **0 异常**（护栏继续生效） |
| 前端打包 / 链接 / ASCII 文件名 | 通过 / 0 失效 / 0 个非 ASCII |

### 6) 明确未纳入 / 限制

- 第三批 3 个新记号的 **C++ 复原版不在用户交付包内**，本仓库不凭空编写；
  `cpp/notations/` 现有 31 个（原 30 + 恢复的 `pps4_v2.cpp`）。
- `ppm2_precpr.ts` 的 `matPrecpr2()` 是对 Ghidra 不可靠区域的按语义直译，
  **未经源 exe 复核**（原文档已写明，本轮照录）。
- 一处已知差异：`pps4_fourth` 对 `4 1 0,0,0,0,0` 给原串，而 evidence 给
  `0,0,0,0`——因为本仓库保留 11/07 的「零/后继 `fs` 短路」修正（E4 已固化为断言）。
- 细分历史归档（`pps-precpr-batch/` 的 12 份原件、`pps4-v2-changes/`、
  `reviews/`、`process-artifacts/`）**逐字未改写**，只在导航层加状态说明。

---

## 2026-11-08（第三轮）：性能优化落地、展开树 OOM 护栏、全记号测速

来源：用户要求「把这些改动（包括 PPS4 那些）都落地，B 组那些也可以试一下」。
完整技术记录见 [`performance.md`](./performance.md)，原始数据见
[`bench-baseline.json`](./bench-baseline.json)。

**硬约束**：本轮不改任何记号的输出，也不改与序数尺 / 展开树 / `validate` 逼近链
的组合行为。全量输出快照（30 记号 × 8 语料 × 6 次调用 + 64 组 `less`）优化前后
**JSON 逐字相同**，FNV-1a 哈希 `1506148283` 固化进回归组 D。

### 1) A 组：纯内部优化（5 个文件）

| 文件 | 改动 |
|---|---|
| [`../src/notations/core/matrix.ts`](../src/notations/core/matrix.ts) | `matrixCompare()` 去掉 `concat(pad)` 与每行两次 `slice`，改成按偏移直接比 300 格 |
| [`../src/notations/core/seq.ts`](../src/notations/core/seq.ts) | `seqCompare` / `seqCompare1` 去掉多余的 502 元素数组 |
| [`../src/notations/core/notation.ts`](../src/notations/core/notation.ts) | `pred()` 空序列返回 `[]`；`pm` 改空数组 + `usePm` 开关 |
| [`../src/notations/zero_y.ts`](../src/notations/zero_y.ts)、[`../src/notations/zero_y_super_non_lifting.ts`](../src/notations/zero_y_super_non_lifting.ts) | 打开 `usePm = true`（全仓库仅这两个记号读 `pm`） |
| [`../src/notations/core/bms.ts`](../src/notations/core/bms.ts) | 301 元素数组不再预填 0，未写位置按 `?? 0` 读 |

### 2) B 组：试过之后的落地与调整

- **B6 `txma` 线性解析**：落地为「快路径 + 回退」。新增 `txmaFast()` 单游标扫描
  标准矩阵串；嵌套 / 未闭合 / 非数字 / 尾部多余内容一律返回 `null`，交给
  `txmaLegacy()`（原逐字符模拟，原样保留）。同进程 A/B 实测纯解析 **1.25×**，
  真实语料 68 条快路径 68/68 命中。
- **B7 `matrixType0` 只解析末行**：**换了形态**。`ymode 0/1` 的列数推断依赖第 2 行，
  只解析末行拿不到 `cols`；等价收益改由 A4 取得。
- **A4 合并解析**：新增 `matrixParse()`，一次解析同时给出 `m / rows / cols /
  typeCode`；`MatrixNotation.fs()` 把原本的两遍解析合并。`matrixType0()` 保留轻量
  实现，不给 `typeOf()` 添复合对象分配。

### 3) 展开树连续展开护栏（bug 修复）

[`../src/core/tree.ts`](../src/core/tree.ts) 加 `CONTINUOUS_EXPAND_GUARD = 10_000`：
`click(..., continuous=true)` 的 `for(;;)` 单次最多插入 1 万节点。
四个 PPS4 弱化变体（`pps4_weak` / `pps4_second` / `pps4_third` /
`pps4_extremely_weak`）原本连续展开出的新节点始终判为极限，15 秒吃满 1 GB 堆
后 V8 直接 OOM；现在同步返回、行数停在 10003，耗时 5~28 ms。
**只加护栏、不改展开规则**；正常记号连续展开 8 次的行数与优化前逐字一致。

### 4) 测速工具与回归

| 新文件 | 内容 |
|---|---|
| [`../tests/bench_notations.mjs`](../tests/bench_notations.mjs) | 覆盖全部 30 个记号的基准：5 个协议原语 + `firstExceeding` / `validate` 冷路径 + 序数尺 draw / wheel / 展开树 click；每记号独立子进程 + timeout + 堆上限 |
| [`../package.json`](../package.json) | 新增 `npm run bench:notations` |
| [`bench-baseline.json`](./bench-baseline.json) | 同进程 A/B 加速比 + 落地前 / 后全 30 记号原始数值 |
| [`performance.md`](./performance.md) | 热点定位、A/B 组取舍、验证、明确不改项、复现命令 |

[`../tests/verify_notations.mjs`](../tests/verify_notations.mjs) 新增 **D 组 4 条**
（95 → 99）：D1 全量输出快照哈希、D2 40 条畸形矩阵串逐字一致、
D3 四个弱化变体连续展开不再 OOM 且行数有界、D4 正常记号连续展开 8 次行数不变。

### 5) 收益（同进程 A/B，优化前 / 后两份 bundle 同时载入、交替调用、5 轮中位数）

| 指标 | 10 个代表记号 | 矩阵系 7 个 |
|---|---|---|
| `fs` | **1.60×** | **1.75×** |
| `less` | **1.47×** | **1.53×** |
| `firstExceeding` | **1.37×** | **1.40×** |
| `typeOf` / `pred` / `fsLimit` | 1.01× / 1.02× / 0.99×（持平） | — |

> 上一轮评估里跨批次测出的 `less 2.18×` 受机器负载影响，本轮一律以同进程 A/B 为准。

### 6) 验证

| 项 | 结果 |
|---|---|
| 全量输出快照逐字一致 | ✅ |
| `txma` 快路径 / 回退差分 fuzz：3527 语料 × 2 种 C × 3 种 ymode = **21162 组** | **0 mismatch** |
| `verify:notations` | **99 / 99** |
| `verify` / `check-names`（30 一致）/ `integration`（30 记号 0 失败）/ 前端打包 | ✅ |
| `bench:notations` 全 30 记号 | **0 异常**（护栏修好后 4 个弱化变体不再 OOM） |
| 仓库内文件名全 ASCII / 导引文档相对链接 | 0 个非 ASCII / 0 个失效 |

### 7) 明确未纳入

`txar()` 的固定 501 预分配（改成短数组会让 `zero_y` 的 `fs` 慢 2 倍）、
`Int32Array`（越界写静默丢失会改语义）、`fs(n)` 块数偏移与各记号 `ex()` 规则、
`firstExceeding` 二分 / `BoundedCache`、LELS / RRSS / RCS / PPS 家族的定义层偏差。
理由见 [`performance.md`](./performance.md) 第六节。

---

## 2026-11-08（第二轮）：全 ASCII 文件名 + 对拍工具入库

来源：用户要求「整个仓库不要出现中文文件名」，并指出对拍工具没写进文档。

### 1) 文件名规范化

上一轮交付 zip 里 `docs/reviews/` 仍有 **14 个中文文件名**（11 份审查报告 +
`审查基准材料汇编.md` / `不一致明细.txt` / `对拍报告.json`），且 zip 未设 UTF-8
标志，在部分工具里显示为乱码。本轮统一改为 ASCII 并重建交付包：

| 原名 | 现名 |
|---|---|
| `0-Y实现审查报告.md` 等 10 份 + `Parented_BMS源码对照报告.md` | `audit-0-Y.md` … `audit-RRSS.md`、`audit-Parented-BMS-source.md` |
| `审查基准材料汇编.md` | `audit-reference-materials.md` |
| `不一致明细.txt` | `audit-diff-details.txt` |
| `对拍报告.json` | `audit-crosscheck-summary.json` |

所有引用这些文件的链接（[`README.md`](./README.md)、根 README、`reviews/README.md`、
`process-artifacts/README.md`、`CHANGELOG.md`）同步更新，校验 0 个失效链接。

**正文里残留的历史中文名也一并清理**：`ONP2协议与还原说明.md` 的 6 处引用
（`ONP2-protocol-and-restoration.md`、`original-vb-project.md`、`src/core/state.ts`
注释、还原出的 VB 工程 `.vbproj` / `.vb` / README）改为 ASCII 名并加注；
`审查文稿_11篇+基准汇编.zip` 改为 `audit-reports-and-reference.zip`。
这些改动只涉及文件名引用，不改技术内容。

**保留的例外（外部数据，不是仓库内文件名）**：

- `tools/crosscheck.py` 里 `EXE_MAP` 的**值**：用户提供的 26 个原始 exe 名
  （含 `0-Y超无提升`、`BMS行延伸无ceiling`、`LELS(ω进制阵)` 等），脚本按原名查找，必须逐字保留；
- `reviews/audit-crosscheck-summary.json` 数据里记录的原 exe 名；
- 「原名 → 现名」对照表里出现的旧名（`tools/README.md`、本文件、`crosscheck.md`）。

约定写入 [`README.md`](./README.md) 的 G 组、根 README / README_EN 的文档章节、
[`tools/README.md`](../tools/README.md)。

### 2) 对拍工具入库

| 新文件 | 来源 / 内容 |
|---|---|
| [`../tools/crosscheck.py`](../tools/crosscheck.py) | 原 `对拍.py`。改为 ASCII 产物名与输出目录；`--repo` 默认指向 `tools/` 的上一级（仓库根）；docstring 里的命令改成 `python tools/crosscheck.py` |
| [`crosscheck.md`](./crosscheck.md) | 原 `对拍使用说明.md`。补齐 26 个 exe 映射、EOF 后退出的进程模型、报告判读、参数速查、C++ 替身自测、PPS4 替换后的映射说明、历史产物归档 |
| [`../tools/README.md`](../tools/README.md) | `tools/` 目录说明 + 原名→现名对照表 |

产物名也全部 ASCII 化（运行产物不进仓库）：

| 原名 | 现名 |
|---|---|
| `对拍结果/` | `crosscheck-results/` |
| `对拍报告.json` | `crosscheck-report.json` |
| `不一致明细.txt` | `diff-details.txt` |
| `命令与结果.jsonl` | `commands.jsonl` |
| `握手名不一致.txt` | `name-mismatch.txt` |

**验证**：`python tools/crosscheck.py --help` 正常；`py_compile` 通过；
拿 `docs/restored/cpp/bin` 的 C++ 复原版当替身跑 `zero_y` / `stos` 共 148 条命令，
四个 ASCII 产物全部生成、报告结构正确（差异是 C++ 替身的已知口径，见 `crosscheck.md` 末节）。

### 3) 导引更新

[`README.md`](./README.md)（快速导航 + 目录树 + F/G 两组 + 文件名约定）、
根 [`../README.md`](../README.md) / [`../README_EN.md`](../README_EN.md)
（目录树 + 文档表格 + 约定注记）、[`../INTEGRATION.md`](../INTEGRATION.md)（导航表）、
[`reviews/README.md`](./reviews/README.md)（产物归档来源 + 怎么读第 5 条）、
[`process-artifacts/README.md`](./process-artifacts/README.md)、
[`IMPLEMENTATION-NOTES.md`](./IMPLEMENTATION-NOTES.md)（交叉验证工具入口）。

**校验**：仓库内文件名与交付 zip 条目 **100% ASCII**；
14 份导引文档相对链接 0 失效；`verify` / `check-names`（30 个一致）/
`verify:notations`（95/95）/ `integration` / 前端打包全通过。

---

## 2026-11-08（第一轮）：删除旧 PPS4，v2 提升为唯一的 `pps4`

来源：用户确认 11/1 那份 `pps4` 复原版有问题（与用户提供的 exe 在命令 4 上不符），
按 [`pps4-v2.md`](./pps4-v2.md) 与 [`pps4-v2-changes/`](./pps4-v2-changes/README.md)
已记录的两版对照，把 11/7 的实现扶正。

### 代码

| 动作 | 文件 |
|---|---|
| 删除 | `src/notations/pps4_v2.ts`、`docs/restored/cpp/notations/pps4_v2.cpp` |
| 替换内容 | `src/notations/pps4.ts`、`docs/restored/cpp/notations/pps4.cpp`（改用 `DEC_SCAN_LE_WIDE`，`name` / `name0()` 去掉 `(v2)` 后缀） |
| 注册表 | `src/notations/index.ts`（31 → 30）、`src/engine/plugins.ts`（删 `pps4_v2` 的 `NOTATION_NAMES` 与 `BUILTINS` 条目） |
| 共通框架 | `src/notations/core/seq.ts`、`docs/restored/cpp/common.h`：删 `DEC_SCAN_LE` 枚举与分支（数值 1 留空号），简化 `ppsEx` 的 `default` 分支；`DEC_SCAN_LE_WIDE` 的注释改为「当前 PPS4」 |
| 构建脚本 | `docs/restored/cpp/Makefile` / `main.cpp` / `test.py` 注释里的 27 / 31 → 30 |
| 页面 | `index.html`「其余 31 个记号」→ 30 |
| 测试 | `tests/verify_notations.mjs`：新增 A7「PPS4 替换」组（30 个记号、无 `pps4_v2`、name 无后缀），B 组 `pps4` 期望值换成 exe 口径并补 4 条用例；88 → **95** 条 |

**验证**：C++ `make` 产出 30 个可执行；`pps4` 的命令 4 在 C++ / TS 两侧逐条一致
（`0,1→0,0`、`0,1,2→0,1,1`、`2,1→2,2` 等）；
`verify` / `check-names`（30 个一致）/ `verify:notations`（95/95）全通过；
`integration` 30 个记号初始化 0 失败。

### 文档

| 文件 | 改了什么 |
|---|---|
| [`pps4-v2.md`](./pps4-v2.md) | 改写为「当前实现基准」：开头声明旧版删除、v2 扶正；命名节去掉 `(v2)`；`txar` 影响面 10 → 9 个记号；新增「2026-11-08 替换清单」一节 |
| [`README.md`](../README.md) / [`README_EN.md`](../README_EN.md) | 内置 33 → 32、复原 31 → 30、回归 88 → 95、docs 树与第十节表格的 PPS4 条目 |
| [`INTEGRATION.md`](../INTEGRATION.md) | 「PPS4 另一版本」附节改写为「PPS4 替换」，列变更表；文档导航拆成「当前实现」与「历史归档」两行 |
| [`./README.md`](./README.md) | 31 → 30；PPS4 快速导航与目录树条目；B 组补「归档是 11/7 快照」提示 |
| [`IMPLEMENTATION-NOTES.md`](./IMPLEMENTATION-NOTES.md) | §2.2 / §2.5 的 `pps4_v2` 表述改为替换说明；§3 / §4 计数 31 → 30 |
| [`reviews/README.md`](./reviews/README.md) | 审查对象注明「当时 31 个，现 30 个」 |
| [`process-artifacts/README.md`](./process-artifacts/README.md) | 27 + 4 → 27 + 3；注明 `pps4_v2` 已并入 `pps4` |
| [`restored/README.md`](./restored/README.md) / [`restored/cpp/README.md`](./restored/cpp/README.md) | 31 → 30；「关于 `pps4_v2.cpp`」改为「关于 `pps4.cpp`（替换）」；cpp README 附节补替换说明 |
| [`pps4-v2-changes/STATUS.md`](./pps4-v2-changes/STATUS.md) | **新增**：历史快照的状态提示（原归档内文件一字未改） |

**逐字保留、未改写**：`pps4-v2-changes/` 内 `01`~`04`、`scripts/README.md`、
`changed-files/`、`02-behavior-diff.txt`；`process-artifacts/` 内 4 份原件；
11 份审查报告与 `audit-reference-materials.md`。这些文件里的 `pps4_v2` 路径与计数
是**当时的状态**，由新增的 `STATUS.md` 与上述导引层说明统一交代。

---

## 2026-11-07（第三轮）：文档补充与导引更新

来源：用户提供的 3 个工作区临时包（扩展名 `.txt`，实为 ZIP）与此前 11 份实现审查文稿。

### 新增到 `docs/`

| 路径 | 文件数 | 内容 |
|---|---|---|
| `docs/reviews/` | 14 | 11 份实现审查 / 源码对照报告、`audit-reference-materials.md`、`audit-diff-details.txt`、`audit-crosscheck-summary.json`，全部逐字归档；另新写 `README.md` 索引 |
| `docs/pps4-v2-changes/` | 22 + 2 | PPS4 v2 修正的完整归档（原包全量：`01`~`04`、`02-behavior-diff.txt`、`scripts/`、`changed-files/`），另从临时包补入 2 份诊断原始输出 |
| `docs/process-artifacts/` | 5 | 3 个临时包的 4 份原始 README + 新写的 `README.md` 总索引 |
| `docs/CHANGELOG.md` | 1 | 本文件 |

**明确未纳入工程仓库**的过程产物：383 个 Ghidra 反编译切片、废弃草稿、漏删探针、
`workspace-extras` 里的交付物副本 / tarball 缓存 / 两份远端仓库快照。
清单、来源与「已删除且无法恢复」的文件见 [`process-artifacts/README.md`](./process-artifacts/README.md)。

### 重写的导引文档

| 文件 | 改了什么 |
|---|---|
| [`README.md`](./README.md) | 改为 `docs/` 总导航：按用途的快速导航表、完整目录树、五组分组说明；保留原有 VB 标识符对照与已修 bug 表；修正「原 VB 源码未收入本仓库」的过时表述 |
| [`../README.md`](../README.md) | 目录树补 `verify_notations.mjs` 与 docs 三组新目录；第十节「移植依据文档」扩为完整文档导航；致谢补资料来源 |
| [`../README_EN.md`](../README_EN.md) | 同步更新目录树与第 10 节 Documentation（英文） |
| [`../INTEGRATION.md`](../INTEGRATION.md) | PPS4 两处链接指向完整归档与 `03-txar-fix.md`；末尾加「文档导航」附节 |
| [`restored/README.md`](./restored/README.md) | 开头加上级文档导航；PPS4 链接补完整归档 |
| [`restored/cpp/README.md`](./restored/cpp/README.md) | 开头加上级文档导航 |
| [`IMPLEMENTATION-NOTES.md`](./IMPLEMENTATION-NOTES.md) | 开头补配套资料导航 |

**逐字保留、未改写**的细分文档：11 份审查报告、`audit-reference-materials.md`、
`pps4-v2-changes/` 内 `01`~`04` 与 `scripts/README.md`、`process-artifacts/` 内 4 份原件、
`pps4-v2.md`、`ONP2-protocol-and-restoration.md`、`original-vb-project.md`，
以及 `restored/vb/` 下还原出的原 VB 工程 README（文件名带 `docs__restored__vb__` 前缀，
按原工程目录结构保留，`.vbproj` 要能直接构建，不宜改动）。
这些文档中的路径按**原包内视角**书写，个别指向工作区或已交付 zip，不是本仓库路径。

> 「导引性 README」与「某次更改的细分归档」的边界：本轮改的是根 `README.md` /
> `README_EN.md`、`docs/README.md`、`docs/restored/README.md`、
> `docs/restored/cpp/README.md` 与 `INTEGRATION.md` 这类导航文件；
> `docs/pps4-v2-changes/README.md` 与 `scripts/README.md` 是 PPS4 那轮更改的
> 归档总说明，按原样保留，只在导引层登记，不改写。

### 校验

- 10 份导引文档的相对链接全部解析成功（0 个失效）。
- 代码与测试未改动；`npm run verify` / `check-names` / `verify:notations`（**当时** 88 条）
  / `integration`（**当时** 31 个记号初始化 0 失败）结果见
  [`IMPLEMENTATION-NOTES.md`](./IMPLEMENTATION-NOTES.md) §3。11/8 替换 PPS4 后分别为
  95 条与 30 个记号。
- `docs/` 不在 `tsconfig.json` 的 `include`（`["src"]`）里，也不被 vite 处理，
  增删文档不影响 `npm run build`。

---

## 2026-11-07（第二轮）：实现审查后的代码修正

改了 12 个 `.ts` 文件，新增 `tests/verify_notations.mjs`（88 条回归）与
[`IMPLEMENTATION-NOTES.md`](./IMPLEMENTATION-NOTES.md)：

- 修：两位数矩阵解析、零表达式 `typeOf`、`fsLimit` 统一 0-based、零/后继 `fs` 短路、
  `pred` 协议、CpS / LELS / 0-Y 的死循环与栈溢出护栏。
- 保留：`fs(n)` 块数偏移、PPS 家族三处实质偏差、LELS 差值表与坏根、RCS fallback、
  RRSS 坏根与降链、`less` 字典序、PPM 名字归属——理由见 `IMPLEMENTATION-NOTES.md` §2。
- 同步更新 `README.md` / `README_EN.md` / `INTEGRATION.md` / `package.json`，
  加 `npm run verify:notations` 脚本。

判定依据：11 份实现审查报告（现归档于 [`reviews/`](./reviews/README.md)）。

---

## 2026-11-07（第一轮）：PPS4 另一 exe 版本

用户提供了第二份 `Parented Predecessor Sequence 4.exe.c`（覆盖 11/1 那份），
新增记号 `pps4_v2`（注册表 30 → 31），并顺带修正 `txar()` 步进公式。
完整归档见 [`pps4-v2-changes/README.md`](./pps4-v2-changes/README.md)，
当前实现说明见 [`pps4-v2.md`](./pps4-v2.md)，工程侧说明见
[`../INTEGRATION.md`](../INTEGRATION.md) 的「附：PPS4 替换」。
> 该节的 `pps4_v2` 是 11/7 的临时命名，2026-11-08 已扶正为 `pps4` 并删除旧版，
> 见本文件「2026-11-08（第一轮）」一节。

---

## 更早

- 复原记号接入宿主 / 序数尺 / 展开树（现 30 个）：[`../INTEGRATION.md`](../INTEGRATION.md)
- 性能优化与 185 项自检脚本：见根 README 的性能章节与 `tests/verify.ts`
- 网页版移植本身与协议依据：[`ONP2-protocol-and-restoration.md`](./ONP2-protocol-and-restoration.md)、
  [`original-vb-project.md`](./original-vb-project.md)
