/*
// My attempt at discussion prompt
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int *argc, char *argv[]) {
   // char *args[] = {"uniq", filename, NULL};
   // execvp(args[0], args);
  pid_t pid = fork();
  char *args[] = {"uniq", argv[1], NULL};
  execvp(args[0], args);
}
*/
