#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "san.h"

void san_format(const char board[64], SanMove m, const SanMove *legal,
                int count, char suffix, char out[10])
{
    char piece = (char)toupper((unsigned char)board[m.from]);
    int ff = m.from % 8, fr = m.from / 8;
    int capture = board[m.to] != '.' || (piece == 'P' && ff != m.to % 8);
    int n = 0;

    if (piece == 'K' && abs(m.to % 8 - ff) == 2) {
        strcpy(out, m.to % 8 == 6 ? "O-O" : "O-O-O");
        n = (int)strlen(out);
    } else {
        if (piece != 'P') {
            int clash = 0, same_file = 0, same_rank = 0;
            out[n++] = piece;
            for (int i = 0; i < count; i++) {
                int f = legal[i].from;
                if (f == m.from || legal[i].to != m.to || board[f] != board[m.from])
                    continue;
                clash = 1;
                if (f % 8 == ff) same_file = 1;
                if (f / 8 == fr) same_rank = 1;
            }
            if (clash && (!same_file || same_rank)) out[n++] = (char)('a' + ff);
            if (clash && same_file) out[n++] = (char)('1' + fr);
        } else if (capture) {
            out[n++] = (char)('a' + ff);
        }
        if (capture) out[n++] = 'x';
        out[n++] = (char)('a' + m.to % 8);
        out[n++] = (char)('1' + m.to / 8);
        if (m.promo) {
            out[n++] = '=';
            out[n++] = (char)toupper((unsigned char)m.promo);
        }
    }
    if (suffix) out[n++] = suffix;
    out[n] = '\0';
}
