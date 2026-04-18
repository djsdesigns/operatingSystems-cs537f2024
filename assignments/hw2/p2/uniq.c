/*********************************************************************
 * Title: Homework 2
 * Author: Dillan Smith
 * Created: Oct 1, 2024
 *
 * Removes duplicate lines from a file and displays them. When used
 * with the '-c' option, it also shows the count of occurences for
 * each line.
 *
 * Valid arguments: (can swap \> for ">")
 * uniq file
 * uniq -c file
 * uniq file \> out
 * uniq -c file \> out
 *
 * To compile: make
 * To run: ./myshell
 *********************************************************************/
#include <stdbool.h>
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

  FILE *fp;
  if (argc == 2 || argc == 4) {
    fp = open_file(argv[1], "r");
  } else if (argc == 3 || argc == 5) {
    fp = open_file(argv[2], "r");
  }

  char cur[MAX_LINE_LENGTH]; // current line being read

  int occur[MAX_LINE_COUNT];  // array holding counts of line occurances
  char *prev[MAX_LINE_COUNT]; // array holding uniq lines

  int cnt = 0;

  while (fgets(cur, MAX_LINE_LENGTH, fp) != NULL) {
    // use bool value to toggle whether line is unique or not
    bool unique = true; // 1 == true / 0 == false

    // compare cur line to array of uniq lines
    // if line already exist set unique to false,
    // increment its occur cnt,
    // and break out of loop
    for (int i = 0; i < cnt; i++) {
      if (strcmp(cur, prev[i]) == 0) {
        unique = false;
        occur[i]++;
        break;
      }
    }
    // if cur line is unique, add it to array of uniq lines 'prev'
    if (unique == 1) {
      prev[cnt] = malloc(MAX_LINE_LENGTH);
      strcpy(prev[cnt], cur);
      occur[cnt] = 1;
      cnt++;
    }
  }
  fclose(fp);

  if (argc == 2) {
    // print to console
    for (int i = 0; i < cnt; i++) {
      printf("%s", prev[i]); // just uniq lines
    }
  } else if (argc == 3 && strcmp(argv[1], "-c") == 0) {
    for (int i = 0; i < cnt; i++) {
      printf("%d %s", occur[i], prev[i]); // uniq line + occurance cnt
    }
  } else if (argc == 4) {
    // write to output file
    FILE *fpout = open_file(argv[3], "w");
    // check that \> or ">" was used
    if (strcmp(argv[2], "\\>") == 0 || strcmp(argv[2], "\">\"") == 0) {
      for (int i = 0; i < cnt; i++) {
        fputs(prev[i], fpout); // just uniq lines
      }
    } else {
      fprintf(stderr, "ERROR - expected: uniq file \\> out\n");
      exit(1);
    }

  } else if (argc == 5 && strcmp(argv[1], "-c") == 0) {
    FILE *fpout = open_file(argv[4], "w");
    // check that \> or ">" was used
    if (strcmp(argv[3], "\\>") == 0 || strcmp(argv[3], "\">\"") == 0) {
      for (int i = 0; i < cnt; i++) {
        fprintf(fpout, "%d %s", occur[i], prev[i]); // uniq line + occurance cnt
      }
    } else {
      fprintf(stderr, "ERROR - expected: uniq -c file \\> out\n\n");
      exit(1);
    }

  } else {
    fprintf(stderr, "invalid arguments\n");
    exit(1);
  }
  printf("\n");

  return 0;
}
