#include "order.h"

static int killer[MAXPLY][2];

static int score(const Pos *p, int m, int ttmove, int ply) {
    int from = m & 255, to = (m >> 8) & 255;
    if (m == ttmove) return 1000000;
    if (p->b[to])
        return 100000 + (p->b[to] & 7) * 10 - (p->b[from] & 7);
    if (m >> 16) return 90000;
    if (m == killer[ply][0]) return 80000;
    if (m == killer[ply][1]) return 70000;
    return 0;
}

void order_moves(const Pos *p, int *mv, int n, int ttmove, int ply) {
    int s[256];
    for (int i = 0; i < n; i++) {
        int m = mv[i], v = score(p, m, ttmove, ply), j = i;
        for (; j > 0 && s[j - 1] < v; j--) {
            s[j] = s[j - 1];
            mv[j] = mv[j - 1];
        }
        s[j] = v;
        mv[j] = m;
    }
}

void order_killer(int move, int ply) {
    if (killer[ply][0] == move) return;
    killer[ply][1] = killer[ply][0];
    killer[ply][0] = move;
}