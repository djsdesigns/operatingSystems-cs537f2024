#include "TinyFS.h"
#include "TinyDisk.h"

// TODO
// Define any constants you need here

// Define a structure for inode which contains filename, size and an integer
// array of size 5 that contains the inode indices [act as direct pointers]
struct inode {
  char *filename;
  int size;
  int arr[5];
};

// Define a structure for openfile which contains inode index, and the file
// pointer [after read write, file pointer might change]
struct openfile {
  int inode;
  FILE *fp;
};

// Now create inode table: an array: each member is an inode structure you just
// defined [figure out what would be the size of this]

// Now create openfile table: an array: each member is an openfile structure you
// just defined [figure out what would be the size of this]

int FS_Boot(char *path) {
  printf("FS_Boot %s\n", path);

  if (Disk_Init() == -1) {
    printf("Disk_Init() failed\n");
    return E_DISK_ERROR;
  }

  // TODO: do all of the other stuff needed...

  return 0;
}

int File_Create(char *file) {
  // TODO
  return 0;
}

int File_Open(char *file) {
  // TODO
  return 0;
}

int File_Read(int fd, void *buffer, int size) {
  // TODO
  return 0;
}

int File_Write(int fd, void *buffer, int size) {
  // TODO
  return 0;
}

int File_Close(int fd) {
  // TODO
  return 0;
}

int File_Delete(char *file) {
  // TODO
  return 0;
}

// Only graduate students implements the following
/* int FS_Sync(){
    // TODO
    return 0;
}

int File_Seek(int fd, int offset){
    // TODO
    return 0;
}
*/