l#ifndef REP_H
#define REP_H
#include "cece.h"

#define CONTEMPT 30      /* centipawns: how much Java dislikes a draw */

void rep_clear(void);
void rep_push(const Pos *p);          /* remember p before moving from it */
void rep_pop(void);
int  rep_is_repeat(const Pos *p);     /* has p occurred earlier? */
int  rep_draw_score(int ply);         /* ply: distance from search root */
#endif
