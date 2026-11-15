// ============================================================================
//  Parented Predecessor Sequence 2 —— precpr 版（2026-11-15 第三批 exe.c）
//  与 pps2.cpp 唯一差别：步骤 1「链上有同值就回落父值」多一道 precpr 过滤。
// ============================================================================
#include "../common.h"
static const int BIAS = 1;
void name0() { puts("Parented Predecessor Sequence 2 (precpr)"); }
void limit(const char *s)      { seqLimit(atoi(s), BIAS); }
void type0(const char *s)      { seqType0(s, BIAS); }
void precursor(const char *s)  { seqPrecursor(s, BIAS); }
void compare0(const char *a, const char *b) { seqCompare(a, b, BIAS); }

/** 原程序 precpr(int*, int*, int)：比较两个数组前 m+1 项的字典序
 *  返回 1 = B<A 先出现；2 = A<B 先出现；0 = 到 m+1 项全相等 */
static int precpr(int *a, int A, int B, int m) {
    for (int k = 0; ; k++) {
        if (m < k) return 0;
        if (a[A + k] < a[B + k]) return 2;
        if (a[B + k] < a[A + k]) return 1;
    }
}

static void Ex(int *a, int n) {
    int v = a[x - 1], p = v - 2, L = (x - 1) - p;
    // 步骤 1：从 x-2 往下扫到 p+1；同值且 precpr != 1 才回落
    for (int i = x - 2; i > p; i--)
        if (a[i] == a[p] && precpr(a, p, i, L) != 1) a[x - 1] = a[p];
    // 步骤 2：末元素降级
    if (a[x - 1] != a[p]) a[x - 1] -= 1;
    // 步骤 3：按段复制（与 ppsEx 的 liftMode=false 完全一致）
    for (int c = 0; c < n; c++)
        for (int j = 0; j < L; j++) {
            int i = x - 1 + c * L + j;
            if ((i - p) % L == 0)      a[i + L] = a[i];
            else if (v - 1 < a[i - L]) a[i] = a[i - L] + L;
            else                       a[i] = a[i - L];
        }
    a[n * L + x - 1] = 0;
}
void expand(const char *ns, const char *seq) { seqExpand(ns, seq, BIAS, Ex); }
