#ifndef CECE_EXTRAS_H
#define CECE_EXTRAS_H
#include "../types.h"
int  gen_pawn(const Pos *p, int s, int *mv, int n, int caps);
int  gen_castle(const Pos *p, int *mv, int n);
void apply_special(Pos *p, int f, int t, int pr);
#endif