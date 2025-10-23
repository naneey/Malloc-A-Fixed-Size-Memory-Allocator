CC = gcc
CFLAGS = -Wall -g

all: lib main

mymalloc.o: mymalloc.c mymalloc.h
	$(CC) $(CFLAGS) -c mymalloc.c

main.o: main.c mymalloc.h
	$(CC) $(CFLAGS) -c main.c

lib: mymalloc.o
	ar rcs libmymalloc.a mymalloc.o

main: main.o lib
	$(CC) $(CFLAGS) -o main main.o -L. -lmymalloc

clean:
	rm -f *.o *.a main
