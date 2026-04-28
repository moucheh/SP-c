#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

void mytouch(char* path) {
  if (!path || strlen(path) <= 0) {
    printf("No file name provided\n");
    fflush(stdout);
    return;
  }

  int fd = open(path, O_RDONLY | O_CREAT, 0666);

  if (fd < 0) {
    perror("Unable to open file");
  }

  read(fd, NULL, 1);

  close(fd);
}

