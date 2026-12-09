CC      = gcc
CFLAGS  = -Wall -Wextra -Werror -g -O0 -Iinclude
SRC     = $(wildcard src/*.c)
HDR     = $(wildcard include/*.h)

myshell: $(SRC) $(HDR)
	$(CC) $(CFLAGS) $(SRC) -o myshell

run: myshell
	./myshell

clean:
	rm -f myshell

.PHONY: run clean
