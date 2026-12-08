/* Board rules: attacks, move generation, make move, FEN, move text. */
#include "cece.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static const int kn[8] = {33, 31, 18, 14, -33, -31, -18, -14};
static const int kg[8] = {1, -1, 16, -16, 15, -15, 17, -17};   /* also queen */
static const int bd[4] = {15, 17, -15, -17};
static const int rd[4] = {1, -1, 16, -16};

static int cmask[128];

void board_init(void) {
    for (int i = 0; i < 128; i++) cmask[i] = 15;
    cmask[0] = 13; cmask[4] = 12; cmask[7] = 14;
    cmask[112] = 7; cmask[116] = 3; cmask[119] = 11;
}

int attacked(const Pos *p, int sq, int by) {
    int t, i, d, pc, c = by << 3;
    t = sq + (by ? 15 : -15);
    if (!(t & 0x88) && p->b[t] == (PAWN | c)) return 1;
    t = sq + (by ? 17 : -17);
    if (!(t & 0x88) && p->b[t] == (PAWN | c)) return 1;
    for (i = 0; i < 8; i++) {
        t = sq + kn[i];
        if (!(t & 0x88) && p->b[t] == (KNIGHT | c)) return 1;
        t = sq + kg[i];
        if (!(t & 0x88) && p->b[t] == (KING | c)) return 1;
    }
    for (i = 0; i < 4; i++) {
        d = bd[i];
        for (t = sq + d; !(t & 0x88); t += d) {
            pc = p->b[t];
            if (pc) { if (pc == (BISHOP | c) || pc == (QUEEN | c)) return 1; break; }
        }
        d = rd[i];
        for (t = sq + d; !(t & 0x88); t += d) {
            pc = p->b[t];
            if (pc) { if (pc == (ROOK | c) || pc == (QUEEN | c)) return 1; break; }
        }
    }
    return 0;
}

#define ADD(f, t, pr) (mv[n++] = (f) | ((t) << 8) | ((pr) << 16))

/* Pseudo-legal moves. caps=1: captures and promotions only. */
int gen(const Pos *p, int *mv, int caps) {
    int n = 0, us = p->side, s, t, i, q, pc, ty;
    for (s = 0; s < 128; s++) {
        if (s & 0x88) { s += 7; continue; }
        pc = p->b[s];
        if (!pc || (pc >> 3) != us) continue;
        ty = pc & 7;
        if (ty == PAWN) {
            int d = us ? -16 : 16, pr = us ? 0 : 7, st = us ? 6 : 1;
            t = s + d;
            if (!(t & 0x88) && !p->b[t]) {
                if ((t >> 4) == pr) { for (q = KNIGHT; q <= QUEEN; q++) ADD(s, t, q); }
                else if (!caps) {
                    ADD(s, t, 0);
                    if ((s >> 4) == st && !p->b[t + d]) ADD(s, t + d, 0);
                }
            }
            for (i = -1; i <= 1; i += 2) {
                t = s + d + i;
                if (t & 0x88) continue;
                int v = p->b[t];
                if ((v && (v >> 3) != us) || t == p->ep) {
                    if ((t >> 4) == pr) { for (q = KNIGHT; q <= QUEEN; q++) ADD(s, t, q); }
                    else ADD(s, t, 0);
                }
            }
        } else if (ty == KNIGHT || ty == KING) {
            const int *dl = ty == KNIGHT ? kn : kg;
            for (i = 0; i < 8; i++) {
                t = s + dl[i];
                if (t & 0x88) continue;
                q = p->b[t];
                if (q && (q >> 3) == us) continue;
                if (caps && !q) continue;
                ADD(s, t, 0);
            }
            if (ty == KING && !caps && s == (us ? 116 : 4)) {
                int base = us ? 112 : 0, opp = us ^ 1;
                if ((p->castle & (us ? 4 : 1)) && !p->b[base + 5] && !p->b[base + 6] &&
                    !attacked(p, base + 4, opp) && !attacked(p, base + 5, opp) &&
                    !attacked(p, base + 6, opp))
                    ADD(s, base + 6, 0);
                if ((p->castle & (us ? 8 : 2)) && !p->b[base + 1] && !p->b[base + 2] &&
                    !p->b[base + 3] && !attacked(p, base + 4, opp) &&
                    !attacked(p, base + 3, opp) && !attacked(p, base + 2, opp))
                    ADD(s, base + 2, 0);
            }
        } else {
            const int *dl = ty == BISHOP ? bd : (ty == ROOK ? rd : kg);
            int nd = ty == QUEEN ? 8 : 4;
            for (i = 0; i < nd; i++)
                for (t = s + dl[i]; !(t & 0x88); t += dl[i]) {
                    q = p->b[t];
                    if (q && (q >> 3) == us) break;
                    if (!caps || q) ADD(s, t, 0);
                    if (q) break;
                }
        }
    }
    return n;
}

/* Plays m on p. Returns 0 if it leaves our king in check (p is then junk). */
int make(Pos *p, int m) {
    int f = m & 127, t = (m >> 8) & 127, pr = (m >> 16) & 7;
    int pc = p->b[f], ty = pc & 7, us = p->side, cap = p->b[t];
    p->half++;
    if (ty == PAWN || cap) p->half = 0;
    if (ty == PAWN && t == p->ep && !cap) p->b[t + (us ? 16 : -16)] = 0;
    p->b[t] = pc;
    p->b[f] = 0;
    if (pr) p->b[t] = pr | (us << 3);
    p->ep = (ty == PAWN && abs(t - f) == 32) ? (f + t) / 2 : -1;
    if (ty == KING) {
        p->king[us] = t;
        if (abs(t - f) == 2) {
            if (t > f) { p->b[t - 1] = p->b[t + 1]; p->b[t + 1] = 0; }
            else       { p->b[t + 1] = p->b[t - 2]; p->b[t - 2] = 0; }
        }
    }
    p->castle &= cmask[f] & cmask[t];
    p->side ^= 1;
    return !attacked(p, p->king[us], p->side);
}

void m2s(int m, char *s) {
    int f = m & 127, t = (m >> 8) & 127, pr = (m >> 16) & 7;
    s[0] = 'a' + (f & 7); s[1] = '1' + (f >> 4);
    s[2] = 'a' + (t & 7); s[3] = '1' + (t >> 4);
    s[4] = pr ? "nbrq"[pr - 2] : 0;
    s[5] = 0;
}

int parse_move(const Pos *p, const char *s) {
    int mv[256], n = gen(p, mv, 0);
    char buf[8];
    for (int i = 0; i < n; i++) {
        m2s(mv[i], buf);
        if (!strcmp(buf, s)) { Pos c = *p; if (make(&c, mv[i])) return mv[i]; }
    }
    return 0;
}

void set_fen(Pos *p, const char *c) {
    int r = 7, f = 0;
    memset(p, 0, sizeof *p);
    p->ep = -1;
    for (; *c && *c != ' '; c++) {
        if (*c == '/') { r--; f = 0; }
        else if (isdigit((unsigned char)*c)) f += *c - '0';
        else {
            const char *k = strchr("pnbrqk", tolower((unsigned char)*c));
            if (!k) continue;
            int ty = (int)(k - "pnbrqk") + 1, col = islower((unsigned char)*c) ? 1 : 0;
            int s = r * 16 + f++;
            if (s & 0x88) continue;
            p->b[s] = ty | (col << 3);
            if (ty == KING) p->king[col] = s;
        }
    }
    while (*c == ' ') c++;
    p->side = (*c == 'b');
    while (*c && *c != ' ') c++;
    while (*c == ' ') c++;
    for (; *c && *c != ' '; c++)
        p->castle |= *c == 'K' ? 1 : *c == 'Q' ? 2 : *c == 'k' ? 4 : *c == 'q' ? 8 : 0;
    while (*c == ' ') c++;
    if (*c && *c != '-' && c[1]) p->ep = (c[1] - '1') * 16 + (c[0] - 'a');
    while (*c && *c != ' ') c++;
    while (*c == ' ') c++;
    p->half = *c ? atoi(c) : 0;
}

unsigned long long perft(const Pos *p, int d) {
    if (!d) return 1;
    int mv[256], n = gen(p, mv, 0);
    unsigned long long t = 0;
    for (int i = 0; i < n; i++) {
        Pos c = *p;
        if (make(&c, mv[i])) t += perft(&c, d - 1);
    }
    return t;
}