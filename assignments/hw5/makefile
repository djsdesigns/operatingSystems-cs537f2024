CC = gcc
CFLAGS = -Wall -Wextra -std=c99

all: out

out: main.o search.o
	$(CC) $(CFLAGS) -o out main.o search.o -lpthread

main.o: main.c
	$(CC) $(CFLAGS) -c main.c -o main.o

search.o: search.c
	$(CC) $(CFLAGS) -c search.c -o search.o

clean:
	rm -f out *.o
	rm -f results_no_lock.txt
