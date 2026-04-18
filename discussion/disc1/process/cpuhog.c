#include <stdio.h>
#include <unistd.h>

/* First run the following command to see all processes sorted by allocated cpu time
top -o cpu 

Then run this code in multiple terminals at the same time and observe the output of top to see how cpu time keep decreasing as number of processes increase. Cpu tries to share time to multiple process.
*/
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <character>\n", argv[0]);
        return 1;
    }

    char ch = argv[1][0];
    while (1) {
        printf("%c\n", ch);
        usleep(10000);
        for (volatile int i = 0; i < 1000000; i++);
    }

    return 0;
}
