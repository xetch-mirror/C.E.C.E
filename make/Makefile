CC     ?= cc
CFLAGS ?= -O2 -Wall -Wextra
SRC     = engine/board.c engine/extras.c engine/search.c eval/eval.c eval/material.c loader/uci.c loader/main.c

cece: $(SRC) include/cece.h
	$(CC) $(CFLAGS) -Iinclude -o cece $(SRC)

clean:
	rm -f cece