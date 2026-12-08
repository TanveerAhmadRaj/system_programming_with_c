CC      = gcc
CFLAGS  = -Wall -Wextra -Werror -g -O0 -Iinclude
SRC     = src/my_malloc.c
HDR     = include/my_malloc.h

all: test_basic test_free

test_basic: tests/test_basic.c $(SRC) $(HDR)
	$(CC) $(CFLAGS) tests/test_basic.c $(SRC) -o test_basic

test_free: tests/test_free.c $(SRC) $(HDR)
	$(CC) $(CFLAGS) tests/test_free.c $(SRC) -o test_free

test: all
	./test_basic
	@echo "-----"
	./test_free

clean:
	rm -f test_basic test_free

.PHONY: all test clean
