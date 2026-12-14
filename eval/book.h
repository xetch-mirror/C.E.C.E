#ifndef BOOK_H
#define BOOK_H
/* moves: UCI moves from startpos, space separated ("" at move 1).
   Writes the book reply to out and returns 1, or returns 0 if out of book. */
int book_probe(const char *moves, char out[6]);
#endif
