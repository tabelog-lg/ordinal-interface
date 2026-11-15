# 07 · 远端复核 + 3 个 C++ 基准验证（2026-11-15 第六、七轮）

本目录收录**上次交付 `ordinal-interface-temp-files.zip`（405 个文件，含 06 节）
之后新产生**的临时文件，覆盖两轮：

| 轮次 | 做了什么 | 留下的临时文件 |
|---|---|---|
| 第六轮「再看一下远端情况」 | codeload 下载 `main` 快照（commit `7d023f6`）、逐文件清点、读 11 份审查报告与 CHANGELOG、核对注册表与 C++ 基准数 | 内联审计脚本（重建）+ 快照审计输出 |
| 第七轮「补 3 个 C++ 基准」 | 把 3 个 `.cpp` 放进远端 `docs/restored/cpp/` 实编译，与远端 TS 逐条对拍 | 4 个对拍脚本 + 5 份原始输出 |

**共 11 个文件**：5 个脚本（3 个原本落盘、2 个按记录重建）、6 份原始输出。
全部脚本都在这两轮里**实跑过并落盘**，输出是重跑得到的，不是从对话记录抄的。

---

## `scripts/`（5 个）

| 脚本 | 来源 | 用途 |
|---|---|---|
| `remote_snapshot_audit.py` | **重建**（原本是内联 `python3 - <<'PY'`） | 读 `remote_main.zip`，打印 commit SHA、646 文件分布、docs 一级清单、33 个注册项、30 个 C++ 基准、真实 exe 对拍汇总。→ `evidence/remote-snapshot.txt` |
| `cpp_basis_diff.cjs` | 原本落盘 | **第一版全量对拍**：3 个新记号 × 序列长度 5 全组合 / 4 行 1 列矩阵，命令 1/2/3/4/5 全喂。暴露 **5267 条不一致**。→ `evidence/full-diff.txt` |
| `cpp_basis_diff2.cjs` | 原本落盘 | 5267 条差异归因后改的**精细版**：按 TS 的 `typeOf === '3'` 筛出极限表达式才比命令 4，命令 2/3 全量 + 400 对命令 5。**34978 条，0 不一致**。→ `evidence/limit-filtered.txt` |
| `cpp_basis_multicol.cjs` | 原本落盘（中途被 `sed` 改过两次） | 多列矩阵补测，让 `ppm2_precpr` 的 `c0 >= 1` 分支（`precpr2`）真正触发。块大小 120、整块超时即跳过并在样本里标出跳过块。**3392 条比对 / 960 条跳过 / 0 不一致**。→ `evidence/multicol-chunked*.txt` |
| `cpp_basis_multicol_precise.cjs` | **重建**（原本是内联 `node - <<'JS'`） | 上面那版的最终版：块大小 12，整块超时后**逐条回退**重跑，把「某一条卡死」与「同块其余命令」分开。**3920 条比对 / 432 条 C++ 卡死 / 0 不一致**。→ `evidence/multicol-precise.txt` |

### 两个脚本为什么值得保留（失败/中间版本）

- `cpp_basis_diff.cjs` 看似"全错"，其实是**归因依据**：它证明 5267 条差异只有两类成因
  ——命令 1 的 1-based（C++/exe 口径）vs 0-based（远端 11/07 修正）、以及零/后继
  表达式 `fs` 短路返回原串（A4 组）。两类都是**框架层**差异，现有 30 个 C++ 复原版
  同样如此，不是这 3 个 `.cpp` 的问题。删了就说不清 `diff2` 为什么要过滤。
- `cpp_basis_multicol.cjs` 的 960 条"跳过"是**整块高估**：块大小 120 时只要一条卡死
  整块就丢。`precise` 版逐条回退把真实卡死数收敛到 432。两版输出并列留存。

---

## `evidence/`（6 份原始输出）

| 文件 | 内容 |
|---|---|
| `remote-snapshot.txt` | commit `7d023f62dd957147b6b6373eb45a5912dddda636`、736 条目 / 646 文件、docs 一级 11 个 md、33 个记号（无 `pps4_v2`）、30 个 C++ 基准（无 `pps4_v2.cpp`）、真实 exe 对拍 26 记号 / 5626 条 / mismatch 280 |
| `full-diff.txt` | 3 个记号各 18755 / 18755 / 1535 条，不一致 2505 / 2505 / 257，合计 5267，按命令号分类 `{"1":5,"4":2500}` 等 |
| `limit-filtered.txt` | 34978 条，0 不一致（这就是 `cpp-basis-3/README.md` 里那张表的来源） |
| `multicol-chunked.txt` | 第一版分块输出（144 B）：`实际比对 3392 条，跳过 960 条，不一致 0 条`，尚未标跳过块 |
| `multicol-chunked-with-skips.txt` | 加了跳过块标记后的输出：8 个样本块，可见 `(0,0)(1,0)`、`(0,0,3)(1)` 这类列数不齐的矩阵 |
| `multicol-precise.txt` | 最终结论：`实际比对 3920 条，C++ 卡死 432 条，回退块 72 个，不一致 0 条` |

> 432 条卡死全是列数不齐 / 末行退化的多列矩阵：原 exe 不校验定义域，
> `precpr2()` 沿父链上溯不收敛，C++ 忠实复原所以同样卡住；TS 侧有 11/07 的护栏
> 能返回。属原程序固有行为，未加防护，以保持与其余 30 个 C++ 复原版一致。

---

## 复跑依赖（**不随本包交付**）

所有 `.cjs` 脚本都硬编码了两条本地路径：

```
cpp_verify/bin/{pps2_precpr,pps4_fourth,ppm2_precpr}   # make 产出的可执行（编译产物）
ts_verify/index.cjs                                    # 远端 src/notations/ 经 esbuild 打包（编译产物）
```

要复跑，先重建这两样：

```bash
# 1) 取出远端 docs/restored/cpp/，放入已交付的 3 个 .cpp，make
curl -sS -L -o remote_main.zip \
  https://codeload.github.com/tabelog-lg/ordinal-interface/zip/refs/heads/main
mkdir cpp_verify && cd cpp_verify && unzip -q ../remote_main.zip \
  'ordinal-interface-main/docs/restored/cpp/*'
mv ordinal-interface-main/docs/restored/cpp/* . && rm -rf ordinal-interface-main
cp /path/to/cpp-basis-3/*.cpp notations/     # 排除 README.md
make -j4                                      # 33 个可执行

# 2) 取出远端 src/，打包 TS 注册表
mkdir ts_verify && cd ts_verify && unzip -q ../remote_main.zip \
  'ordinal-interface-main/src/*'
mv ordinal-interface-main/src/* . && rm -rf ordinal-interface-main
esbuild notations/index.ts --bundle --platform=node --format=cjs --outfile=index.cjs

# 3) 跑
node cpp_basis_diff.cjs > full-diff.txt
```

`remote_snapshot_audit.py` 只依赖那个下载的 zip。

---

## 明确没有收录的（按既定口径）

| 类别 | 具体 | 理由 |
|---|---|---|
| 下载缓存 | `remote_main.zip`（1.1 MB） | 外部数据取回的缓存；之前 `/tmp/remote_dl/` 也按此口径排除 |
| 远端仓库已有内容的副本 | `remote_snapshot/`、`remote_full/`、`remote_key/`（14 份抽取文档）、`remote_clean/` | 不是我编写的东西，且远端仓库里本来就有；重复放没有意义 |
| 工程文件副本 | `cpp_verify/`（远端 `docs/restored/cpp/` 整目录 + 3 个 `.cpp`）、`ts_verify/`（远端 `src/*.ts` 57 份） | 工程文件，排除 |
| 编译产物 | `cpp_verify/bin/`（33 个可执行）、`ts_verify/index.cjs` | 编译产物，排除 |
| 已交付的正式产物 | `cpp-basis-3/`（README + 3 个 `.cpp`）、`cpp-basis-3.zip` | 上一轮已单独交付，按"发过就不再发"不重复 |
| 内联命令 | 若干次 `python3 - <<'PY'` / `node - <<'JS'` heredoc | 内容已重建为上面 2 个脚本；其余只是 `ls` / `find` / 抽取文件，无复用价值 |
| 一次性 sed 改动 | `cpp_basis_multicol.cjs` 中途的两版（块大小 6→4、加跳过块标记） | 只留最终版，中间态没有独立价值 |

---

## 怎么并进已有的临时文件包

本目录是**增量**。把 `07_cpp_basis_and_remote_audit/` 整个目录解压到
`ordinal-interface-temp-files.zip` 解压后的根目录即可：

```
ordinal-interface-temp-files/
├── README.md                          ← 建议加一行指向 07
├── 01_decompiled_slices/  …  06_pps_precpr_batch/
└── 07_cpp_basis_and_remote_audit/     ← 本包内容
```

合并后总数 **405 + 11 = 416 个文件**。顶层 `README.md` 需要补一小节
（照 `05_`/`06_` 的写法），本包顶层的 `README.md` 给了可粘贴的段落草案。

> 也可以不合并，单独留着这一节 —— 按你「发过的就不用再发」，本交付**只含 11 个
> 新文件 + 2 份说明**，不重发那 405 个。
