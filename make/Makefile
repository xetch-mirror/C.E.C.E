ROOT := $(abspath $(dir $(lastword $(MAKEFILE_LIST)))/..)

CC      ?= cc
CFLAGS  ?= -O2 -Wall -Wextra
CPPFLAGS += -I$(ROOT)/include
SOURCES  := $(addprefix $(ROOT)/,engine/board.c engine/extras.c engine/search.c engine/material.c eval/eval.c loader/uci.c main/main.c)
HEADERS  := $(wildcard $(ROOT)/include/*.h $(ROOT)/engine/*.h $(ROOT)/eval/*.h $(ROOT)/loader/*.h)
TARGET   := $(ROOT)/cece

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ $(SOURCES)

clean:
	rm -f $(TARGET)