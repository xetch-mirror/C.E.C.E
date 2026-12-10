#ifndef CECE_BOARD_H
#define CECE_BOARD_H
#include "../types.h"
int  attacked(const Pos *p, int sq, int by);
int  gen(const Pos *p, int *mv, int caps);
int  make(Pos *p, int m);
void set_fen(Pos *p, const char *fen);
void m2s(int m, char *s);
int  parse_move(const Pos *p, const char *s);
unsigned long long perft(const Pos *p, int depth);
#endif