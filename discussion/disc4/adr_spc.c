// Address Space example code
#include <stdio.h>
#include <stdlib.h>

const int size = 5;

int main() {
  int x = 3;

  int *ptr = malloc(size * sizeof(int));
  if (ptr == NULL) {
    printf("Memory allocation failed!\n");
    return 1;
  }

  printf("location of global variable : %p\n", &size);

  printf("location of code : %p\n", main);

  printf("location of heap: %p\n", ptr);

  printf("location of stack: %p\n", &x);

  free(ptr);

  return 0;
}