# 对拍工具：仓库 TS 记号 ⇄ ONP2 exe

> 脚本：[`../tools/crosscheck.py`](../tools/crosscheck.py)（原名 `对拍.py`，入库后改为 ASCII 名）。
> 仓库内**所有文件名一律 ASCII**；本文提到的中文字符串都是**用户提供的原始 exe 文件名**，
> 属于外部数据、由脚本按原名查找，不是仓库内文件名，也不要改名。
> 历史轮次的产物已归档在 [`reviews/`](./reviews/README.md)。
>
> 脚本内置的 `EXE_MAP` 覆盖**仓库全部 33 个记号**（2026-11-22 起）；手上只有 26 个常用 exe
> 也能跑，缺的会打印「跳过」并记进报告。exe 的版本按发行包挑（V0 `240403` ~ V12 `260510`，
> 见 [`version-lineage.md`](./version-lineage.md)）：做法、版本表和 2026-11-22 的复跑结果见本文
> [「用发行包里的原始 exe 复跑」](#用发行包里的原始-exe-复跑33-个记号2026-11-22)。

## 它做什么

`tools/crosscheck.py` 把 `src/notations/*.ts` 的 33 个记号打包成一个**和 exe 完全同构的
ONP2 控制台程序**，然后把同一批命令流分别喂给 exe 和 TS，逐行比对输出。

两边都走协议原文那五条命令，所以差异一定是实现差异，不会是适配层造成的：

| 命令（每个 token 一行） | TS 插件方法 | 输出 |
|---|---|---|
| `1` `<n>` | `fsLimit(n)` | Limit 基本列第 n 项 |
| `2` `<expr>` | `typeOf(expr)` | `1`=0 / `2`=后继 / `3`=极限 |
| `3` `<expr>` | `pred(expr)` | 前继序数 |
| `4` `<n> <expr>` | `fs(n, expr)` | 基本列第 n 项 |
| `5` `<a> <b>` | `less(a,b)` | `2`=a<b / `1`=a≥b |

启动后的前两行握手（`Ordinal Notation Protocol 2` + 记号名）会跳过，只比对命令结果。
**表达式语料不靠猜**：先用 exe 的命令 1 产出一批合法表达式，再拿这批串去跑命令 2/3/4/5，
所以逗号序列、矩阵、括号串、空格序列、含 `w` 的 STOS 等形态都能自动覆盖。

---

## 三步跑起来

1. 把 exe 放到仓库根目录（或放别处，用 `--exe-dir` 指过去）。有几个放几个，缺的会自动跳过。
2. 在仓库根目录跑一次 `npm install`（要的是 `esbuild`；仓库自带 `package.json`）。
3. 从仓库根目录运行：

```bash
python tools/crosscheck.py                       # 全量（33 个记号里，有 exe 的都跑）
python tools/crosscheck.py --only zero_y,stos    # 只挑两个，快速试水
python tools/crosscheck.py --limit-n 12 --fs-ns 0,1,2,3,5,10 --deep   # 加深
python tools/crosscheck.py --no-mutate           # 不喂非法串，少触发原 exe 崩溃
```

全量默认约 4000+ 条命令，实测 3~4 分钟。需要 Node.js；Windows 上直接跑 exe，
Linux/macOS 装了 wine 会自动启用。若 `esbuild` 不在常规位置，用
`--esbuild /path/to/esbuild` 指定。

> ⚠️ 原 exe 对「0 / 后继表达式」调命令 4 时会崩并弹 Windows 的错误框。
> 批量跑建议加 `--no-mutate`；要彻底不弹窗，在调用方（或包装脚本）里设一次
> `SetErrorMode(SEM_NOGPFAULTERRORBOX)` —— Windows 上子进程会继承，不改系统设置。

> 实测提醒：这批 exe 在 stdin EOF 后**不会退出**（继续等下一条命令），所以
> `subprocess.run(['0-Y.exe'], input=b'2\n0\n', timeout=5)` 会一直卡到超时——
> 哪怕结果早就打印在 stdout 里了。

---

## 关于「exe 在 EOF 后不退出」

脚本**不再等进程结束**，而是按协议数 stdout 行数：

| 调用 | 期望行数 | 构成 |
|---|---|---|
| `run_batch` | `2 + len(cmds)` | 两行握手 + 每条命令一行 |
| `run_one` / `handshake` | `3` | 两行握手 + 一条命令的结果 |

实现上是 `Popen` + 后台线程逐行读 stdout，读够行数立刻 `terminate()`；
另有线程排空 stderr，防止 stderr 管道被写满反过来把 exe 卡住。
进程若正常退出（stdout EOF）也会立即收尾，不必等满超时。由此带来三点：

- `--timeout` 的含义是**「等够输出行的上限」**，不再是等进程退出；
- 真卡死（活着但不输出）仍判为 `TIMEOUT__`，并整批回退成逐条单跑定位是哪条命令；
- terminate 之后 stdout 会 EOF，代码先把「超时」记账再收尾，不会把卡死误标成崩溃。

批量喂命令时 stdin 写入在主线程，默认 `--chunk 24` 的 payload 只有几 KB，
远小于管道缓冲；若把 `--chunk` 调到几百以上，留意别让单次写入过大。

---

## 33 个 exe → TS 记号映射（脚本内置，无需配置）

仓库 33 个记号**全部**在表里，一条不缺；只是后 7 个的 exe 只存在于发行包里。
手上只有 26 个 exe 也能照常跑：缺的那个只打一行「跳过：找不到 …」，不中断整轮。

| 你的 exe | 仓库 id / 文件 |
|---|---|
| `0-Y.exe` | `zero_y` |
| `0-Y超无提升.exe` | `zero_y_super_non_lifting` |
| `Bashicu Matrix.exe` | `bashicu_matrix` |
| `BM4.1.exe` | `bm41` |
| `BMS Stronf.exe` | `bms_stronf` |
| `BMS Upgradissimo.exe` | `bms_upgradissimo` |
| `BMS行延伸无ceiling.exe` | `bms_row_extend` |
| `Coprime Sequence.exe` | `coprime` |
| `HIUN.exe` | `hiun` |
| `KP hydra.exe` | `kp_hydra` |
| `LELS(ω进制阵).exe` | `lels` |
| `LPrSS.exe` | `lprss` |
| `Multiple Father Sequence System.exe` | `mfss` |
| `Parented BMS.exe` | `parented_bms` |
| `Parented Predecessor Matrix 00T.exe` | `ppm00t` |
| `Parented Predecessor Matrix 3.exe` | `ppm3` |
| `Parented Predecessor Matrix.exe` | `ppm` |
| `Parented Predecessor Sequence 3.exe` | `pps3` |
| `Parented Predecessor Sequence 4.exe` | `pps4` |
| `Parented Predecessor Sequence.exe` | `pps2` |
| `Parented PrSS.exe` | `prss_parented` |
| `PSS hydra.exe` | `pss_hydra` |
| `Remainder Retention Sequence System.exe` | `remainder_retention` |
| `Residue Class Sequence.exe` | `residue_class` |
| `Simplified -2-Y.exe` | `simplified_minus2y` |
| `STOS.exe` | `stos` |
| `Parented Predecessor Sequence 4 weak.exe` | `pps4_weak` |
| `Parented Predecessor Sequence 4 second.exe` | `pps4_second` |
| `Parented Predecessor Sequence 4 third.exe` | `pps4_third` |
| `Parented Predecessor Sequence 4 extremely weak.exe` | `pps4_extremely_weak` |
| `Parented Predecessor Sequence 4 fourth.exe` | `pps4_fourth` |
| `Parented Predecessor Sequence 2.exe` | `pps2_precpr` |
| `Parented Predecessor Matrix 2.exe` | `ppm2_precpr` |

> 后 7 条是 2026-11-22 从发行包补进内置表的（此前需要 `--exe-map` 手动追加）。
> 它们在 V11/V12 与 V7 之间有过更新或被删除，**取哪一版见下文
> [「用发行包里的原始 exe 复跑」](#用发行包里的原始-exe-复跑33-个记号2026-11-22)**，
> 版本谱系见 [`version-lineage.md`](./version-lineage.md)。
> 若你手上的脚本还是没有这 7 条，用 `--exe-map` 追加即可：
> `python tools/crosscheck.py --exe-map '{"pps4_weak":"Parented Predecessor Sequence 4 weak"}' --only pps4_weak`

**PPS4 版本判定（2026-11-15 第五轮）**：11/08 把宽扫描版扶正为唯一 `pps4` 是误判；
11/15 第三批的 `pps4.exe.c` 回到 11/1 原版（**V12**，下界 `a[p]-1`），
11/7 那份宽扫描实现是 **V11 错误代码，已整体删除**，仓库里不再有对应记号。
现在上表 `"pps4": "Parented Predecessor Sequence 4"` 指向 V12。

> ⚠️ 若你手上那份 `Parented Predecessor Sequence 4.exe` 仍是 11/7 提供的
> 宽扫描口径（11/08 对拍时 36/36 与宽扫描版一致的就是它），它对 `pps4` 的
> 命令 4 **会报差异，这是预期的**——两版规则本来不同，而 V11 已被判定为错误代码。
> 本仓库不再提供 `--exe-map` 复验入口（没有可复验的记号）。
> 完整历史见 [`pps4-history.md`](./pps4-history.md)，两版规则对照见
> [`pps4-v2.md`](./pps4-v2.md)，版本谱系见 [`version-lineage.md`](./version-lineage.md)。

---

## 用发行包里的原始 exe 复跑（33 个记号，2026-11-22）

上一轮归档的 [`reviews/audit-crosscheck-summary.json`](./reviews/audit-crosscheck-summary.json)
只覆盖 26 个 exe，而且其中的 `pps4` 是 **V10** 的 `81490ac`（见 [`pps4-history.md`](./pps4-history.md)）。
用户手上另有一整条发行线：13 个发行包 `240403`（V0）~ `260510 ePPS4,sPPS4`（V12），
每包一套完整记号。本轮改用**发行包里的原始 exe**，按版本谱系逐个挑版本，覆盖到**全部 33 个记号**。

### 该挑哪一版（有分叉的记号）

哈希是文件 `sha256` 的前 7 位，与外部扫描结果（`process-artifacts/scan-result-3.txt`）同一口径。

| 记号 | 取的 exe / 哈希 | 不要取 |
|---|---|---|
| `parented_bms` | `Parented BMS` `1c27c51`（V6 起） | V5「约束行提升BMS更新」包里的 `4154807` 是旧版 |
| `ppm3` | `Parented Predecessor Matrix 3` `d3a575c`（V10 起） | V9 的 `a9b651a` |
| `pps3` | `Parented Predecessor Sequence 3` `bd457a5`（V10 起） | V9 的 `5dd8fc2` |
| `ppm` | `Parented Predecessor Matrix` `9f0797d`（V7 起） | V6 的 `f4d09ba` |
| `pps2` | `Parented Predecessor Sequence` `e41e891`（V7 起） | V6 的 `d9179ed` |
| `pps4` | `Parented Predecessor Sequence 4` `d277a40`（**V12**） | V10/V11 的 `81490ac`（旧 `duipai` 那套就是它） |
| `pps4_weak` / `pps4_third` | `68026c4` / `0c81a80`（V12 更新过） | V11 的 `a83196a` / `ecb517d` |
| `pps4_second` / `pps4_extremely_weak` | `7bd2d86` / `85d41f0`（只有 V12） | — |
| `pps4_fourth` | `f7a90ab`（**只有 V11**；V12 已实质删除） | — |
| `pps2_precpr` / `ppm2_precpr` | `Parented Predecessor Sequence 2.exe` `45b2a04` / `Parented Predecessor Matrix 2.exe` `811075c`（只有 V7、V8；V9 实质删除） | — |

表里共 **13 个记号**需要挑版本；其余 **20 个**记号在整个发行期同哈希，任取一个发行包即可。

这 7 个 id 已并入内置 `EXE_MAP`（2026-11-22 起），**不用再传 `--exe-map`**，把 exe 放进
`--exe-dir` 指到目录就行：

```bash
python tools/crosscheck.py --exe-dir <exe 目录> --no-mutate          # 33 个全跑
python tools/crosscheck.py --exe-dir <exe 目录> --only pps4_weak,pps2_precpr
```

（旧版脚本仍是 26 条映射，那时才需要）
`--exe-map '{"pps4_weak":"Parented Predecessor Sequence 4 weak"}'` 手动追加 —— 会与内置表合并。

### 结果

参数 `--no-mutate --limit-n 8 --fs-ns 0,1,2,3,5 --pairs 40`：
33 个记号 / **4664 条命令** —— 一致 4107，不一致 426，**TS 单侧异常 0**，exe 单侧异常 131。

426 条不一致**全部**落在下面四类已文档化的框架层差异上，没有一条需要改记号：

| 类别 | 条数 | 口径 |
|---|---|---|
| 命令 1 索引 | 222（另有 32 条落在语料上界外、无法验证） | exe 是 1-based、TS 是 0-based，即 `exe(n+1) == ts(n)`；`mfss` / `ppm00t` 差两格（`exe(n+2) == ts(n)`） |
| 零 / 后继 `fs` 短路 | 148 | TS 返回原串、exe 照展开（[`IMPLEMENTATION-NOTES.md`](./IMPLEMENTATION-NOTES.md) §1 第 4 项） |
| `typeOf("0")` | 11 | exe 判后继（`2`）、TS 判零（`1`）（同上 §1 第 2 项） |
| 命令 5 的 `less` | 11 | 全部来自 LELS：按原作者 C++ 修过 compare，列数不同时必然不同（见下文「已知需要留意的点」） |

剩下 2 条「残留」都是上面「差两格」记号的语料边界假象（`exe(n+2)` 超出 `--limit-n`），不是差异。

### exe 侧 131 次崩溃的原因

全部是**原 exe 对「0 / 后继表达式」调 `fs`（命令 4）时崩掉**，分布：
`ppm2_precpr` 58、`lprss` 16、`remainder_retention` 15、`kp_hydra` 11、`pss_hydra` 11、
`zero_y_super_non_lifting` 8、`hiun` 4、`ppm00t` 4、`residue_class` 4。
这正是 TS 侧要加短路的那一类输入，**不是 TS 的缺陷**；上一轮归档里同样记着这类崩溃
（`ppm` 48、`ppm3` 45、`RRSS` 43…），只是当时没人盯着屏幕。

这些崩溃会弹 Windows 的「应用程序错误 / 未知的软件异常」对话框。批量跑之前建议三件事：
`--no-mutate`（不喂非法串）、逐记号 `--only`、在驱动脚本里调一次
`SetErrorMode(SEM_NOGPFAULTERRORBOX)`（子进程继承，不改注册表、不改系统设置，退出即恢复）。

### 为什么与归档报告不可比

`reviews/audit-crosscheck-summary.json`（26 记号 / 5626 条 / 命令 1 全绿）是用 **11/07 的 TS 快照**跑的：
那份 `core/seq.ts` 里 `seqLimit` / `seqLimitTwo` 还是 1-based（`a[1] = n + 1`、`if (n < i) break`），
与 exe 一致。仓库从 11/07 审查修正起统一成 0-based，所以**用今天的 TS 重跑，命令 1 必然全线差一格**。
这不是回归，按上表口径判读即可；本仓库的 `npm run verify:notations` 锁的是 TS 自身行为，两条线索不冲突。

---

## 报告怎么读

产物默认在 `<仓库>/crosscheck-results/`（**文件名全 ASCII**）：

| 文件 | 用途 |
|---|---|
| `crosscheck-report.json` | 每个记号的汇总、按命令类型 / 语料来源的细分统计 |
| `diff-details.txt` | **先看这个**：每条差异的完整命令与双端输出，可直接复制去手动复核 |
| `commands.jsonl` | 全部命令的双端原始输出，逐条可复查 |
| `name-mismatch.txt` | exe 自报记号名 vs TS 插件 `name` |

每条命令被归到下面几类之一：

| 分类 | 含义 | 要不要管 |
|---|---|---|
| `ok` | 两边输出一致 | — |
| `mismatch` | **两边都正常但输出不同** | 重点查，这才是复原差异 |
| `ts_only_bad` | exe 正常，TS 抛异常 / 超时 / 崩溃 | 重点查，TS 侧可能死循环 |
| `exe_only_bad` | exe 超时 / 崩溃，TS 正常 | 多见于变异出的非法输入，原 exe 本来就不设防 |
| `both_bad` | 两边都挂 | 一般是非法输入，参考价值低 |

明细里的 `source` 标明表达式来历，判读时很关键：

- `probe` = exe 命令 1 自己产出的**合法**表达式 —— 这类差异最值得追；
- `seed` = 手工补的边界串（如 `0`、`w`、`(0)`）；
- `mut` = 故意变异出的非法串 —— 这类差异基本是「原 exe 不校验输入」，不算复原错误；
- `deep` = 命令 4 的输出再当语料（`--deep`）。

脚本默认把 `mismatch` 和 `ts_only_bad` 视为失败并返回退出码 1，方便挂 CI；
加 `--no-fail` 可关掉。退出码：`0` 无实质不一致、`1` 有不一致或 TS 单侧异常、
`2` 环境/配置错误。

### 历史产物归档

上一轮用**真实 exe** 跑出的两份结果，已按 ASCII 文件名归档在
[`reviews/`](./reviews/README.md)，格式与上面完全一致：

| 归档文件 | 对应产物 |
|---|---|
| [`reviews/audit-crosscheck-summary.json`](./reviews/audit-crosscheck-summary.json) | `crosscheck-report.json`（26 个记号、5626 条命令、`name_mismatch` 清单） |
| [`reviews/audit-diff-details.txt`](./reviews/audit-diff-details.txt) | `diff-details.txt`（316 条不一致明细） |

判读那轮结果的结论见 [`reviews/README.md`](./reviews/README.md) 与
[`IMPLEMENTATION-NOTES.md`](./IMPLEMENTATION-NOTES.md)：排除 LELS 与 exe 自身
的崩溃残片 / 空输出 / 未初始化垃圾值后，实质性差异只有 `pps4` 的命令 4；
该项已通过 11/8 的替换解决。

---

## 已知需要留意的点

- **ppm3 的握手名对不上是仓库本身的遗留**：`Parented Predecessor Matrix 3.exe`
  自报的名字是 `Parented Predecessor Matrix 2`（与 PPM 同名），而 TS 侧 `name`
  是 `Parented Predecessor Matrix 3`。只出现在 `name-mismatch.txt`，不影响命令对拍。
- **LELS 的 compare 是刻意修过的**：原 exe 的 `compare0` 只按第二个参数的列数比较、
  不反对称，作者按原始源码修成了取两侧列数较大值。列数不同的 `5` 命令出现差异
  是预期行为，不是 bug。
- **某些输入会让程序卡住**：例如 LELS 对单列矩阵 `(0)` 展开，TS 侧会跑很久。
  按行数收尾的机制会在 `--timeout` 后终止该进程，整批回退成逐条单跑并标成
  `ts_only_bad`，不会拖死整轮。
- **若报告里全是 `__EXE_TIMEOUT__`**：说明 exe 没按「每条命令恰好一行、及时 flush」
  输出（管道下 C 运行时默认全缓冲）。这是协议要求，先确认 exe 自身行为；
  脚本按行数等待，不会替 exe 补 flush。
- **别把 exe 放在中文路径太深的地方**：路径含中文没问题，但个别老控制台程序
  对路径敏感；出问题可先挪到纯 ASCII 目录试。

---

## 参数速查

```
--repo PATH        仓库根目录（默认：tools/ 的上一级，即仓库根）
--exe-dir PATH     exe 目录（默认同 --repo）
--exe-ext EXT      exe 扩展名，默认 .exe
--exe-by-id        用记号 id 当 exe 文件名（配 --exe-ext "" 可拿 C++ 复原版当替身自测）
--exe-map JSON     覆盖 / 追加「id -> 文件名主名」映射
--esbuild CMD      指定 esbuild（找不到时自动试 node_modules / PATH / 全局 / npx）
--only IDS         只跑指定记号，逗号分隔，可多次
--limit-n N        命令 1 取 fsLimit(0..N-1)，默认 8
--fs-ns LIST       命令 4 的 n 列表，默认 0,1,2,3,5
--pairs N          命令 5 随机配对数，默认 40
--seed N           随机种子，默认 20261107
--deep             把命令 4 输出再当语料跑一轮
--deep-k N         --deep 取多少新语料，默认 8
--no-mutate        关掉变异（非法输入）用例
--chunk N          每批命令数，默认 24；别调太大（stdin 写入在主线程）
--timeout SEC      等够输出行的上限，默认 10（不是等进程退出）
--crlf             命令之间用 \r\n 分隔（默认 \n）
--wine / --no-wine 非 Windows 平台强制 / 禁用 wine
--no-fail          有差异也返回 0
--out PATH         报告输出目录（默认 <repo>/crosscheck-results）
```

### 拿仓库自带的 C++ 复原版当替身先练手

不用你的 exe 也能验证脚本本身跑得对：

```bash
cd docs/restored/cpp && make          # 33 个可执行（含第六/七轮补齐的 3 个 precpr 基准）
cd ../../
python tools/crosscheck.py --exe-dir docs/restored/cpp/bin --exe-ext "" --exe-by-id
# 只练 3 个新基准：
python tools/crosscheck.py --exe-dir docs/restored/cpp/bin --exe-ext "" --exe-by-id \
  --only pps2_precpr,pps4_fourth,ppm2_precpr
```

---

## 自测记录（供参考，结论以你的真实 exe 为准）

用仓库 `docs/restored/cpp/` 编译出的 C++ 复原程序当替身，验证过脚本链路：
EOF 正常退出与 EOF 不退出两类进程都能正确收尾；造一个「按 ONP2 正常应答、
但 stdin EOF 后 `sleep 60` 不退出」的假 exe，旧写法
`subprocess.run(input=..., timeout=2)` 如期卡死，新写法单条交换 0.02s、
批量 6 条 0.01s 拿到结果，`run_batch` / `run_one` / `handshake` 全部正常；
只输出握手就沉默的假 exe 正确判成 `timeout`，没被 terminate 后的 EOF 误标成 crash。

**注意 C++ 复原版不是你手里的原始 exe**——复原版和 TS 同源，且自身有若干
「保留原味」的边界行为，替身跑出的差异只用来证明脚本可用，真实结论请以
真实 exe 跑出来的报告为准。另外 C++ 侧命令 1 是 1-based、TS 是 0-based，
零/后继表达式的 `fs` 也有短路差异，判读时按
[`IMPLEMENTATION-NOTES.md`](./IMPLEMENTATION-NOTES.md) §1 的口径处理；
3 个新 C++ 基准的独立对拍结论见
[`process-artifacts/INTAKE-2026-11-15-delta.md`](./process-artifacts/INTAKE-2026-11-15-delta.md)。

**测速是另一个工具**：`npm run bench:notations`（[`../tests/bench_notations.mjs`](../tests/bench_notations.mjs)）
覆盖全部 33 个记号的五个原语与 UI 组合，报告见 [`performance.md`](./performance.md)。
本工具只做「TS ⇄ exe 逐条对拍」，不做性能测量。

工具目录说明见 [`../tools/README.md`](../tools/README.md)，文档总导航见
[`README.md`](./README.md)。
