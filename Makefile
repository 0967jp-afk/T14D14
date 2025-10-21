CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
TARGET = build/Quest_1
SOURCE = src/state_sort.c

all: $(TARGET)

$(TARGET): $(SOURCE)
	mkdir -p build
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -rf build

.PHONY: all clean