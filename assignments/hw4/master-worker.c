/*********************************************************************
 * Title: Homework 4
 * Author: Dillan Smith
 * Created: Nov 5, 2024
 *
 * This code creates a simple master/worker thread pool.
 * Takes 4 arguments:
 * -> M number of numbers to produce
 * -> N max size of buffer in which to produced numbers should be stored
 * -> C number of worker threads
 * -> P number of master threads
 * Master threads will produce numbers and add them to a buffer.
 * A master will produce numbers starting at its id, incremented
 * by the number of masters, up to M - 1.
 * Worker threads will consume numbers from buffer when its not empty.
 * All numbers produced/consumed will be printed.
 * Busy waiting was implemented using sleep(1);
 *
 * To compile: make
 * To run: ./master-worker <M> <N> <C> <P>
 *********************************************************************/
#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 1000

int buffer_size;
int num_to_produce;

// TODO: Initialize necessary variables if needed
int num_workers;
int num_masters;
int *buffer;
int buf_cur = 0;   // track current position in buffer
int buf_size = 0;  // track used size of buffer
bool empty = true; // flag for busy waiting

void print_produced(int num, int thread_id) {
  // TODO: Print the number produced and the master thread id
  printf("Produced: %d by master thread %d\n", num, thread_id);
}

void print_consumed(int num, int thread_id) {
  // TODO: Print the number consumed and the worker thread id
  printf("Consumed: %d by worker thread %d\n", num, thread_id);
}

void *master_thread(void *arg) {
  // TODO
  int thread_id = *(int *)arg;

  // busy waiting
  while (!empty) {
    sleep(1);
  }

  empty = false; // change flag

  // add numbers to buffer starting with thread id, incrementing by num_masters
  for (int n = thread_id; n <= num_to_produce - 1; n += num_masters) {
    print_produced(n, thread_id);
    buffer[buf_size] = n;
    buf_size++;
  }

  pthread_exit(NULL);
}

void *worker_thread(void *arg) {
  // TODO
  int thread_id = *(int *)arg;

  // busy waiting
  while (empty) {
    if (buf_cur == num_to_produce) {
      // exit thread if all numbers have been produced & consumed
      pthread_exit(NULL);
    }
    sleep(1);
  }

  empty = true; // change flag

  // print the consumed numbers
  for (int i = buf_cur; i < buf_size; i++) {
    print_consumed(buffer[buf_cur], thread_id);
    buf_cur++;
  }
}

int main(int argc, char *argv[]) {
  if (argc != 5) {
    fprintf(stderr, "Usage: %s <M> <N> <C> <P>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  num_to_produce = atoi(argv[1]);
  buffer_size = atoi(argv[2]);
  num_workers = atoi(argv[3]);
  num_masters = atoi(argv[4]);

  if (buffer_size > MAX_BUFFER_SIZE) {
    fprintf(stderr, "Error: Buffer size exceeds maximum allowed size of %d\n",
            MAX_BUFFER_SIZE);
    exit(EXIT_FAILURE);
  }

  // TODO: Allocate memory for the buffer
  buffer = (int *)malloc(buffer_size * sizeof(int));

  // Pool of master and worker threads
  pthread_t master_threads[num_masters];
  pthread_t worker_threads[num_workers];

  // TODO: Create master threads
  for (int i = 0; i < num_masters; i++) {
    int *id = malloc(sizeof(int));
    *id = i;
    pthread_create(&master_threads[i], NULL, master_thread, id);
  }

  // TODO: Create worker threads
  for (int i = 0; i < num_workers; i++) {
    int *id = malloc(sizeof(int));
    *id = i;
    pthread_create(&worker_threads[i], NULL, worker_thread, id);
  }

  // TODO: Wait for master threads to terminate
  for (int i = 0; i < num_masters; i++) {
    pthread_join(master_threads[i], NULL);
  }

  // TODO: Wait for workers threads to terminate
  for (int i = 0; i < num_workers; i++) {
    pthread_join(worker_threads[i], NULL);
  }

  // TODO: Free the allocated memory
  free(buffer);

  return 0;
}
