// ============================================================================
//  fourth weak Parented Predecessor Sequence 4 —— 全新变体（第三批 exe.c）
//  降级：条件 a[c]==a[p]、下界 0、回退在循环外（同 pps4_v2 但用 == 而非 <=）
//  复制：提升点在第一段(c==0)且末元素已降级时，写成原末元素值 v（而非 a[i]+L）
// ============================================================================
#include "../common.h"
static const int BIAS = 1;
void name0() { puts("fourth weak Parented Predecessor Sequence 4"); }
void limit(const char *s)      { seqLimit(atoi(s), BIAS); }
void type0(const char *s)      { seqType0(s, BIAS); }
void precursor(const char *s)  { seqPrecursor(s, BIAS); }
void compare0(const char *a, const char *b) { seqCompare(a, b, BIAS); }

static void Ex(int *a, int n) {
    int v = a[x - 1], p = v - 2, L = (x - 1) - p;
    for (int i = x - 2; i > p; i--)
        if (a[i] == a[p]) a[x - 1] = a[p];
    if (a[x - 1] != a[p]) {
        int c = v - 3;
        for (; c >= 0; c--)
            if (a[c] == a[p]) { a[x - 1] = c + 2; break; }
        if (c < 0) a[x - 1] = a[p];
    }
    for (int c = 0; c < n; c++)
        for (int j = 0; j < L; j++) {
            int i = x - 1 + c * L + j;
            if ((i - p) % L == 0) {
                if (a[x - 1] == a[p])      a[i + L] = a[i];
                else if (c == 0)           a[i + L] = v;
                else                       a[i + L] = L + a[i];
            }
            else if (v - 1 < a[i - L])     a[i] = a[i - L] + L;
            else                           a[i] = a[i - L];
        }
    a[n * L + x - 1] = 0;
}
void expand(const char *ns, const char *seq) { seqExpand(ns, seq, BIAS, Ex); }
