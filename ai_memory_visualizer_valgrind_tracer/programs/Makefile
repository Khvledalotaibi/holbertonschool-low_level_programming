
CC = gcc
CFLAGS = -Wall -Wextra -Werror -pedantic -std=gnu89
TARGETS = lifetime_alias recursion

.PHONY: all clean

all: $(TARGETS)

lifetime_alias: lifetime_alias.c
	$(CC) $(CFLAGS) $< -o $@

recursion: recursion.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(TARGETS)
