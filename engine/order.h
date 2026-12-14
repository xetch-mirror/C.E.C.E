#ifndef CECE_ORDER_H
#define CECE_ORDER_H
#include "include/types.h"
void order_moves(const Pos *p, int *mv, int n, int ttmove, int ply);
void order_killer(int move, int ply);
#endif