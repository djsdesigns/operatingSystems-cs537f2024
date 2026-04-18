/*********************************************************************
 * Title: Homework 2
 * Author: Dillan Smith
 * Created: Oct 1, 2024
 *
 * Displays the last part of a file, showing up to the last 5 lines.
 * If the file has fewer than 5 lines, it displays all lines.
 *
 * Valid arguments: (can swap \> for ">")
 * tail file
 * tail file \> out
 *
 * To compile: make
 * To run: ./myshell
 *********************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_LINE_COUNT 100

/*
 * Function used to open files
 * inputs:
 * char *file - the name of the file being opened,
 * char *mode - is the mode in which the file should be opened (e.g. 'r', 'w')
 * outputs: fp - pointer to the file that was opened
 */
FILE *open_file(char *file, char *mode) {
  FILE *fp = fopen(file, mode);
  if (fp == NULL) {
    // error
    fprintf(stderr, "cannot open file '%s'\n", file);
    exit(1);
  }
  return fp;
}

int main(int argc, char **argv) {
  if (argc == 2) {
    // input only

    FILE *fp = open_file(argv[1], "r");

    // create array of lines from the file and count them
    char *lines[MAX_LINE_COUNT];
    int line_cnt = 0;
    char buffer[MAX_LINE_LENGTH];
    while (fgets(buffer, MAX_LINE_LENGTH, fp) != NULL) {
      lines[line_cnt] = malloc(MAX_LINE_LENGTH);
      strcpy(lines[line_cnt], buffer);
      line_cnt++;

      if (line_cnt > MAX_LINE_COUNT) {
        // error
        fprintf(stderr, "Too many lines\n");
        exit(1);
      }
    }
    fclose(fp);

    // Display last 5 lines or all if file has fewer than 5 lines
    int start = (line_cnt > 5) ? line_cnt - 5 : 0;
    for (int i = start; i < line_cnt; i++) {
      printf("%s", lines[i]);
      free(lines[i]);
    }
    printf("\n");
  } else if (argc == 4) {
    // input and output: tail in \> out
    // check that \> or ">" was used
    if (strcmp(argv[2], "\\>") == 0 || strcmp(argv[2], "\">\"") == 0) {
      FILE *fp = open_file(argv[1], "r");
      FILE *fpout = open_file(argv[3], "w");

      char *lines[MAX_LINE_COUNT];
      int line_cnt = 0;
      char buffer[MAX_LINE_LENGTH];
      while (fgets(buffer, MAX_LINE_LENGTH, fp) != NULL) {
        lines[line_cnt] = malloc(MAX_LINE_LENGTH);
        strcpy(lines[line_cnt], buffer);
        line_cnt++;

        if (line_cnt > MAX_LINE_COUNT) {
          // error
          fprintf(stderr, "Too many lines\n");
          exit(1);
        }
      }
      fclose(fp);

      // Write to output, last 5 lines or all if fewer than 5 lines
      int start = (line_cnt > 5) ? line_cnt - 5 : 0;
      for (int i = start; i < line_cnt; i++) {
        fputs(lines[i], fpout);
        free(lines[i]);
      }
      printf("\n");
    } else {
      fprintf(stderr, "ERROR - expected: tail file \\> out\n");
      exit(1);
    }
  } else {
    // invadid argument count
    fprintf(stderr, "Expected: tail input.txt <\\> output.txt>\n");
    exit(1);
  }

  return 0;
}