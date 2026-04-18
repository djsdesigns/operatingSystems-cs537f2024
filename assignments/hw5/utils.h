#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FILES 5

int printUsage();
void runSearch(int argc, char *argv[]);
void *scanFile(void *arg);
void *report();
