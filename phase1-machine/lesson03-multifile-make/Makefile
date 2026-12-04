CC     = gcc
CFLAGS = -Wall -Wextra -Werror -g -O0

calc: main.o mathutils.o
	$(CC) $(CFLAGS) main.o mathutils.o -o calc

main.o: main.c mathutils.h
	$(CC) $(CFLAGS) -c main.c

mathutils.o: mathutils.c mathutils.h
	$(CC) $(CFLAGS) -c mathutils.c

clean:
	rm -f calc *.o

.PHONY: clean
