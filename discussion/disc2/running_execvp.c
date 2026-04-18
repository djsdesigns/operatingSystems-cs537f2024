#include <stdio.h>
#include <unistd.h>

int main() {
  // char *args[] = "./helloWorldexe", NULL
  char *args[] = {"uniq", "tail_example.txt", "-c", NULL};
  execvp(args[0], args); // allows you to run commands in your c code
  return 0;
}

/*
 * gcc running_execvp.c
 * ./a.out
 */