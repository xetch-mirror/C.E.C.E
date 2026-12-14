/* UCI loader: the part a chess app talks to. */
#include "cece.h"
#include "book.h"
#include "rep.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static int multipv = 1, stop_seen;
static char game[16384];      /* moves played from startpos */
static int from_start = 1;    /* 0 after a FEN or a bad move */

static void handle_cmd(const char *l) {
    if (!strncmp(l, "stop", 4)) stop_seen = 1;
    else if (!strncmp(l, "quit", 4)) exit(0);
    else if (!strncmp(l, "isready", 7)) puts("readyok");
}

void uci_wait_stop(void) {
    stop_seen = 0;
    while (!stop_seen) {
        char l[256];
        if (!fgets(l, sizeof l, stdin)) exit(0);
        handle_cmd(l);
    }
}

static long num(void) {
    char *t = strtok(0, " \t\r\n");
    return t ? atol(t) : 0;
}

static void cmd_go(const Pos *p, char *a) {
    Limits lim;
    memset(&lim, 0, sizeof lim);
    lim.multipv = multipv;
    for (char *t = strtok(a, " \t\r\n"); t; t = strtok(0, " \t\r\n")) {
        if (!strcmp(t, "depth")) lim.depth = (int)num();
        else if (!strcmp(t, "movetime")) lim.movetime = num();
        else if (!strcmp(t, "wtime")) lim.wtime = num();
        else if (!strcmp(t, "btime")) lim.btime = num();
        else if (!strcmp(t, "winc")) lim.winc = num();
        else if (!strcmp(t, "binc")) lim.binc = num();
        else if (!strcmp(t, "movestogo")) lim.movestogo = (int)num();
        else if (!strcmp(t, "nodes")) lim.nodes = num();
        else if (!strcmp(t, "infinite")) lim.infinite = 1;
    }
    /* book move, except when analysing */
    char bm[6];
    if (from_start && !lim.infinite && multipv == 1 && book_probe(game, bm)) {
        printf("bestmove %s\n", bm);
        fflush(stdout);
        return;
    }
    search_root(p, &lim);
}

static void cmd_position(Pos *p, char *s) {
    char *m = strstr(s, " moves");
    if (m) { *m = 0; m += 6; }
    from_start = 0;
    game[0] = 0;
    rep_clear();
    if (!strncmp(s, "startpos", 8)) { set_fen(p, START); from_start = 1; }
    else if (!strncmp(s, "fen ", 4)) set_fen(p, s + 4);
    if (m) {
        size_t n = 0;
        for (char *t = strtok(m, " "); t; t = strtok(0, " ")) {
            int mv = parse_move(p, t);
            if (!mv) { from_start = 0; break; }
            rep_push(p);          /* position before the move */
            make(p, mv);
            if (n < sizeof game)
                n += snprintf(game + n, sizeof game - n, "%s%s", n ? " " : "", t);
        }
    }
}

void uci_loop(void) {
    static char line[16384];
    Pos pos;
    setvbuf(stdout, NULL, _IOLBF, 4096);
    srand((unsigned)time(NULL));
    set_fen(&pos, START);

    while (fgets(line, sizeof line, stdin)) {
        line[strcspn(line, "\r\n")] = 0;
        if (!strcmp(line, "uci")) {
            puts("id name CECE 1.0 (Java)");
            puts("id author CECE");
            puts("option name MultiPV type spin default 1 min 1 max 16");
            puts("uciok");
        } else if (!strcmp(line, "isready")) puts("readyok");
        else if (!strcmp(line, "ucinewgame")) {
            set_fen(&pos, START);
            from_start = 1;
            game[0] = 0;
            rep_clear();
        }
        else if (!strncmp(line, "position ", 9)) cmd_position(&pos, line + 9);
        else if (!strncmp(line, "go", 2)) cmd_go(&pos, line + 2);
        else if (!strncmp(line, "setoption", 9)) {
            char *v = strstr(line, "MultiPV");
            if (v && (v = strstr(v, "value"))) {
                multipv = atoi(v + 5);
                if (multipv < 1) multipv = 1;
                if (multipv > MAXPV) multipv = MAXPV;
            }
        } else if (!strcmp(line, "eval")) {
            int e = eval(&pos);
            printf("static eval: %d cp (White's point of view)\n", pos.side ? -e : e);
        } else if (!strcmp(line, "material")) material_print(&pos);
        else if (!strncmp(line, "perft ", 6)) {
            long t0 = now_ms();
            unsigned long long r = perft(&pos, atoi(line + 6));
            printf("perft %llu  (%ld ms)\n", r, now_ms() - t0);
        } else if (!strcmp(line, "quit")) break;
    }
}
