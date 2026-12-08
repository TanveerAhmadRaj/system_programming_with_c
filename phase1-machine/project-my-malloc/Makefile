CC      = gcc
CFLAGS  = -Wall -Wextra -Werror -g -O0 -Iinclude
SRC     = src/my_malloc.c
HDR     = include/my_malloc.h
TESTS   = test_basic test_free test_merge test_split

all: $(TESTS)

test_%: tests/test_%.c $(SRC) $(HDR)
	$(CC) $(CFLAGS) $< $(SRC) -o $@

test: all
	@for t in $(TESTS); do echo "===== $$t ====="; ./$$t; done

clean:
	rm -f $(TESTS)

.PHONY: all test clean
