# 临时文件·增量交付（2026-11-15 第六、七轮）

**本包只含这次新产生的文件，不重发之前那 405 个。**
上次交付 `ordinal-interface-temp-files.zip` 时收在 `06_pps_precpr_batch/` 为止；
之后两轮（「再看一下远端情况」「补 3 个 C++ 基准」）新产生的临时文件全在这里。

```
README.md                                   ← 本文件
07_cpp_basis_and_remote_audit/
├── README.md                               ← 逐项详细说明、复跑方法、排除项
├── scripts/          5 个
└── evidence/         6 份
```

合计 **11 个文件 + 2 份说明**。逐项解释见 `07_cpp_basis_and_remote_audit/README.md`。

## 11 个文件一览

| 路径 | 是什么 |
|---|---|
| `scripts/remote_snapshot_audit.py` | 重建：远端 `main` 快照（commit `7d023f6`）结构审计 |
| `scripts/cpp_basis_diff.cjs` | 3 个 C++ 基准 ⇄ 远端 TS 的**全量**对拍（暴露 5267 条差异） |
| `scripts/cpp_basis_diff2.cjs` | 按「TS 判为极限才比命令 4」过滤后的精细版（34978 条 0 不一致） |
| `scripts/cpp_basis_multicol.cjs` | 多列矩阵补测，触发 `precpr2` 分支（分块版，带跳过块标记） |
| `scripts/cpp_basis_multicol_precise.cjs` | 重建：逐块 + 超时逐条回退的最终版（3920 条 0 不一致） |
| `evidence/remote-snapshot.txt` | commit SHA、646 文件分布、33 记号 / 30 C++ 基准、真实 exe 对拍汇总 |
| `evidence/full-diff.txt` | 全量对拍原始输出（5267 条差异，按命令号分类） |
| `evidence/limit-filtered.txt` | 精细版输出（34978 条，0 不一致） |
| `evidence/multicol-chunked.txt` | 分块版第一版输出 |
| `evidence/multicol-chunked-with-skips.txt` | 分块版带跳过块样本的输出 |
| `evidence/multicol-precise.txt` | 最终版输出（3920 条 / 432 条 C++ 卡死 / 0 不一致） |

5 个脚本里 **3 个原本就落盘在工作区**、**2 个是从内联 heredoc 按记录重建**
（`remote_snapshot_audit.py`、`cpp_basis_multicol_precise.cjs`）。
6 份输出全部是这轮**重跑**得到的，不是从对话记录抄的。

## 没收录的（按你定的范围）

- **下载缓存**：`remote_main.zip`（1.1 MB，codeload 取回的快照）
- **远端仓库已有内容的副本**：`remote_snapshot/`、`remote_full/`、`remote_key/`（14 份抽取文档）、`remote_clean/`
- **工程文件副本**：`cpp_verify/`（远端 `docs/restored/cpp/` 整目录）、`ts_verify/`（远端 `src/*.ts` 57 份）
- **编译产物**：`cpp_verify/bin/`（33 个可执行）、`ts_verify/index.cjs`
- **已交付的正式产物**：`cpp-basis-3.zip`（3 个 `.cpp` + README，上一轮已发）
- 若干次内联 `ls` / `find` / 抽取命令、以及 `cpp_basis_multicol.cjs` 的两版中间态

复跑脚本需要 `cpp_verify/bin/` 和 `ts_verify/index.cjs`，都是编译产物，按要求没放进包里；
重建步骤写在 `07_cpp_basis_and_remote_audit/README.md` 的「复跑依赖」一节。

## 怎么并进已有的包

把 `07_cpp_basis_and_remote_audit/` 解压到 `ordinal-interface-temp-files.zip`
解压后的根目录即可，合并后 **405 + 11 = 416 个文件**。顶层 `README.md` 可补这一段：

```markdown
### `07_cpp_basis_and_remote_audit/` —— 远端复核 + 3 个 C++ 基准验证

2026-11-15 第六、七轮的临时材料：远端 `main`（commit `7d023f6`）快照审计、
以及把 3 个 C++ 复原基准放进 `docs/restored/cpp/` 后与远端 TS 的逐条对拍。
5 个脚本（3 个原本落盘、2 个从内联 heredoc 重建）+ 6 份重跑输出。
全量对拍的 5267 条差异只有两类成因，都是远端 11/07 修正带来的框架层差异：
命令 1 的 1-based vs 0-based、零/后继 `fs` 短路返回原串；按「TS 判为极限才比
命令 4」过滤后 34978 条 0 不一致。多列矩阵补测（触发 `precpr2`）3920 条比对、
432 条 C++ 卡死、0 不一致。详见该目录下的 `README.md`。
```

不合并也行 —— 单独留着这一节，同样能看清这两轮做了什么。
