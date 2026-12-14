#ifndef CECE_TT_H
#define CECE_TT_H
#include "include/types.h"
enum { TT_EXACT, TT_LOWER, TT_UPPER };
typedef struct {
    unsigned long long key;
    int move;
    short score;
    signed char depth, flag;
} TTEntry;
void tt_init(void);
unsigned long long tt_key(const Pos *p);
int  tt_probe(unsigned long long key, int ply, TTEntry *out);
void tt_store(unsigned long long key, int ply, int depth,
              int score, int flag, int move);
#endif