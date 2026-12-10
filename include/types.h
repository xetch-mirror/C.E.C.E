#ifndef CECE_TYPES_H
#define CECE_TYPES_H
#define START "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"
#define INF 30000
#define MATE 29000
#define MAXPLY 128
#define MAXPV 16
/* from | to << 8 | promotion << 16 */
#define MOVE(f, t, pr) ((f) | ((t) << 8) | ((pr) << 16))
enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING };
/* 0x88 board. piece = type | (color << 3) */
typedef struct {
    signed char b[128];
    int side, castle, ep, half, king[2];   /* K=1 Q=2 k=4 q=8 */
} Pos;
#endif