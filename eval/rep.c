#include "rep.h"

static uint64_t keys[REP_MAX];
static int top;

void rep_clear(void)        { top = 0; }
void rep_push(uint64_t key) { if (top < REP_MAX) keys[top] = key; top++; }
void rep_pop(void)          { if (top > 0) top--; }

int rep_is_repeat(uint64_t key, int halfmove)
{
    /* keys[] holds earlier positions, not the current one */
    for (int back = 2; back <= halfmove && back <= top; back += 2) {
        int i = top - back;
        if (i < REP_MAX && keys[i] == key) return 1;
    }
    return 0;
}

int rep_draw_score(int ply) { return (ply & 1) ? CONTEMPT : -CONTEMPT; }
