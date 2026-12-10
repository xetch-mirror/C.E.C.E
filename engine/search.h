#ifndef CECE_SEARCH_H
#define CECE_SEARCH_H
#include "../types.h"
typedef struct {
    int depth, multipv, infinite, movestogo;
    long movetime, wtime, btime, winc, binc, nodes;
} Limits;
long now_ms(void);
void search_root(const Pos *p, const Limits *lim);
#endif