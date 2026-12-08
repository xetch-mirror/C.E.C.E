/* Special rules: pawn pushes, promotion, en passant, castling. */
#include "cece.h"
#include <stdlib.h>

#define ADD(f, t, pr) (mv[n++] = MOVE(f, t, pr))

static int add_promos(int *mv, int n, int s, int t) {
    for (int q = KNIGHT; q <= QUEEN; q++) mv[n++] = MOVE(s, t, q);
    return n;
}

/* Moves of the pawn on square s: pushes, double push, captures,
   promotions and en passant. caps=1: captures and promotions only. */
int gen_pawn(const Pos *p, int s, int *mv, int n, int caps) {
    int us = p->side, d = us ? -16 : 16, last = us ? 0 : 7, start = us ? 6 : 1;
    int t = s + d;
    if (!(t & 0x88) && !p->b[t]) {
        if ((t >> 4) == last) n = add_promos(mv, n, s, t);
        else if (!caps) {
            ADD(s, t, 0);
            if ((s >> 4) == start && !p->b[t + d]) ADD(s, t + d, 0);
        }
    }
    for (int i = -1; i <= 1; i += 2) {
        t = s + d + i;
        if (t & 0x88) continue;
        int v = p->b[t];
        if ((v && (v >> 3) != us) || t == p->ep) {     /* capture or en passant */
            if ((t >> 4) == last) n = add_promos(mv, n, s, t);
            else ADD(s, t, 0);
        }
    }
    return n;
}

/* Castling moves for the side to move. */
int gen_castle(const Pos *p, int *mv, int n) {
    int us = p->side, base = us ? 112 : 0, opp = us ^ 1;
    if (p->king[us] != base + 4) return n;
    if ((p->castle & (us ? 4 : 1)) && !p->b[base + 5] && !p->b[base + 6] &&
        !attacked(p, base + 4, opp) && !attacked(p, base + 5, opp) &&
        !attacked(p, base + 6, opp))
        ADD(base + 4, base + 6, 0);
    if ((p->castle & (us ? 8 : 2)) && !p->b[base + 1] && !p->b[base + 2] &&
        !p->b[base + 3] && !attacked(p, base + 4, opp) &&
        !attacked(p, base + 3, opp) && !attacked(p, base + 2, opp))
        ADD(base + 4, base + 2, 0);
    return n;
}

/* Castling rights a square takes away when a piece leaves or lands on it. */
static int rights_lost(int sq) {
    switch (sq) {
    case 0:   return 2;    /* a1 */
    case 4:   return 3;    /* e1 */
    case 7:   return 1;    /* h1 */
    case 112: return 8;    /* a8 */
    case 116: return 12;   /* e8 */
    case 119: return 4;    /* h8 */
    }
    return 0;
}

/* Called by make() right after the piece moved from f to t (side not yet
   flipped): removes the en passant victim, promotes, moves the castling
   rook, sets the new en passant square and updates castling rights. */
void apply_special(Pos *p, int f, int t, int pr) {
    int us = p->side, ty = p->b[t] & 7;
    if (ty == PAWN) {
        if (t == p->ep) p->b[t + (us ? 16 : -16)] = 0;        /* en passant */
        if (pr) p->b[t] = pr | (us << 3);                     /* promotion  */
        p->ep = abs(t - f) == 32 ? (f + t) / 2 : -1;          /* double push */
    } else p->ep = -1;
    if (ty == KING && abs(t - f) == 2) {                      /* castling   */
        if (t > f) { p->b[t - 1] = p->b[t + 1]; p->b[t + 1] = 0; }
        else       { p->b[t + 1] = p->b[t - 2]; p->b[t - 2] = 0; }
    }
    p->castle &= ~(rights_lost(f) | rights_lost(t));
}