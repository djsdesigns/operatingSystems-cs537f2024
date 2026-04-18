/*********************************************************************
 * Title: Homework 2
 * Author: Dillan Smith
 * Created: Oct 1, 2024
 *
 * This code mimics a shell program and implements 3 different commands:
 * 1) cat file <file> <\> output>
 * 2) tail file <\> output>
 * 3) uniq <-c> file <\> output>
 * It will loop asking for user inputed commands until the 'exit' command is
 * given at which point the shell program will close.
 *
 * Can use \> or ">" to denote an output file instead of printing to console
 *
 * To compile: make
 * To run: ./myshell
 *********************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_INPUT_LENGTH 512

int main(void) {
  char command[MAX_INPUT_LENGTH];
  printf("Shell commands are cat, tail, uniq...\nUse command exit to end shell "
         "program.\n");
  // loop asking for user command inputs until 'exit' command is given
  while (strcmp(command, "exit") != 0) {

    // get user command input
    printf("\nmyshell> ");
    scanf("%[^\n]%*c", command);

    pid_t pid = fork();
    if (pid == 0) {
      // child process

      // TEST - print the command read from user input
      // printf("command: %s\n", command);

      // create array of the commands arguments
      int i = 0;
      char *tok = strtok(command, " ");
      char *args[MAX_INPUT_LENGTH];
      while (tok != NULL) {
        args[i++] = tok;
        tok = strtok(NULL, " ");
      }
      args[i] = NULL;

      // TEST - print the args array values
      // for (int j = 0; j < (int)sizeof(args); j++) {
      //   printf("args[%d]: %s\n", j, args[j]);
      // }

      // Use execvp() to run command unless command == exit
      if (strcmp(args[0], "exit") != 0) {
        // Add ./ to front of args[0]
        char c[10] = "./";
        strcat(c, args[0]);
        args[0] = c;

        if (execvp(args[0], args) == -1) {
          fprintf(stderr, "execvp failed");
          exit(1);
        }
      }

      return 0;
    }
    waitpid(pid, NULL, 0); // wait for child to finish
  }
  printf("exiting shell program...\n"); // TEST
  return 0;
}