#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
int main() {
  int file_desc = open("dup.txt", O_WRONLY | O_APPEND | O_CREAT);

  if (file_desc < 0)
    printf("Error opening the file\n");
  int copy_desc = dup(file_desc);

  write(copy_desc, "This will be output to the file named dup.txt\n", 46);

  write(file_desc, "This will also be output to the file named dup.txt\n", 51);

  printf("file_desc %d\n", file_desc);
  printf("copy_desc %d\n", copy_desc);
  int duplicate = dup(1);
  dup2(file_desc, STDOUT_FILENO);
  printf("This will be printed in the file dup.txt too\n");

  dup2(duplicate, 1);
  close(duplicate);
  return 0;
}

