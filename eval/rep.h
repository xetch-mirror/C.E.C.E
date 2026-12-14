#ifndef REP_H
#define REP_H
#include <stdint.h>

#define REP_MAX  2048
#define CONTEMPT 30      /* centipawns: how much Java dislikes a draw */

void rep_clear(void);
void rep_push(uint64_t key);
void rep_pop(void);
/* halfmove: plies since the last capture or pawn move */
int  rep_is_repeat(uint64_t key, int halfmove);
/* ply: distance from the search root */
int  rep_draw_score(int ply);
#endif
