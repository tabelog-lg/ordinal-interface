# `src/notations/` 改了什么 / 还需要改什么

本轮交付物只包含 **`src/notations/`** 这个目录。下面把改动和「不在交付范围、
但你接进去时要动的一处」都写清楚。

## 目录里实际变化的文件

```
src/notations/
├── index.ts                    ← 改：注册表 31 → 34，加 3 条 import / 3 个注册项
├── core/
│   └── seq.ts                  ← 改：ppsEx() 加两个可选变体开关 + ppsPrecpr()
├── pps2_precpr.ts              ← 新增：PPS2 precpr 版
├── pps4_fourth.ts              ← 新增：fourth weak PPS4
└── ppm2_precpr.ts              ← 新增：PPM2 precpr 版
```

其余 31 个记号文件**一个字节都没动**（本轮 5 份 pps4 家族 exe.c 与 11/1
逐字相同，不需要改）。

### `core/seq.ts` 的三处改动

1. `DecMode` 加 `DEC_SCAN_EQ_WIDE: 5` —— fourth 的降级模式（条件 `==`、
   下界 0、回退循环外）。
2. 导出 `ppsPrecpr(a, A, B, m)`；`ppsEx()` 多一个可选参数
   `opts: PpsExOptions = {}`，含 `precprMode?` 与 `fourthMode?`。
3. `DEC_SCAN_LE_WIDE` 分支现在同时处理 `EQ_WIDE`（只把 `<=` 换成 `==`），
   提升点分支在 `fourthMode` 下按段号区分。

**关键点**：`opts` 有默认值 `{}`，现有 10 个调用 `ppsEx(...)` 的记号
（`pps2` / `pps3` / `pps4` 全族 / `prss_parented` 等）不传它，
编译后行为完全不变——已用 5640 条对拍确认。

### `index.ts`

```diff
+ import { ppm2Precpr } from './ppm2_precpr';
+ import { pps2Precpr } from './pps2_precpr';
+ import { pps4Fourth } from './pps4_fourth';

+ ppm2_precpr: ppm2Precpr,
+ pps2_precpr: pps2Precpr,
+ pps4_fourth: pps4Fourth,
```

（`onp2-ts/src/index.ts` 与仓库副本的 `src/notations/index.ts` 同步；
仓库副本里的文件带 `override` 修饰符，适配 `noImplicitOverride`。）

---

## ⚠️ 不在本轮交付范围、但必须改的一处

只把 `src/notations/` 拷进项目，新记号**不会出现在网页版的记号列表里**。
`src/engine/plugins.ts` 还要加 3 条（这个文件不在 `src/notations/` 下，
按你的要求没有放进交付物）。

`NOTATION_NAMES` 表：

```ts
  pps2_precpr: 'Parented Predecessor Sequence 2 (precpr)',
  pps4_fourth: 'fourth weak Parented Predecessor Sequence 4',
  ppm2_precpr: 'Parented Predecessor Matrix 2 (precpr)',
```

`BUILTINS` 数组（放在对应旧记号之后，保持默认记号仍是 `Omega2`、
`lastPluginId` 不受影响）：

```ts
  { id: 'builtin:pps2_precpr', name: NOTATION_NAMES['pps2_precpr'],
    load: async () => (await import('../notations/pps2_precpr')).pps2Precpr },
  { id: 'builtin:pps4_fourth', name: NOTATION_NAMES['pps4_fourth'],
    load: async () => (await import('../notations/pps4_fourth')).pps4Fourth },
  { id: 'builtin:ppm2_precpr', name: NOTATION_NAMES['ppm2_precpr'],
    load: async () => (await import('../notations/ppm2_precpr')).ppm2Precpr },
```

改完跑 `npm run check-names` 应报「记号 34 个，名字不一致 0 个」。

已验证（本地副本把这 3 条加了之后）：`tsc --noEmit` 零错误、
`npm run verify` 全通过、`check-names` 34 个 0 不一致。

### 可选：`onp2-ts` 工程的配套改动

如果你也在维护独立的 `onp2-ts` 工程，那边的
`tests/diff.cjs`（SPEC 加 3 个 id）、
`tests/verify-plugins.mjs`（`MAT_IDS` 加 `ppm2_precpr`）也要同步，
否则新插件的打包产物会用错测试语料。这两个文件同样不在
`src/notations/` 下，本轮没有交付。

---

## 文档计数要改的地方（可选）

`README.md` / `README_EN.md` / `INTEGRATION.md` / `index.html` 里的
「31 个复原记号 / 33 个内置」应改成「34 / 36」；
`docs/restored/README.md` 与 `docs/restored/cpp/README.md` 的
「31 个 C++ 复原版」改成「34」（`ONP2/notations/` 下新增了
`pps2_precpr.cpp`、`pps4_fourth.cpp`、`ppm2_precpr.cpp` 三个基准实现）。

`docs/pps4-v2-changes/`（上一轮）不用改，它记录的仍是 11/7 那份 v2。

---

## 命名约定回顾

| id | 类别 | `name` |
|---|---|---|
| `pps2_precpr` | seq | `Parented Predecessor Sequence 2 (precpr)` |
| `pps4_fourth` | seq | `fourth weak Parented Predecessor Sequence 4` |
| `ppm2_precpr` | mat | `Parented Predecessor Matrix 2 (precpr)` |

沿用上一轮的做法：exe 打印的名字与已有记号撞名时，TS 侧加后缀区分，
C++ 复原版的 `name0()` 保持 exe 原样（它是对拍基准）。
若想让新版**替换**旧的，把 `plugins.ts` 里旧 id 那条删掉、
把新 id 改回旧 id，并同步 `NOTATION_NAMES` 与 `check-names` 的名字断言即可。
