/* CECE "Java" - shared types and module interfaces. Include this FIRST. */
#ifndef CECE_H
#define CECE_H

#define START "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"
#define INF 30000
#define MATE 29000
#define MAXPLY 128
#define MAXPV 16

/* A move packs: from | to << 8 | promotion piece << 16 */
#define MOVE(f, t, pr) ((f) | ((t) << 8) | ((pr) << 16))

enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING };

/* 0x88 board. piece = type | (color << 3), color 0 = White, 1 = Black. */
typedef struct {
    signed char b[128];
    int side, castle, ep, half, king[2];   /* castle bits: K=1 Q=2 k=4 q=8 */
} Pos;

/* What the GUI asked for in "go ...". Zero means "not given". */
typedef struct {
    int depth, multipv, infinite, movestogo;
    long movetime, wtime, btime, winc, binc, nodes;
} Limits;

/* How many pieces each side has left, and what they are worth. */
typedef struct {
    int count[2][7];      /* [color][piece type] */
    int value[2];         /* all pieces except the king */
    int nonpawn[2];       /* knights, bishops, rooks, queens only */
} Material;

/* engine/board.c : core rules */
int  attacked(const Pos *p, int sq, int by);
int  gen(const Pos *p, int *mv, int caps);       /* pseudo-legal moves */
int  make(Pos *p, int m);                        /* 0 = illegal */
void set_fen(Pos *p, const char *fen);
void m2s(int m, char *s);                        /* move -> "e2e4" */
int  parse_move(const Pos *p, const char *s);    /* "e2e4" -> move, 0 = none */
unsigned long long perft(const Pos *p, int depth);

/* engine/extras.c : special rules (en passant, promotion, castling, ...) */
int  gen_pawn(const Pos *p, int s, int *mv, int n, int caps);
int  gen_castle(const Pos *p, int *mv, int n);
void apply_special(Pos *p, int f, int t, int pr);

/* eval/material.c : piece counts and values */
extern const int piece_val[7];
void material_count(const Pos *p, Material *m);
void material_print(const Pos *p);

/* eval/eval.c : evaluation */
int eval(const Pos *p);                          /* centipawns, side to move */

/* engine/search.c : search */
long now_ms(void);
void search_root(const Pos *p, const Limits *lim);   /* prints info + bestmove */

/* loader/uci.c : talks to the chess app */
void uci_wait_stop(void);   /* block until "stop" (go infinite) */
void uci_loop(void);

#endif