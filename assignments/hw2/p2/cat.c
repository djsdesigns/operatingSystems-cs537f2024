/*********************************************************************
 * Title: Homework 2
 * Author: Dillan Smith
 * Created: Oct 1, 2024
 *
 * Displays contents of a file or combines files and displays it.
 * Limitited to max of two files.
 *
 * Valid arguments: (can swap \> for ">")
 * cat file
 * cat file file
 * cat file \> out
 * cat file file \> out
 *
 * To compile: make
 * To run: ./myshell
 *********************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    // one file
    FILE *f = open_file(argv[1], "r");
    // display contents of file...
    char c;
    while ((c = fgetc(f)) != EOF) {
      printf("%c", c);
    }
    printf("\n");
  } else if (argc == 3) {
    // two files
    FILE *f1 = open_file(argv[1], "r");
    FILE *f2 = open_file(argv[2], "r");

    // print the files to console...
    char c;
    while ((c = fgetc(f1)) != EOF) {
      printf("%c", c);
    }
    fclose(f1);

    printf("\n"); // add new line before next file

    while ((c = fgetc(f2)) != EOF) {
      printf("%c", c);
    }
    fclose(f2);
    printf("\n");
  } else if (argc == 4) {
    // one file + output file
    // check that \> or ">" was used
    if (strcmp(argv[2], "\\>") == 0 || strcmp(argv[2], "\">\"") == 0) {
      FILE *f = open_file(argv[1], "r");
      FILE *fout = open_file(argv[3], "w");

      char c;
      while ((c = fgetc(f)) != EOF) {
        fputc(c, fout);
      }
      fclose(f);
      printf("\n");
    } else {
      fprintf(stderr, "ERROR - expected: cat file \\> out\n");
      exit(1);
    }
  } else if (argc == 5) {
    // two files + output file
    // check that \> or ">" was used
    if (strcmp(argv[3], "\\>") == 0 || strcmp(argv[3], "\">\"") == 0) {
      FILE *f1 = open_file(argv[1], "r");
      FILE *f2 = open_file(argv[2], "r");

      FILE *fout = open_file(argv[4], "w");

      // combine files into fout...
      char c;
      while ((c = fgetc(f1)) != EOF) {
        fputc(c, fout);
      }
      fclose(f1);

      fputs("\n", fout); // add new line before next file

      while ((c = fgetc(f2)) != EOF) {
        fputc(c, fout);
      }
      fclose(f2);
      fclose(fout);

      // TEST: display fout to console too...
      // f3 = open_file(argv[4], "r");
      // while ((c = fgetc(f3)) != EOF) {
      //   printf("%c", c);
      // }
      // fclose(f3);
      printf("\n");
    } else {
      fprintf(stderr, "ERROR - expected: cat file file \\> out\n");
      exit(1);
    }
  } else {
    // error: invalid argument count
    fprintf(stderr, "invalid argument count\n");
    exit(1);
  }
  return 0;
}