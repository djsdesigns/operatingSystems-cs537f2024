/*********************************************************************
 * Title: Homework 1
 * Author: Dillan Smith
 * Created: Sept 15, 2024
 *
 * This code reverses the line order of a given input.txt file and either
 * prints the result to the console or, if given, an output.txt file.
 *
 * To compile: gcc rcat.c -Wall -Wextra -o rcat
 * To run: ./rcat input.txt <output.txt>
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
 * char *mode - is the mode in which the file should be opened (e.g. 'r', 'w',
 * ...) outputs: fp - pointer to the file that was opened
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

/*
 * Function to count number of lines in a file
 * input: FILE *file - pointer to file whose lines need to be counted
 * output: lines - integer value storing the counted number of lines
 */
int line_counter(FILE *file) {
  int lines = 0;
  char buffer[MAX_LINE_LENGTH];
  while (fgets(buffer, MAX_LINE_LENGTH, file) != NULL) {

    lines++;

    if (lines > MAX_LINE_COUNT) {
      // error
      fprintf(stderr, "Too many lines\n");
      exit(1);
    }
  }
  return lines;
}

/*
 * Function to reverse the line order of the input file and print it to the
 * output. Will first read the input txt file lines into an array and then use
 * that array to print the lines in reverse order to the output location
 * input:
 * FILE *input - the pointer to input txt file whose lines will be revered
 * FILE *output - the pointer to where the reversed lines will be printed
 * output:
 * NONE, its a void function
 */
void print_lines_reversed(FILE *input, FILE *output) {
  int line_cnt = line_counter(input);
  rewind(input); // reset pointer to start of file

  // Array to hold lines read from input txt
  char *line_arr[line_cnt];

  // read lines into array
  for (int i = 0; i < line_cnt; i++) {
    line_arr[i] = malloc(MAX_LINE_LENGTH); // allocate memory
    fgets(line_arr[i], MAX_LINE_LENGTH, input);
  }
  fclose(input);

  // write lines to output in reverse order
  for (int i = line_cnt - 1; i >= 0; i--) {
    if (i == line_cnt - 1) {
      // adding "\n" to first line only so original format stays the same
      fprintf(output, "%s\n", line_arr[i]);
    } else {
      fprintf(output, "%s", line_arr[i]);
    }
    free(line_arr[i]); // free memory
  }
}

/*
 * Main function, checks inputs are valid then runs functions to print the
 * reverse of input.txt to the output
 * inputs:
 * int argc - number of arguments passed when program was run
 * char **argv - array of pointers, pointing to the passed arguments
 * outputs:
 * int - 0 if successful 1 if unsuccessful
 */
int main(int argc, char **argv) {
  // printf("Main: START\n=========================\n");
  if ((argc) == 2) {
    // input file only
    FILE *input = open_file(argv[1], "r");

    // print reversed line order to console
    print_lines_reversed(input, stdout);

  } else if ((argc) == 3) {
    // input & output files
    FILE *input = open_file(argv[1], "r");
    FILE *output = open_file(argv[2], "w");

    // printf("%s %s\n", argv[1], argv[2]); // TEST
    // if (input == output) {
    if (strcmp(argv[1], argv[2]) == 0) {
      // error
      fprintf(stderr, "Input and output file must differ\n");
      exit(1);
    }

    // print reversed line order to output file
    print_lines_reversed(input, output);

  } else {
    // error: invalid argument count
    fprintf(stderr, "expected: rcat input <output>\n");
    exit(1);
  }
  // printf("=========================\nMain: END\n");
  return 0;
}