/*********************************************************************
 * Title: Homework 5
 * Author: Dillan Smith
 * Created: Nov 14, 2024
 *
 * This code creates a multi-thread file search.
 *
 * void runSearch(int argc, char *argv[])
 * parses arguments given and creates scanner threads equal to
 * the number of files passed as well on one reporter thread.
 *
 * void *scanFile(void *arg)
 * gets the thread id passed to it which is used for getting/storing
 * the correct file_names and counts. It then reads the file and
 * increments a count variable every time the pattern is found in the
 * files text. Finally the count is stored in a global array and the
 * reporter thread is signaled to print the results.
 *
 * void *report()
 * waits for the scanner threads to scan a file and produce a count.
 * Once it receives a signal it then prints out the result for that
 * specific thread.
 *
 * To compile: make
 * To run: ./out <pattern> -f <file> <file> <file> <file> <file>
 *********************************************************************/
#include "utils.h"
#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_LINE_LENGTH 1024

// GLOBAL VARIABLES
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t print = PTHREAD_COND_INITIALIZER;
pthread_cond_t scan = PTHREAD_COND_INITIALIZER;
bool search = false;

int buffer_size;
char *pattern;
char **file_names;
int *counts;

int print_id;
int searched = 0;

void runSearch(int argc, char *argv[]) {
  // TEST: print argv
  //   for (int i = 0; i < argc; i++) {
  //     printf("argv[%d]: %s\n", i, argv[i]);
  //   }

  // TODO: init counts buffer of size (argc - 3)
  buffer_size = argc - 3;
  counts = (int *)malloc(buffer_size * sizeof(int));

  // TODO: parse argv and get pattern + files
  // Store pattern in global variable
  pattern = argv[1];
  //   printf("Pattern: %s\n", pattern); // TEST

  // Store file names in global array
  file_names = (char **)malloc(buffer_size * sizeof(char *));
  for (int i = 0; i < buffer_size; i++) {
    file_names[i] = argv[i + 3];
    // printf("file_names[%d]: %s\n", i, file_names[i]); // TEST
  }

  // TODO: initialize threads
  pthread_t reporter;
  pthread_t scanner_threads[buffer_size];

  // TODO: create reporter thread (master)
  pthread_create(&reporter, NULL, report, NULL);

  // TODO: create a scanner thread for each file
  for (int i = 0; i < buffer_size; i++) {
    // create thread and pass file/thread number
    int *id = malloc(sizeof(int));
    *id = i;
    pthread_create(&scanner_threads[i], NULL, scanFile, id);
  }

  // TODO: wait for threads to terminate

  pthread_join(reporter, NULL);

  for (int i = 0; i < buffer_size; i++) {
    pthread_join(scanner_threads[i], NULL);
  }
}

void *scanFile(void *arg) {
  // TODO: search file for the pattern using strstr
  pthread_mutex_lock(&mutex);

  if (!search)
    pthread_cond_wait(&scan, &mutex);

  int id = *(int *)arg;
  print_id = id;
  // printf("in thread %d\n", id); // TEST

  int count = 0;
  char line[MAX_LINE_LENGTH];
  FILE *fp = fopen(file_names[id], "r");
  if (fp == NULL) {
    // error
    fprintf(stderr, "cannot open file '%s'\n", file_names[id]);
    exit(1);
  }

  while (fgets(line, sizeof(line), fp) != NULL) {
    char *find = line;
    while ((find = strstr(find, pattern)) != NULL) {
      count++;
      find++; // Move find pointer to next char in line
    }
  }

  fclose(fp);

  // store count
  counts[id] = count;
  searched++;
  search = false;

  // signal reporter that count completed
  pthread_cond_signal(&print);
  pthread_mutex_unlock(&mutex);
  pthread_exit(NULL);
}

void *report() {
  // TODO: output counts collected
  // monitor shared buffer, waiting for new entries to be added
  // immediately retrieve counts as soon as available
  // print: Pattern __ found __ times in file __
  pthread_mutex_lock(&mutex);
  while (searched < buffer_size) {
    search = true;
    pthread_cond_signal(&scan);
    pthread_cond_wait(&print, &mutex);
    // printf("In report before wait\n"); // TEST
    printf("Pattern %s found %d times in file %s\n", pattern, counts[print_id],
           file_names[print_id]);
  }
  pthread_mutex_unlock(&mutex);
  pthread_exit(NULL);
}
