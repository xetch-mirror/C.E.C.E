#include <string.h>
#include "tt.h"

#define SIZE (1 << 20)
static TTEntry table[SIZE];
static unsigned long long zp[16][128], zs, zc[16], ze[128];

static unsigned long long rnd(void) {
    static unsigned long long x = 0x9E3779B97F4A7C15ULL;
    x ^= x << 13; x ^= x >> 7; x ^= x << 17;
    return x;
}

void tt_init(void) {
    for (int i = 0; i < 16; i++) {
        zc[i] = rnd();
        for (int s = 0; s < 128; s++) zp[i][s] = rnd();
    }
    for (int s = 0; s < 128; s++) ze[s] = rnd();
    zs = rnd();
    memset(table, 0, sizeof table);
}

unsigned long long tt_key(const Pos *p) {
    unsigned long long k = zc[p->castle & 15] ^ ze[p->ep & 127];
    for (int s = 0; s < 128; s++)
        if (!(s & 0x88) && p->b[s]) k ^= zp[p->b[s] & 15][s];
    return p->side ? k ^ zs : k;
}

int tt_probe(unsigned long long key, int ply, TTEntry *out) {
    TTEntry *e = &table[key & (SIZE - 1)];
    if (e->key != key) return 0;
    *out = *e;
    if (out->score > MATE - MAXPLY) out->score -= ply;
    if (out->score < -MATE + MAXPLY) out->score += ply;
    return 1;
}

void tt_store(unsigned long long key, int ply, int depth,
              int score, int flag, int move) {
    TTEntry *e = &table[key & (SIZE - 1)];
    if (score > MATE - MAXPLY) score += ply;
    if (score < -MATE + MAXPLY) score -= ply;
    e->key = key; e->move = move; e->score = score;
    e->depth = depth; e->flag = flag;
}