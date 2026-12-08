CC      = gcc
CFLAGS  = -Wall -Wextra -Werror -g -O0 -Iinclude

test_basic: tests/test_basic.c src/my_malloc.c include/my_malloc.h
	$(CC) $(CFLAGS) tests/test_basic.c src/my_malloc.c -o test_basic

test: test_basic
	./test_basic

clean:
	rm -f test_basic

.PHONY: test clean
