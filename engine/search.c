/* Search: iterative deepening, alpha-beta, quiescence, MultiPV. */
#include "cece.h"
#include "rep.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

/* Milliseconds of processor time: plain C, works everywhere. */
long now_ms(void) { return (long)((double)clock() * 1000.0 / CLOCKS_PER_SEC); }

static long nodes, hard_end, nodelimit;
static int timed, stop;
static int pvt[MAXPLY][MAXPLY], pvl[MAXPLY];

static void check_time(void) {
    if (timed && now_ms() >= hard_end) stop = 1;
    if (nodelimit && nodes >= nodelimit) stop = 1;
}

static int mscore(const Pos *p, int m) {
    int f = m & 127, t = (m >> 8) & 127, pr = (m >> 16) & 7;
    int ty = p->b[f] & 7, v = p->b[t] & 7;
    if (!v && ty == PAWN && t == p->ep) v = PAWN;
    return (v ? 100 + 10 * v - ty : 0) + 50 * pr;
}

static int order(const Pos *p, int *mv, int *sc, int n) {
    for (int i = 0; i < n; i++) sc[i] = mscore(p, mv[i]);
    return n;
}

static void pick(int *mv, int *sc, int n, int i) {
    int b = i;
    for (int j = i + 1; j < n; j++) if (sc[j] > sc[b]) b = j;
    if (b != i) {
        int t = mv[i]; mv[i] = mv[b]; mv[b] = t;
        t = sc[i]; sc[i] = sc[b]; sc[b] = t;
    }
}

static int qsearch(const Pos *p, int al, int be, int ply) {
    pvl[ply] = ply;
    if ((++nodes & 2047) == 0) check_time();
    if (stop) return 0;
    int st = eval(p);
    if (ply >= MAXPLY - 1 || st >= be) return st;
    if (st > al) al = st;
    int mv[256], sc[256], n = gen(p, mv, 1);
    order(p, mv, sc, n);
    for (int i = 0; i < n; i++) {
        pick(mv, sc, n, i);
        Pos c = *p;
        if (!make(&c, mv[i])) continue;
        int s = -qsearch(&c, -be, -al, ply + 1);
        if (stop) return 0;
        if (s >= be) return s;
        if (s > al) al = s;
    }
    return al;
}

static int search(const Pos *p, int d, int al, int be, int ply) {
    pvl[ply] = ply;
    if (stop) return 0;
    if ((++nodes & 2047) == 0) check_time();
    if (ply >= MAXPLY - 1) return eval(p);
    if (p->half < 100 && rep_is_repeat(p)) return rep_draw_score(ply);
    int inchk = attacked(p, p->king[p->side], p->side ^ 1);
    if (inchk) d++;
    if (d <= 0) return qsearch(p, al, be, ply);
    if (p->half >= 100) return rep_draw_score(ply);
    int mv[256], sc[256], n = gen(p, mv, 0), legal = 0;
    order(p, mv, sc, n);
    rep_push(p);
    for (int i = 0; i < n; i++) {
        pick(mv, sc, n, i);
        Pos c = *p;
        if (!make(&c, mv[i])) continue;
        legal++;
        int s = -search(&c, d - 1, -be, -al, ply + 1);
        if (stop) break;
        if (s > al) {
            al = s;
            pvt[ply][ply] = mv[i];
            for (int j = ply + 1; j < pvl[ply + 1]; j++) pvt[ply][j] = pvt[ply + 1][j];
            pvl[ply] = pvl[ply + 1] > ply + 1 ? pvl[ply + 1] : ply + 1;
            if (al >= be) break;
        }
    }
    rep_pop();
    if (stop) return 0;
    if (!legal) return inchk ? -MATE + ply : 0;
    return al;
}

typedef struct { int m, s, len, pv[MAXPLY]; } Line;

static void pr_score(int s) {
    if (s > MATE - MAXPLY) printf("score mate %d", (MATE - s + 1) / 2);
    else if (s < -MATE + MAXPLY) printf("score mate %d", -(MATE + s + 1) / 2);
    else printf("score cp %d", s);
}

/* Searches the position, prints "info ..." lines and the final "bestmove". */
void search_root(const Pos *p, const Limits *lim) {
    int maxd = lim->depth, mtg = lim->movestogo, i, j;
    long mt = lim->movetime, wt = lim->wtime, bt = lim->btime;
    long wi = lim->winc, bi = lim->binc, soft = 0, hard = 0;
    int mpv = lim->multipv < 1 ? 1 : (lim->multipv > MAXPV ? MAXPV : lim->multipv);
    timed = 0;
    nodelimit = lim->nodes;
    if (maxd < 1 || maxd > 64) maxd = 64;

    int rm[256], nr = 0, mv[256], n = gen(p, mv, 0);
    for (i = 0; i < n; i++) { Pos c = *p; if (make(&c, mv[i])) rm[nr++] = mv[i]; }
    if (!nr) { puts("bestmove 0000"); return; }

    long start = now_ms();
    if (mt) { timed = 1; soft = hard = mt; }
    else if (wt || bt) {
        long my = p->side ? bt : wt, inc = p->side ? bi : wi, g = mtg ? mtg : 30;
        soft = my / g + inc * 3 / 4;
        hard = soft * 4;
        if (hard > my * 6 / 10) hard = my * 6 / 10;
        if (soft > hard) soft = hard;
        if (hard < 1) hard = 1;
        timed = 1;
    } else if (lim->infinite || (!lim->depth && !lim->nodes)) {
        timed = 1;                  /* no way to hear "stop" mid-search: cap at 10 s */
        soft = hard = 10000;
    }
    hard_end = start + hard;
    stop = 0;
    nodes = 0;

    static Line L[MAXPV], T[MAXPV];
    int np0 = mpv < nr ? mpv : nr;
    L[0].m = rm[0]; L[0].s = 0; L[0].len = 1; L[0].pv[0] = rm[0];

    rep_push(p);                    /* root joins the history */
    for (int d = 1; d <= maxd && !stop; d++) {
        int used[256] = {0}, ok = 1, np = np0;
        for (int k = 0; k < np && ok; k++) {
            int al = -INF, best = -1;
            for (i = 0; i < nr; i++) {
                if (used[i]) continue;
                Pos c = *p;
                make(&c, rm[i]);
                int s = -search(&c, d - 1, -INF, -al, 1);
                if (stop) { ok = 0; break; }
                if (best < 0 || s > al) {
                    al = s; best = i;
                    T[k].m = rm[i]; T[k].s = s; T[k].len = 0;
                    T[k].pv[T[k].len++] = rm[i];
                    for (j = 1; j < pvl[1]; j++) T[k].pv[T[k].len++] = pvt[1][j];
                }
            }
            if (!ok) break;
            used[best] = 1;
        }
        if (!ok) break;
        for (int k = 0; k < np; k++) L[k] = T[k];
        long el = now_ms() - start;
        for (int k = 0; k < np; k++) {
            printf("info depth %d multipv %d ", d, k + 1);
            pr_score(L[k].s);
            printf(" nodes %ld nps %ld time %ld pv", nodes, nodes * 1000 / (el + 1), el);
            for (j = 0; j < L[k].len; j++) { char b[8]; m2s(L[k].pv[j], b); printf(" %s", b); }
            putchar('\n');
        }
        /* best lines first at the root for the next iteration */
        int nrm[256], c2 = 0;
        for (int k = 0; k < np; k++) nrm[c2++] = L[k].m;
        for (i = 0; i < nr; i++) {
            int dup = 0;
            for (int k = 0; k < np; k++) if (rm[i] == L[k].m) dup = 1;
            if (!dup) nrm[c2++] = rm[i];
        }
        memcpy(rm, nrm, sizeof(int) * (size_t)nr);
        if (timed && now_ms() - start > soft / 2) break;
    }
    rep_pop();
    if (lim->infinite) uci_wait_stop();     /* UCI: must wait for "stop" */
    char b[8], b2[8];
    m2s(L[0].m, b);
    if (L[0].len > 1) { m2s(L[0].pv[1], b2); printf("bestmove %s ponder %s\n", b, b2); }
    else printf("bestmove %s\n", b);
}
