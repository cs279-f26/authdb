CC      ?= cc
CFLAGS  ?= -O2 -g -Wall -Wextra
LDFLAGS ?=
LIBS    ?= -lsqlite3

all: authdb

authdb: src/main.c src/directory.c src/directory.h
	$(CC) $(CFLAGS) -o $@ src/main.c src/directory.c $(LDFLAGS) $(LIBS)

test: authdb
	sh tests/run.sh ./authdb

clean:
	rm -f authdb

.PHONY: all test clean
