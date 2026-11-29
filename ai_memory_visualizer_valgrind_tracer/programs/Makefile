
CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=gnu89 -O0
PROGRAMS = valgrind_cases crash_demo

.PHONY: all clean

all: $(PROGRAMS)

valgrind_cases: valgrind_cases.c
	$(CC) $(CFLAGS) $< -o $@

crash_demo: crash_demo.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(PROGRAMS)
