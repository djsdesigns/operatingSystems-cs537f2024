#include "TinyFS.h"

void usage(char *prog){
    fprintf(stderr, "usage: %s <disk image file>\n", prog);
    exit(1);
}

int main(int argc, char *argv[]){
    if (argc != 2) {
	    usage(argv[0]);
    }
    char *path = argv[1];

    // Write more testcases to test your implementation. One is done for you
    FS_Boot(path);

    // Graduate students must write testcases for seek function and FS_Sync as described in the handout
    //FS_Sync();
    return 0;
}
