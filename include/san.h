#ifndef SAN_H
#define SAN_H
/* Squares: a1=0, b1=1 ... h8=63.
   Board: "PNBRQK" white, "pnbrqk" black, '.' empty. */
typedef struct {
    int from, to;
    char promo;          /* 'q','r','b','n' or 0 */
} SanMove;

/* legal: all legal moves in the position (to tell two knights apart).
   suffix: '+' check, '#' mate, 0 neither. */
void san_format(const char board[64], SanMove m, const SanMove *legal,
                int count, char suffix, char out[10]);
#endif
