#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

int main(int argc, char* argv[]) {
  if (argc != 2) {
    perror("No file specified");
    exit(1);
  }

  const char* path = argv[1];

  struct stat s;

  stat(path, &s);

  int fd = open(path, O_RDONLY);

  if (fd < 0) {
    fprintf(stderr, "cat: %s : No such file\n", path);
    exit(1);
  }

  char* bytes = (char*)malloc(s.st_size);

  if (read(fd, bytes, s.st_size)) {
    printf("%s\n", bytes);
  } else {
    perror("Failed to read file");
    exit(1);
  }

  free(bytes);
  close(fd);
  return 0;
}
