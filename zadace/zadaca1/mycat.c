#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

void mycat(char* path) {
  if (!path || strlen(path) <= 0) {
    printf("Empty path provided\n");
    fflush(stdout);
    return;
  }

  int fd = open(path, O_RDONLY);

  if (fd < 0) {
    perror("Unable to open file");
    return;
  }

  struct stat fileStat;

  int res = stat(path, &fileStat);

  if (res < 0) {
    perror("Failed to read file stat!");
    close(fd);
    return;
  }

  char* contents = (char*)malloc(fileStat.st_size);

  int n;
  if ((n = read(fd, contents, fileStat.st_size)) < 0) {
    perror("Failed to read file contents!");
    close(fd);
    free(contents);
    return;
  }

  if ((n = write(STDOUT_FILENO, contents, fileStat.st_size)) < 0) {
    perror("Failed to write to stdout!");
    close(fd);
    free(contents);
    return;
  }

  close(fd);
  free(contents);
}
