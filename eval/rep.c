#include <stdint.h>
#include "rep.h"

#define REP_MAX 2048
static uint64_t keys[REP_MAX];
static int top;

static uint64_t mix(uint64_t h, int v)
{
    return (h ^ (uint64_t)(unsigned)v) * 1099511628211ULL;
}

static uint64_t pos_key(const Pos *p)
{
    uint64_t h = 14695981039346656037ULL;
    for (int s = 0; s < 128; s++)
        if (!(s & 0x88)) h = mix(h, p->b[s]);
    h = mix(mix(h, p->side), p->castle);

    /* en passant only matters if a pawn could actually take */
    if (p->ep > 0 && !(p->ep & 0x88)) {
        static const int d[4] = { -17, -15, 15, 17 };
        int pawn = PAWN | (p->side << 3);
        for (int i = 0; i < 4; i++) {
            int s = p->ep + d[i];
            if (s >= 0 && !(s & 0x88) && p->b[s] == pawn) return mix(h, p->ep);
        }
    }
    return h;
}

void rep_clear(void) { top = 0; }
void rep_pop(void)   { if (top > 0) top--; }

void rep_push(const Pos *p)
{
    if (top < REP_MAX) keys[top] = pos_key(p);
    top++;
}

int rep_is_repeat(const Pos *p)
{
    uint64_t key = pos_key(p);
    /* same side to move = every 2nd ply, back to the last capture/pawn move */
    for (int back = 2; back <= p->half && back <= top; back += 2) {
        int i = top - back;
        if (i < REP_MAX && keys[i] == key) return 1;
    }
    return 0;
}

int rep_draw_score(int ply) { return (ply & 1) ? CONTEMPT : -CONTEMPT; }
