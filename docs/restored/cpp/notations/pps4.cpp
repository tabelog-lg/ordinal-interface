// ============================================================================
//  Parented Predecessor Sequence 4
//
//  2026-11-15 第三批：本记号回到 11/1 原版（降级扫描下界 a[p]-1、
//  回退写在循环体内）。11/7 那份宽扫描实现不再冒充 pps4，改由独立记号
//  pps4_v2（见 pps4_v2.cpp）承载。
//
//  完整对照见 docs/pps4-v2.md 与 docs/pps-precpr-batch/。
// ============================================================================
#include "../common.h"

static const int BIAS = 1;

void name0() { puts("Parented Predecessor Sequence 4"); }

void limit(const char *s)      { seqLimit(atoi(s), BIAS); }
void type0(const char *s)      { seqType0(s, BIAS); }
void precursor(const char *s)  { seqPrecursor(s, BIAS); }
void compare0(const char *a, const char *b) { seqCompare(a, b, BIAS); }

static void Ex(int *a, int n) { ppsEx(a, n, DEC_SCAN_LE, false); }

void expand(const char *ns, const char *seq) { seqExpand(ns, seq, BIAS, Ex); }
