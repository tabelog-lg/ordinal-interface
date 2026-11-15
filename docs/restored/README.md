# 复原产物（移植依据）

`src/notations/` 里那 33 个 TS 记号不是凭空写的 —— 它们是从 ONP2 exe 的
**反编译产物**逐行复原出来的。复原的中间产物都放在这里，作为移植依据留档。

| 目录 | 内容 |
|---|---|
| `cpp/` | 33 个记号的 **C++ 复原版**（第一批 27 个 C++ exe + 第二批 3 个 VB.NET exe 的 C++ 移植） |
| `csharp/` | 第二批 3 个记号的 **VB.NET/C# 复原版**（还原回原始语言） |
| `lels-original-source/LELS.cpp` | **LELS 的原始 C++ 源码**（作者提供）—— 唯一一个有原始源码的记号，用来给 `cpp/` 和 `src/notations/lels.ts` 做逐条对拍 |

> 本目录只放**可编译的复原源码**。全部文档的总导航见 [`../README.md`](../README.md)；
> 实现审查报告在 [`../reviews/`](../reviews/README.md)，本轮修正取舍在
> [`../IMPLEMENTATION-NOTES.md`](../IMPLEMENTATION-NOTES.md)，临时反编译切片的清单在
> [`../process-artifacts/`](../process-artifacts/README.md)。

## 为什么放 `docs/` 而不是 `public/`

`public/` 下的文件会被 vite **原样拷进 `dist/`**，而这些是开发期的参考资料 ——
放进 `public/` 会白白增大线上产物。它们的性质是"这批 TS 代码是怎么来的"，
和 `docs/` 里原有的协议条文、原项目说明、标识符对照表是同一类东西。

`docs/` 不在 `tsconfig.json` 的 `include`（`["src"]`）里，也不会被 vite 处理，
只是安静地躺在仓库里。

## 怎么跑

```bash
# LELS：拿原始源码编译出的可执行给复原版做对拍（375 条命令）
# 注意：必须用 -O0 编 —— 原程序 txma() 返回局部数组地址（悬垂指针），
#       -O1 以上会在 compare0 里段错误。另外原程序 expand() 里的 cc 是未初始化
#       指针，跑命令 4 前需要给它补一个缓冲区（作者漏了声明）。
g++ -O0 -o /tmp/lels_orig lels-original-source/LELS.cpp

cd docs/restored/cpp && make          # 产出 bin/ 下 33 个可执行
python3 test.py                       # 自洽性不变量（27 个 C++ 记号）
python3 tools/check_vb.py             # 第二批 3 个：与 VB 直译版对拍
```

```bash
cd docs/restored/csharp/SimplifiedPrimitiveSequence && dotnet run
```

### 关于 `pps4.cpp`（2026-11-15 最终判定）

`cpp/notations/pps4.cpp` 与 TS 侧 `src/notations/pps4.ts` 都走
`DEC_SCAN_LE`（降级扫描下界 `a[p]-1`、回退写在循环体内），对应 **V12**
—— 11/1 与 11/15 两份 exe.c 逐字相同。

11/7 那份宽扫描实现是 **V11 错误代码**（下界 0、回退循环外），
11/08 曾误把它扶正为 `pps4`，11/15 已纠正并**整体删除**：
`pps4_v2.cpp` / `pps4_v2.ts`、`DEC_SCAN_LE_WIDE` 枚举与分支都不再存在，
**第五轮当时** `cpp/notations/` 回到 30 个文件；第六/七轮补齐 3 个 precpr
C++ 基准后为 **33 个**（与 PPS4 版本判定无关），见
[`../process-artifacts/INTAKE-2026-11-15-delta.md`](../process-artifacts/INTAKE-2026-11-15-delta.md)。

完整时间线见 [`../pps4-history.md`](../pps4-history.md)，两版规则的技术对照见
[`../pps4-v2.md`](../pps4-v2.md)，11/7 历史归档见
[`../pps4-v2-changes/README.md`](../pps4-v2-changes/README.md)。

## 它们和 `src/notations/` 的关系

```
反编译产物（*.exe.c）
        │  逐行复原
        ▼
docs/restored/cpp/*.cpp  ──────┐
        │                      │  移植 / 对拍基准
        │  （第二批另有 csharp/）│
        └──────────────────────┴──► src/notations/*.ts
```

C++ 版同时充当 TS 版的**对拍基准**：`tests/diff.cjs` 把同样的命令分别喂给
`docs/restored/cpp/bin/*` 和 TS 实现，逐条比输出。

## 已修正的复原错误

详见 `cpp/README.md`（"审计过程中据此修正了 7 处复原错误"）。
其中第 6、7 处是拿**源 exe** 实测后才发现复原错了 —— 对拍查不出这类问题，
因为两份实现同源同错。
