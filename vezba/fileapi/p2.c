#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main() {
  int fileDesc;
  char buffer[25];
  size_t bytesRead;

  fileDesc = open("file1.txt", O_RDONLY | O_CREAT);

  if (fileDesc == -1 && (errno == EEXIST)) {
    printf("%s\n", strerror(errno));
    printf("Error: Could not open file. File exists\n");
    return 1;
  }
  size_t n = 0;
  printf("%d\n", fileDesc);
  printf("File contents:\n");
  while ((bytesRead = read(fileDesc, buffer + n, sizeof(buffer) - 1)) > 0) {
    buffer[bytesRead] = '\0';  // Null-terminate the buffer

    printf("%s", buffer);
    n += bytesRead;
  }
  printf("%s\n", strerror(errno));

  close(fileDesc);

  return 0;
}
