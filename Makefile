CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11

all: build/Quest_1 build/Quest_2 build/Quest_3

build/Quest_1: src/state_sort.c
	mkdir -p build
	$(CC) $(CFLAGS) -o $@ $<

build/Quest_2: src/state_search.c
	mkdir -p build
	$(CC) $(CFLAGS) -o $@ $<

build/Quest_3: src/clear_state.c
	mkdir -p build
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -rf build

.PHONY: all clean