#include <stdlib.h>
#include <string.h>
#include "book.h"

static const char *lines[] = {
    "e2e4 e7e5 g1f3 b8c6 f1c4 f8c5 c2c3 g8f6 d2d3 d7d6",      /* Italian */
    "e2e4 e7e5 g1f3 b8c6 f1b5 a7a6 b5a4 g8f6 e1g1 f8e7",      /* Ruy Lopez */
    "e2e4 c7c5 g1f3 d7d6 d2d4 c5d4 f3d4 g8f6 b1c3 a7a6",      /* Sicilian Najdorf */
    "e2e4 c7c5 g1f3 b8c6 d2d4 c5d4 f3d4 g8f6 b1c3 e7e5",      /* Sicilian Sveshnikov */
    "e2e4 e7e6 d2d4 d7d5 b1c3 g8f6 c1g5 f8e7",                /* French Classical */
    "e2e4 e7e6 d2d4 d7d5 e4e5 c7c5 c2c3 b8c6 g1f3",           /* French Advance */
    "e2e4 c7c6 d2d4 d7d5 b1c3 d5e4 c3e4 c8f5 e4g3 f5g6",      /* Caro-Kann Classical */
    "e2e4 c7c6 d2d4 d7d5 e4e5 c8f5 g1f3 e7e6",                /* Caro-Kann Advance */
    "e2e4 d7d5 e4d5 d8d5 b1c3 d5a5",                          /* Scandinavian */
    "d2d4 d7d5 c2c4 e7e6 b1c3 g8f6 c1g5 f8e7",                /* Queen's Gambit Declined */
    "d2d4 d7d5 c2c4 c7c6 g1f3 g8f6 b1c3 d5c4",                /* Slav */
    "d2d4 g8f6 c2c4 g7g6 b1c3 f8g7 e2e4 d7d6 g1f3 e8g8",      /* King's Indian */
    "d2d4 d7d5 c1f4 g8f6 e2e3 c7c5 c2c3 b8c6",                /* London */
    "e2e4 e7e5 b1c3 g8f6 f2f4 d7d5 f4e5 f6e4",                   /* Vienna Gambit */
    "e2e3 e7e5 d2d3 d7d5 g1e2 g8f6 e2g3 b8c6 b1d2 f8d6 d2b3",    /* Cow Opening */
    "d2d4 g8f6 b1c3 d7d5 c1f4 e7e6 e2e3",                        /* Jobava London */
    "e2e4 g7g6 d2d4 f8g7 b1c3 d7d6 g1f3 e7e6 f1d3 g8e7",         /* Hippopotamus */
    "b2b3 e7e5 c1b2 b8c6 e2e3 d7d5",                             /* Nimzo-Larsen */
    "e2e4 c7c5 g1f3 b8c6 d2d4 c5d4 f3d4 g7g6",                   /* Accelerated Dragon */
    "e2e4 e7e5 g1f3 b8c6 f1c4 f8c5 b2b4 c5b4 c2c3 b4a5",         /* Evans Gambit */
    "e2e4 c7c5 c2c3 d7d5 e4d5 d8d5 d2d4",                        /* Alapin Sicilian */
    "e2e4 c7c5 d2d4 c5d4 c2c3 d4c3 b1c3",                        /* Smith-Morra */
    "e2e4 g8f6 e4e5 f6d5 d2d4 d7d6",                             /* Alekhine Defense */
    "e2e4 b8c6 d2d4 d7d5",                                       /* Nimzowitsch Defense */
    "f2f4 d7d5 g1f3 g8f6 e2e3",                                  /* Bird Opening */
    "d2d4 g8f6 c1g5 f6e4 g5f4",                                  /* Trompowsky */
    "d2d4 g8f6 c2c4 c7c5 d4d5 b7b5 c4b5 a7a6",                   /* Benko Gambit */
    "d2d4 d7d5 c2c4 b8c6 b1c3",                                  /* Chigorin */
    "d2d4 d7d5 g1f3 g8f6 e2e3 e7e6 f1d3",                        /* Colle System */
    "b2b4 e7e5 c1b2 f8b4 b2e5",                                  /* Sokolsky */
#ifdef BOOK_UNSOUND
    "e2e4 e7e5 g1f3 b8c6 f1c4 f8c5 c4f7 e8f7",                   /* Jerome Gambit */
    "d2d4 e7e5 d4e5 b8c6 g1f3 d8e7",                             /* Englund Gambit */
    "e2e4 c7c6 d2d4 d7d5 b1c3 d5e4 c3e4 g8f6 e4g5 h7h6 g5f7 e8f7", /* Alien Gambit */
    "e2e4 e7e5 g1f3 g8f6 f3e5 b8c6 e5c6 d7c6",                   /* Stafford Gambit */
"e2e4 c7c6 d2d4 d7d5 e4d5 c6d5 f1d3 b8c6 c2c3 g8f6", /* Exchange */
"e2e4 c7c6 d2d4 d7d5 e4d5 c6d5 c2c4 g8f6 b1c3 e7e6", /* Panov */
"e2e4 c7c6 b1c3 d7d5 g1f3 c8g4 h2h3 g4f3 d1f3",      /* Two Knights */
"e2e4 e7e5 e1e2", /* Bongcloud?? */
#endif
};

int book_probe(const char *moves, char out[6])
{
    size_t len = strlen(moves);
    int seen = 0;

    while (len && strchr(" \r\n", moves[len - 1])) len--;

    for (size_t i = 0; i < sizeof lines / sizeof *lines; i++) {
        const char *p = lines[i];
        if (len) {
            if (strncmp(p, moves, len) || p[len] != ' ') continue;
            p += len + 1;
        }
        size_t n = strcspn(p, " ");
        if (rand() % ++seen == 0) {   /* random pick among matches */
            memcpy(out, p, n);
            out[n] = '\0';
        }
    }
    return seen > 0;
}
