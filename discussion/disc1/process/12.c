#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>


int main() {
    pid_t pidOrZero1 = fork();
    if (pidOrZero1 == 0) {
        // printf("Hello 1!\n");  // print the PID of the process, beside PID you can also print "child 1" or "child 2"
        printf("child 1: %d\n", pidOrZero1);
        return 0;
    }

    pid_t pidOrZero2 = fork();
    if (pidOrZero2 == 0) {
        //printf("Hi 2!\n"); // print the PID of the process, beside PID you can also print "child 1" or "child 2" 
        printf("child 2: %d\n", pidOrZero2);
        return 0;
    }

    waitpid(pidOrZero1, NULL, 0);
    //printf("Goodbye 1\n"); // print the PID of the process, beside PID you can also print "parent"
    printf("Parent Goodbye 1: %d\n", pidOrZero1);
    waitpid(pidOrZero2, NULL, 0); 
    //printf("Goodbye 2\n"); // print the PID of the process, beside PID you can also print "parent"
    printf("Parent Goodbye 2: %d\n", pidOrZero2);
    return 0;
}
// Finally remove all waitpid and see how the program runs
/*
How the program forks
---par---o---par---o---par--->
         ---x      ---x
         child1    child2
childs exit on return 0;
*/
