CC = gcc
CFLAGS = -Wall -Wextra -std=c99

editor: main.c
	$(CC) $(CFLAGS) -o editor main.c

clean:
	rm -f editor

.PHONY: clean
