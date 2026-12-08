/* Material: how many pieces each side has left, and what they are worth. */
#include "cece.h"
#include <stdio.h>
#include <string.h>

const int piece_val[7] = {0, 100, 320, 330, 500, 900, 0};

void material_count(const Pos *p, Material *m) {
    memset(m, 0, sizeof *m);
    for (int s = 0; s < 128; s++) {
        if (s & 0x88) { s += 7; continue; }
        int pc = p->b[s];
        if (!pc) continue;
        int ty = pc & 7, col = pc >> 3;
        m->count[col][ty]++;
        if (ty == KING) continue;
        m->value[col] += piece_val[ty];
        if (ty != PAWN) m->nonpawn[col] += piece_val[ty];
    }
}

void material_print(const Pos *p) {
    static const char *name[] = {"", "pawns", "knights", "bishops", "rooks", "queens"};
    Material m;
    int left[2] = {0, 0};
    material_count(p, &m);
    printf("%-10s %6s %6s\n", "", "White", "Black");
    for (int ty = PAWN; ty <= QUEEN; ty++) {
        printf("%-10s %6d %6d\n", name[ty], m.count[0][ty], m.count[1][ty]);
        left[0] += m.count[0][ty];
        left[1] += m.count[1][ty];
    }
    printf("%-10s %6d %6d\n", "pieces", left[0], left[1]);
    printf("%-10s %6d %6d\n", "value", m.value[0], m.value[1]);
    int d = m.value[0] - m.value[1];
    if (d > 0) printf("White is ahead by %d cp\n", d);
    else if (d < 0) printf("Black is ahead by %d cp\n", -d);
    else printf("Material is equal\n");
}