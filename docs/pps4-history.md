# PPS4 完整历史（V10 → V12，2026-11-01 ~ 11-15）

> **一句话结论**：仓库里现在**只有一个 PPS4 主记号** `pps4`，它是 **V12** 口径
> （11/1 与 11/15 两份反编译产物逐字相同）；11/7 那份 **V11 宽扫描实现是错误代码**，
> 已于 2026-11-15 第五轮**整体删除**，不再以任何形式保留。
>
> 版本谱系 V0~V12 的口径、总表与扫描原始结果见
> [`version-lineage.md`](./version-lineage.md) 与
> [`process-artifacts/scan-result-3.txt`](./process-artifacts/scan-result-3.txt)。
> 两版 `Ex()` 的逐函数技术对照（历史归档）见 [`pps4-v2.md`](./pps4-v2.md)。

---

## 一、先把版本说清楚

用户 2026-11-15 的判定（逐字）：

> pps4是V12版本，由11/1和11/15发送（见我发的文件内容）；
> pps4_v2是V11版本（错误代码），由11/7（大概是这时吧）发送

| 上游发行包 | 版本 | `pps4.exe` hash | 本仓库收到的反编译产物 | 结论 |
|---|---|---|---|---|
| `260509 PPS4更新` | V10 | `81490ac` | —（未单独发送） | PPS4 首次出现 |
| `260510 wPPS4,tPPS4,fPPS4` | **V11** | `81490ac`（未变） | **11/7** `Parented Predecessor Sequence 4.exe.c`（94,425 B） | **错误代码**，宽扫描版 |
| `260510 ePPS4,sPPS4` | **V12** | `d277a40`（同名实质更新） | **11/1** 切片、**11/15** `Parented Predecessor Sequence 4.exe.c`（94,502 B） | **正确口径**，当前 `pps4` |

两处如实保留的不确定性：

- 11/7 这个日期用户写的是「大概是这时吧」，是**约数**，不要当作精确时间戳。
- 按 exe hash 严格追，81490ac 是 V10 引入、V11 期间未变，V12 才换成 d277a40；
  用户把 11/7 归 V11 是按「那一批变体所在的发行包」划分。两种说法不冲突，
  详见 [`version-lineage.md`](./version-lineage.md) §5.2。
- 首批数量最多的那批反编译产物对应哪个版本**无法判断**，本文档不推断。

---

## 二、时间线：四次状态变更

| 日期 | 发生了什么 | 仓库里的动作 | 事后判定 |
|---|---|---|---|
| **11/01** | 发来首批反编译产物，含 `Parented Predecessor Sequence 4.exe.c`（V12 口径） | 复原为 `pps4`，`DecMode` = `DEC_SCAN_LE`（下界 `a[p]-1`、回退循环体内）；同时抽出函数切片存进临时工作区 | ✅ 正确 |
| **11/07** | 发来第二份同名 `Parented Predecessor Sequence 4.exe.c`（94,425 B，V11 口径） | 当作「同一记号的另一个实现」新增独立记号 `pps4_v2`，`DecMode` 加 `DEC_SCAN_LE_WIDE`；注册表 30 → 31 | ⚠️ 该 exe 本身是错误代码；当时未能识别 |
| **11/08** | —— | **误判**：认为 11/1 那份「与用户 exe 不符」，把宽扫描版**扶正为唯一的 `pps4`**，删掉原版与 `DEC_SCAN_LE`，注册表 31 → 30；归档 `docs/pps4-v2-changes/` | ❌ 方向反了 |
| **11/15 第四轮**（第三批 precpr） | 发来 `Parented Predecessor.txt`（实为 ZIP，8 份 exe.c）。其中 `Parented Predecessor Sequence 4.exe.c` **回到 11/1 原版**；另新增 `pps2_precpr` / `ppm2_precpr` / `pps4_fourth` | `pps4` 归位 `DEC_SCAN_LE`；按交付包把宽扫描版**恢复为独立记号 `pps4_v2`** 并存；注册表 30 → 34 | ⚠️ 主记号对了，但仍留着错误代码 |
| **11/15 第五轮**（本轮） | 用户明确「把 `pps4_v2` 删掉吧，我之前说了那是错误代码」，并补发版本谱系 | **整体删除** V11 实现：`pps4_v2.ts`、`DEC_SCAN_LE_WIDE`、C++ 基准、注册表项、名字表项、全部相关测试；注册表 34 → **33** | ✅ 最终状态 |

> 11/08 的替换清单本身没有错在「技术对照」——两版 `Ex()` 的差异、546 条对拍的
> 53 条命令 4 差异、`txar()` 步进推导都依然有效。错的是**判定方向**：把 V11 当成了
> 正确版本。历史归档 `docs/pps4-v2-changes/` 逐字保留，只更新导航层状态说明。

---

## 三、两版规则的实质差异（为什么不能混）

三份原文都在
[`process-artifacts/workspace-temp/`](./process-artifacts/INTAKE-2026-11-15.md) 里，
可直接复核。只列 `Ex()` 步骤 2「末元素降级」：

```c
// ── V12（11/1 切片 / 11/15 exe.c）：当前 pps4 ──────────────────
for (c = a[x-1]-3; a[p]-1 <= c; c--) {      // 下界 a[p]-1
    if (a[c] <= a[p]) { a[x-1] = c+2; break; }
    if (c == a[p]-1) a[x-1] = a[p];         // 回退写在循环体内
}

// ── V11（11/7 摘录）：错误代码，已删除 ─────────────────────────
for (c = a[x-1]-3; -1 < c; c--) {           // 下界放宽到 0
    if (a[c] <= a[a[x-1]-2]) { a[x-1] = c+2; break; }
}
if (c == -1) a[x-1] = a[a[x-1]-2];          // 回退移到循环外
```

实测（归一化空白后逐行比对）：

| 对照 | 结果 |
|---|---|
| 11/1 切片 ↔ 11/15 exe.c | 各 51 行，**只差 3 行 `undefined4`→`int` 类型标注**（Ghidra 版本差异），逻辑逐字相同 |
| 11/1 切片 ↔ 11/7 摘录 | 降级扫描三处实质不同（下界、回退位置、比较对象写法） |

行为层面的差异（546 条命令对拍，53 条不一致全在命令 4）见
[`pps4-v2-changes/02-behavior-diff.txt`](./pps4-v2-changes/02-behavior-diff.txt)。
几个能一眼分开两版的用例（当前 `pps4` 的期望值已固化在
`tests/verify_notations.mjs` 的 A7 / B 组）：

| 输入 | V12 `pps4`（正确） | V11 宽扫描（错误，已删） |
|---|---|---|
| `fs(1,"0,1")` | `0,1` | `0,0` |
| `fs(1,"0,1,2")` | `0,1,2` | `0,1,1` |
| `fs(1,"2,1")` | `2,1` | `2,2` |

---

## 四、`pps4_fourth` 不是「另一个 v2」

第三批里那个全新变体 `fourth weak Parented Predecessor Sequence 4`
（V11 来源，见 [`version-lineage.md`](./version-lineage.md) §5.3）**保留**，
理由和 V11 宽扫描版完全不同：

| | V11 宽扫描（已删） | `pps4_fourth`（保留） |
|---|---|---|
| `name0()` | `Parented Predecessor Sequence 4`（与主记号撞名） | `fourth weak Parented Predecessor Sequence 4`（新名字） |
| 降级条件 | `a[c] <= a[p]` | `a[c] == a[p]` |
| 步骤 3 首段 | 标准提升点 | 写回**原末元素值 `v`** |
| 判定 | 用户明确「错误代码」 | 第三批 exe.c 里的全新变体，evidence 有 1685 条 vs 宽扫描 / 4615 条 vs second 的差异 |

它复用了「下界 0 / 回退循环外」这个**骨架**，但那是 PPS4 家族共有的结构件，
不等于它就是 V11。当前 `core/seq.ts` 里 `DEC_SCAN_EQ_WIDE: 5` 只服务这一个记号；
数值 4（原 `DEC_SCAN_LE_WIDE`）留空号并注明已删除。

---

## 五、当前代码落点

| 位置 | 状态 |
|---|---|
| `src/notations/pps4.ts` | `ppsEx(..., DEC_SCAN_LE, false)`，`name = 'Parented Predecessor Sequence 4'` |
| `src/notations/core/seq.ts` | `DEC_SCAN_LE: 1` 生效；数值 4 留空号并注明 V11 已删；`DEC_SCAN_EQ_WIDE: 5` 服务 `pps4_fourth` |
| `src/notations/index.ts` / `src/engine/plugins.ts` | **33 个**记号 / **35 个**内置；无任何 `pps4_v2` 条目 |
| `docs/restored/cpp/notations/pps4.cpp` | `DEC_SCAN_LE`；`pps4_v2.cpp` 已删除，**第五轮当时** `cpp/notations/` 回到 30 个；第六/七轮补齐 3 个 precpr 基准后为 **33 个**（与 PPS4 无关） |
| `docs/restored/cpp/common.h` | `DEC_SCAN_LE_WIDE` 的枚举值与 `case` 分支都已删除，留注释 |
| `tests/verify_notations.mjs` | A7 断言「V11 错误代码已从注册表彻底清除」；B 组只固化 V12 期望值；D1 快照哈希 `1857537815`（33 记号） |

---

## 六、怎么自己复核

```bash
# 1) 三份 Ex() 原文的位置（都在本仓库里，不需要再去工作区找）
ls docs/process-artifacts/workspace-temp/01_decompiled_slices/fns/Parented\ Predecessor\ Sequence\ 4/10_Ex.c
ls docs/process-artifacts/workspace-temp/05_pps4_v2/pps4_v2_functions_excerpt.c
ls docs/process-artifacts/workspace-temp/06_pps_precpr_batch/exes/Parented\ Predecessor\ Sequence\ 4.exe.c

# 2) 回归：确认 pps4 是 V12、注册表里没有 v2
npm run verify:notations     # 109/109，含 A7 / B 组
npm run check-names          # 33 个名字 0 不一致

# 3) C++ 复原版命令 4 对照（make 产出 33 个可执行）
cd docs/restored/cpp && make && printf '2\n0\n4\n1\n0,1\n' | ./bin/pps4
#    → 0,1   （V12；若得到 0,0 说明又混进了 V11）
```

---

## 七、相关文档

| 想找 | 去哪 |
|---|---|
| V0~V12 口径、总表、扫描原始结果 | [`version-lineage.md`](./version-lineage.md) |
| 两版 `Ex()` 的逐函数技术对照（历史归档） | [`pps4-v2.md`](./pps4-v2.md) |
| 11/7 那轮的完整归档与 11/8 替换清单 | [`pps4-v2-changes/README.md`](./pps4-v2-changes/README.md) → [`STATUS.md`](./pps4-v2-changes/STATUS.md) |
| 第三批 precpr 的逐份差异与落地清单 | [`pps-precpr-batch/README.md`](./pps-precpr-batch/README.md) → [`STATUS.md`](./pps-precpr-batch/STATUS.md) |
| 两个临时文件集与扫描结果的入库说明 | [`process-artifacts/INTAKE-2026-11-15.md`](./process-artifacts/INTAKE-2026-11-15.md) |
| 每轮改了哪些文件 | [`CHANGELOG.md`](./CHANGELOG.md) |
