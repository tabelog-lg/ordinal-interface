# 把记号加进 ordinal-interface —— 改动清单

> **时效说明**：本文写于 2026-11-07，记录的是当时接入 **30 个**复原记号的改动。
> 2026-11-08 曾把 `pps4_v2` 扶正、11/15 第四轮归位并新增 4 个记号、
> 11/15 第五轮又判定 11/7 那份 V11 宽扫描实现是错误代码并**整体删除**，
> 现在注册表是 **33 个**（内置总数 35）。PPS4 的完整历史见
> [`docs/pps4-history.md`](docs/pps4-history.md)。下文中的「30 / 32」是当时的数值，
> 新增部分的逐文件清单见 [`docs/pps-precpr-batch/STATUS.md`](docs/pps-precpr-batch/STATUS.md)。

我把 30 个记号真的接进了项目副本（`integration/`），跑通了类型检查，
并用宿主的真实代码（EngineHost / 序数尺 / 展开树）做了实证。下面是结论。

---

## 一、代码需要动的地方

### 必须改（已改好）

| 文件 | 改动 |
|---|---|
| `src/engine/plugins.ts` | ① `BuiltinDef` 加 `name` 字段；② `BUILTINS` 追加 30 项；③ `restorePlugins()` 改为从表取名字；④ 新增 `NOTATION_NAMES` 表 |
| `src/notations/**`（新增） | `core/` 4 个文件（seq / matrix / bms / vb）+ 30 个记号 + `index.ts` |
| `src/notations/*.ts`（新增） | 适配仓库的严格 tsconfig（见下） |

`BUILTINS` 里 30 项放在两个原有内置**之后**，所以默认记号仍是 `Omega2 (w^2)`，
老用户 `lastPluginId` 不受影响。

### 为什么 `BuiltinDef` 要加 `name`

原实现是这样取名字的：

```ts
await Promise.all(BUILTINS.map(async (b) => {
  builtinNames.set(b.id, (await b.load()).name);   // ← 启动时 import 每一个
}));
```

2 个记号无所谓；32 个记号时，`restorePlugins()` 会把**全部 32 个模块的代码在首屏拉下来**
——`BUILTINS` 用动态 import 做懒加载的设计就被废掉了。改成表里写死名字后，
启动时零 import，只有选中某个记号时才加载它。

代价是名字要维护两份。我加了断言脚本 `tests/check_names.mjs` 兜底，
它当场抓出了 `ppm3` 的不一致（详见下文"坑 4"）。

### 仓库 tsconfig 比我的原工程严格，要补的几处

仓库开了 `noImplicitOverride` / `noUnusedLocals` / `noUnusedParameters` / `useDefineForClassFields`：

* 所有覆盖基类成员的字段、方法补 `override`（`readonly name`、`protected bias`、
  `protected C`、`protected ymode`、`protected ex/limitArr/parse/out/copyRow`、
  `typeOf/pred/fs/less`）；
* `bms_row_extend.ts` 里一个没用到的 `par` 数组、`residue_class.ts` 里没用到的 `SEQMAX` 删掉。

`tsc --noEmit` 结果：**新增代码零错误**，只剩仓库原有的
`src/main.ts(8,8): Cannot find module ... './style.css'`（基线就有，与本次无关）。

---

## 二、按源 exe 实测修正的两处（已改）

首轮实测发现的问题，用**源 exe** 复核后发现是我复原错了，不是记号的问题。
已按源 exe 给出的标准实现修正（TS 与 C++ 两侧同步）：

### 修正 1：5 个记号的「最大序数的基本列」

原先按反编译产物复原成"忽略参数、恒给 `1`"，源 exe 实测是 **第 a 项 = `1,a+1`**：

| 记号 | 修正后 `fsLimit(0..3)` |
|---|---|
| `zero_y` / `zero_y_super_non_lifting` / `coprime` / `simplified_minus2y` / `residue_class` | `1,1` `1,2` `1,3` `1,4` |
| `remainder_retention`（空格分隔） | `1 1` `1 2` `1 3` `1 4` |

原先这 6 个的序数尺与展开树会退化（基本列坍缩成常数，根节点落在最小有限数上）。
修正后：**命令 1 输出恒定的记号 = 0 个**（原先 6 个）。

### 修正 2：`remainder_retention` 的展开

源 exe 实测 `"1 2"` 的基本列是 `1 / 1 1 / 1 1 1 / 1 1 1 1`，原先从 n=1 起就恒为 `1 1`。
原因是复制段起点与父指针平移量算错：复制段应为 `[base+1, x]`、
段长 `L = x - base`，新下标与源下标间距恒为 `c*L`。

修正后实测：`fs(0..3, "1 2")` = `1` `1 1` `1 1 1` `1 1 1 1` ✓

### 已修：LELS 的 compare 不反对称 → validate 返回 false

~~`validate("(0,0,0)(0,0,1)") === false`~~ —— **已修复**。作者给了 LELS 原始源码并
确认"原 exe 是这个行为，但是还是要修了"。根因在 LELS 的 compare，不在宿主：

* LELS 的 `compare0` 用**第二个参数 sb 的列数**当比较宽度（`compa()` 读全局 `y`，
  而 `y` 由 `txma(sb)` 设定），**sa 多出来的列被忽略**。
* 于是 `less("(0,0,0)(0,0,1)", "(0)(1)")` 与 `less("(0)(1)", "(0,0,0)(0,0,1)")`
  **都为 true** —— 但前者是 `fsLimit(3)`、后者是 `fsLimit(1)`，前者显然更大。
* 宿主的 `validate` 靠"目标串 < 候选串就下潜"逼近，收到这个错误的 true 就下潜到
  `(0)(1)` 的基本列里，那里永远找不到目标串，最后跑满 `VALIDATE_GUARD` 返回 false。

**已修**：比较宽度改为取两侧列数的较大值（多出来的列按 0 参与比较），
只影响两侧列数不同的情形。修好后：

* `validate(fsLimit(0..5))` **全部 true**（原先第 3、4、5 项是 false）
* compare 反对称，6 个候选表达式两两比较**矛盾对数 0**（原先 2 对）

原始源码已留档在 `docs/restored/lels-original-source/LELS.cpp`；
拿它编译出的可执行对拍 375 条命令：命令 1~4 **0 条**不一致，
命令 5 里列数相同的 **0 条**变化（变化的 19 条全是列数不同的，即本次有意修复的部分）。

同一轮对拍还查出并修掉了 LELS `Ex()` 的两处复原 bug（详见 `docs/restored/cpp/README.md`
第 8、9 条）：扫描的 `k` 与填充的 `au` 被合成了一个变量；扫描扫到底时把 `lf` 清零了。

### 仍然保留的 2 处（源 exe 本就如此）

* **`mfss` 的 limit 前两项相同**：`0 / 0 / 0,1 / 0,1,2` —— 源 exe 实测如此，未改。
  `firstExceeding` 会跳到 index 2，能跑，单调性抽查擦边过。
* **`ppm3` 与 `ppm` 同名**：PPM3 的 exe 里 `name0()` 打印的就是
  `"Parented Predecessor Matrix 2"`（跟 PPM 一样），列表会出现两条同名。
  想区分可给 `src/notations/ppm3.ts` 的 `name` 加后缀，但那样就不再等于 exe 输出。

PPM3 的 exe 里 `name0()` 打印的就是 `"Parented Predecessor Matrix 2"`（跟 PPM 一样），
我忠实保留了，于是列表里会出现两条同名。想区分的话，给 `src/notations/ppm3.ts`
的 `name` 加个后缀即可，但那样就不再等于 exe 输出了。

---

## 三、可选（不影响跑起来）

* **UI**：32 条列表。`.listbox` 有 `overflow: auto` 能滚动，可用；但建议按
  序列 / 矩阵 / 括号串分组，或加个搜索框。
* **文档**：`README.md` 第 28–35 行的"内置两个记号"表格、第 86–87 行目录结构、
  第 144 行"新增一个内置记号只需两步"；`index.html` 第 35 行的 hint。
* **测试**：`tests/verify.ts` 里加 30 个记号的冒烟断言（装载 + init 不抛异常）。
* **`public/plugins/`**：`plugins/*.plugin.js` 是自包含单文件，
  也可以直接放几个进去当"上传用"的示例。

---

## 四、文件清单

```
integration/                       ← 已改好的项目副本
├── src/engine/plugins.ts          ★ 改：BUILTINS +30、BuiltinDef 加 name、NOTATION_NAMES
├── src/notations/                 ★ 新增
│   ├── index.ts                   30 个记号的注册表
│   ├── core/{seq,matrix,bms,vb}.ts
│   └── {30 个记号}.ts
└── tests/
    ├── integration.mjs            实验 1：宿主 + 序数尺 + 展开树跑 30 个
    ├── integration2.mjs           实验 2：查命令 1（基本列）形态
    ├── i3.mjs                     实验 3：给定表达式后展开是否递增
    └── check_names.mjs            断言：名字表与实现一致
```

跑实验：`node tests/<name>.mjs` 需先用 esbuild 打包（见各文件顶部），
或直接 `npm run build` + 开页面。


---

## 附：PPS4 替换（2026-11-07 发现 → 2026-11-08 定案）

2026-11-07 又给了一份 `Parented Predecessor Sequence 4.exe.c`（覆盖了 11/1 那份）。
它**不是**已有的 weak / second / third / extremely weak 变体，而是同一记号的
另一个实现：只有 `Ex()` 的「末元素降级」扫描下界不同
（旧版扫到 `a[p]-1`，新版一路扫到下标 0，且回退判断移到循环外）。
实测 546 条命令：命令 1/2/3/5 完全一致，**53 条差异全部落在命令 4**。

**2026-11-08 定案**：用户提供的 exe 对应 11/7 那份实现，11/1 的旧复原版有问题，
因此**删除旧 `pps4`**，把 11/7 的实现从 `pps4_v2` 提升为唯一的 `pps4`：

| 项 | 变更 |
|---|---|
| 记号数 | 注册表、`BUILTINS`、`NOTATION_NAMES` 均 31 → **30**；内置总数 33 → **32** |
| 文件 | 删 `src/notations/pps4_v2.ts`、`docs/restored/cpp/notations/pps4_v2.cpp`；`pps4.ts` / `pps4.cpp` 换成新实现 |
| 名字 | `name` / `name0()` 统一为 `Parented Predecessor Sequence 4`（无 `(v2)` 后缀） |
| 框架 | `DEC_SCAN_LE`（旧模式）从 `core/seq.ts` 与 `cpp/common.h` 删除，`DEC_SCAN_LE_WIDE` 成为 PPS4 唯一模式 |
| 测试 | `tests/verify_notations.mjs` 新增 A7 组，B 组期望值换成 exe 口径（88 → **95** 条） |

当前实现说明见 [`docs/pps4-v2.md`](docs/pps4-v2.md)；**历史归档**（逐函数 diff、
546 条对拍输出、`txar` 推导、改动文件副本、诊断脚本）见
[`docs/pps4-v2-changes/README.md`](docs/pps4-v2-changes/README.md)——
那是 11/7 的快照，文中的 `pps4_v2` 路径与「两版并存」表述不再代表当前状态。

顺带修掉解析时发现的 `txar()` 步进偏差（原程序 `flzero()` 表明用
`(v + (v==0))*100+1`，复原版误用 `(v+bias)*100+1`），影响 9 个 bias=1 记号
在元素值为 9/99/999 时的解析；已加回归用例。推导与影响范围见
[`docs/pps4-v2-changes/03-txar-fix.md`](docs/pps4-v2-changes/03-txar-fix.md)。


---

## 附：实现基准与修正（2026-11-07）

按 11 份实现审查报告修掉输入层与协议层问题：两位数解析、零表达式判定、
`fsLimit` 统一 0-based、零/后继 `fs` 短路、`pred` 协议、CpS / LELS / 0-Y 的
死循环与栈溢出护栏。**展开规则未改动**——`fs(n)` 的块数偏移改了会破坏
`EngineHost.firstExceeding()` 与 `validate()` 的逼近链，实测序数尺会抛错。

基准口径、不改项清单、已知限制与复现命令见 [`docs/IMPLEMENTATION-NOTES.md`](docs/IMPLEMENTATION-NOTES.md)。
回归用例：`npm run verify:notations`。

---

## 附：文档导航（2026-11-07）

全部文档的总索引是 [`docs/README.md`](docs/README.md)。与本文相关的几处：

| 想找 | 去哪 |
|---|---|
| 11 份实现审查报告与基准原文 | [`docs/reviews/README.md`](docs/reviews/README.md) |
| PPS4 当前实现依据 | [`docs/pps4-v2.md`](docs/pps4-v2.md) |
| PPS4 两版对照的历史归档 | [`docs/pps4-v2-changes/README.md`](docs/pps4-v2-changes/README.md) |
| 反编译切片、远端快照、已删临时文件的清单 | [`docs/process-artifacts/README.md`](docs/process-artifacts/README.md) |
| 可编译的 C++ / C# / VB 复原源码与对拍流程 | [`docs/restored/README.md`](docs/restored/README.md) |
| 实现基准与本次修正取舍 | [`docs/IMPLEMENTATION-NOTES.md`](docs/IMPLEMENTATION-NOTES.md) |
| exe ⇄ TS 记号的对拍工具（33 条映射）与报告判读 | [`docs/crosscheck.md`](docs/crosscheck.md) |
| 全记号测速、性能优化落地与展开树护栏 | [`docs/performance.md`](docs/performance.md) |
| 第三批 precpr 的逐份差异与落地清单 | [`docs/pps-precpr-batch/STATUS.md`](docs/pps-precpr-batch/STATUS.md) |
| 每轮改了哪些文件、资料来源 | [`docs/CHANGELOG.md`](docs/CHANGELOG.md) |

`docs/` 不参与构建（`tsconfig.json` 的 `include` 只有 `["src"]`），
增删文档不会影响 `npm run build` 的结果。
