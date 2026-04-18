CC = gcc
CFLAGS = -Wall -Wextra

all: rr_scheduler

rr_scheduler: rr_scheduler.o
	$(CC) $(CFLAGS) -o rr_scheduler rr_scheduler.o

#compile
rr_scheduler.o: rr_scheduler.c
	$(CC) $(CFLAGS) -c rr_scheduler.c

clean:
	rm -f rr_scheduler *.o