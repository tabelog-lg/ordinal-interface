// 【重建】PPM2 precpr 判定的插桩版 —— 用来确认 precpr/precpr2 是否真被调用。
//
// 原本写在 /tmp/ppm2_dbg.cpp（由 ONP2/notations/ppm2_precpr.cpp 复制后插桩），
// 本轮 /tmp 被清空后按对话记录重建。编译方式（注意 -I. 与 include 已改成本目录）：
//   cd ONP2 && g++ -O1 -std=c++17 -I. -o /tmp/ppm2_dbg main.cpp /tmp/ppm2_dbg.cpp
//
// 实测输出（证明判定确实触发）：
//   (0)(0)(1)        -> [D] hits=1 ret1=0 descend=0 c0=0 pr=0 L=2
//   (0,0)(1,0)(2,1)  -> [D] hits=1 ret1=0 descend=0 c0=1 pr=0 L=2
//
// 插桩加的是 hits / ret1 两个计数和一行 fprintf(stderr)，其余与正式版一致。
// 正式版见 ONP2/notations/ppm2_precpr.cpp（在 ONP2.zip 里）。
#include "matrix_bms.h"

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

static int precpr(int (*mm)[C], int pr, int r, int c0, int L) {
    for (int k = 0; ; k++) {
        if (L < k) return 0;
        if (mm[pr + k][c0] < mm[r + k][c0]) return 2;
        if (mm[r + k][c0] < mm[pr + k][c0]) return 1;
    }
}

static int precpr2(int (*mm)[C], int pr, int r, int c0, int L) {
    int chain[303]; memset(chain, 0, sizeof(chain));
    int row = pr + L, k = 0, marker = -1;
    for (;;) {
        if (row < pr - 1) {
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
    int hits = 0, ret1 = 0;                       // ★ 插桩
    if (c0 < 1) {
        for (int r = x - 2; pr < r; r--) {
            if (mm[r][c0] == mm[pr][c0]) {
                hits++; int q = precpr(mm, pr, r, c0, L); if (q == 1) ret1++;
                if (q != 1) descend = false;
            }
        }
    } else {
        int r = mm[x - 1][nc - 2];
        for (;;) {
            r = r - 1;
            if (!(pr < r)) break;
            if (mm[r][c0] == mm[pr][c0]) {
                hits++; int q = precpr2(mm, pr, r, c0, L); if (q == 1) ret1++;
                if (q != 1) descend = false;
            }
            r = mm[r][nc - 2];
        }
    }
    // ★ 插桩：把判定过程打到 stderr
    if (hits)
        fprintf(stderr, "[D] hits=%d ret1=%d descend=%d c0=%d pr=%d L=%d\n",
                hits, ret1, (int)descend, c0, pr, L);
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
