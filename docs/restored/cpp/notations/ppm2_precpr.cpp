// ============================================================================
//  Parented Predecessor Matrix 2 —— precpr 版（第三批 exe.c）
//  与 ppm.cpp 唯一差别：descendOrFall 的判定加 precpr / precpr2 过滤。
// ============================================================================
#include "../matrix_bms.h"
static const int C = 20;
static int m[ROWMAX][C];
static int w[ROWMAX][C];

void name0() { puts("Parented Predecessor Matrix 2 (precpr)"); }
void limit(const char *s) {
    int n = atoi(s);
    memset(m, 0, sizeof(m));
    for (int i = 0; i < n; i++) m[1][i] = 1;
    if (n == 0) cout << "(0)(0)" << endl;
    else        maout<C>(m, 2, n);
}
void type0(const char *s)      { matrixType0<C>(s, m, 0); }
void precursor(const char *s)  { matrixPrecursor<C>(s, m, 0); }
void compare0(const char *a, const char *b) { matrixCompare<C>(a, b, m, 0); }

/** 矩阵版 precpr：比较 m[pr+k][c0] 与 m[r+k][c0]（k=0..L）的字典序 */
static int precpr(int (*mm)[C], int pr, int r, int c0, int L) {
    for (int k = 0; ; k++) {
        if (L < k) return 0;
        if (mm[pr + k][c0] < mm[r + k][c0]) return 2;
        if (mm[r + k][c0] < mm[pr + k][c0]) return 1;
    }
}

/** 矩阵版 precpr2：沿 c0-1 列的父链上溯收集行号，再比较两段。
 *  ★ Ghidra 输出里 local_14 未初始化、local_4d8 索引可能越界，属于不可靠区域；
 *    这里按语义直译，未用源 exe 对拍验证。详见 docs/。 */
static int precpr2(int (*mm)[C], int pr, int r, int c0, int L) {
    int chain[303]; memset(chain, 0, sizeof(chain));
    int row = pr + L;                 // &mm[x-1][c0-1] 的行号（pr+L == x-1）
    int k = 0, marker = -1;
    for (;;) {
        if (row < pr - 1) {           // 指针退到基址之前 -> 进入比较阶段
            k--;
            for (int t = 0; ; t++) {
                if (k < t) return 0;
                int A = (k - t >= 0 && k - t < 303) ? mm[chain[k - t] - 1][c0] : 0;
                int B = (marker >= 0 && marker - t >= 0 && marker - t < 303)
                            ? mm[chain[marker - t] - 1][c0] : 0;
                if (A < B) return 2;
                if (marker - t < 0 || B < A) return 1;
            }
        }
        if (k < 303) chain[k] = row;
        if (row == r) marker = k;
        int v = mm[row][c0 - 1];
        if (v == 0 && row != pr) return 0;
        row = v - 1;
        k++;
        if (k >= 303) return 0;
    }
}

static void Ex(int (*mm)[C], int n) {
    for (int r = 0; r < x; r++)
        for (int j = 0; j < y; j++) w[r][j] = mm[r][j];

    int nc = 0;
    while (mm[x - 1][nc] != 0) nc++;
    int c0 = nc - 1;
    int pr = mm[x - 1][c0] - 1;
    int L  = (x - 1) - pr;
    if (x == 2 && y != 1) y--;

    bool descend = true;
    if (c0 < 1) {
        for (int r = x - 2; pr < r; r--)
            if (mm[r][c0] == mm[pr][c0] && precpr(mm, pr, r, c0, L) != 1)
                descend = false;
    } else {
        int r = mm[x - 1][nc - 2];
        for (;;) {
            r = r - 1;
            if (!(pr < r)) break;
            if (mm[r][c0] == mm[pr][c0] && precpr2(mm, pr, r, c0, L) != 1)
                descend = false;
            r = mm[r][nc - 2];
        }
    }
    if (descend) mm[x - 1][c0] -= 1;
    else         mm[x - 1][c0]  = mm[pr][c0];

    for (int j = nc; mm[pr][j] != 0; j++)
        mm[x - 1][j] = (mm[pr][j] + mm[x - 1][c0]) - mm[pr][c0];

    for (int r = x; r <= n * L + x; r++) {
        if ((r - pr) % L == 0) {
            for (int j = 0; j < y; j++)
                mm[r][j] = (j < c0) ? mm[r - L][j] + L : mm[r - L][j];
        } else {
            for (int j = 0; j < y; j++)
                mm[r][j] = (pr < mm[r - L][j]) ? mm[r - L][j] + L : mm[r - L][j];
        }
    }
    x = n * L + x - 1;
}
void expand(const char *ns, const char *seq) {
    int n = atoi(ns);
    int rows = 0, cols = 0;
    txma<C>(seq, m, rows, cols, 0);
    x = rows; y = cols;
    if (n == 0) { maout<C>(m, x - 1, y); return; }
    Ex(m, n);
    dumpMat<C>(m, x, y);
}
