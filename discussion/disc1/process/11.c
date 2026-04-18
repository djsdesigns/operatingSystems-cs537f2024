#include <stdio.h>
#include <unistd.h>
// #include <sys/types.h> --> if getting error from pid_t not being recognized

int main() {
    int x = 10;  
    pid_t pid = fork();  

    if (pid == 0) { 
        // TODO: Modify the value of x to something other than 10
        x = 20;

        printf("Child: x = %d\n", x);

    } else {
       
        printf("Parent: x = %d\n", x);   // Observe that the parent prints the original value of x. Why is that? 
    }

    return 0;
}
