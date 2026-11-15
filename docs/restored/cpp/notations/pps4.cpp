// ============================================================================
//  Parented Predecessor Sequence 4
//
//  2026-11-15：本记号是 V12 口径（11/1 与 11/15 两份 exe.c 逐字相同），
//  降级扫描下界 a[p]-1、回退写在循环体内，即 DEC_SCAN_LE。
//  11/7 那份 V11 宽扫描实现是错误代码，已整体删除（含 pps4_v2 记号与
//  DEC_SCAN_LE_WIDE 模式），不再作为任何记号保留。
//
//  完整历史与版本谱系见 docs/pps4-history.md。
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
