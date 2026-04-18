CC = gcc
CFLAGS = -Wall -Wextra

all: master-worker

master-worker: master-worker.o
	$(CC) $(CFLAGS) -o master-worker master-worker.o

#compile
master-worker.o: master-worker.c
	$(CC) $(CFLAGS) -c master-worker.c

clean:
	rm -f master-worker *.o