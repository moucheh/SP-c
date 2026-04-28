#include <stdio.h>
#include <sys/stat.h>

int main() {
  const char* filename = "file1.txt";
  struct stat fileStat;

  // Check file permissions
  if (stat(filename, &fileStat) < 0) {
    perror("stat");
    return 1;
  }

  printf("File Permissions: \n");
  printf("Read: %s\n", (fileStat.st_mode & S_IRUSR) ? "Yes" : "No");
  printf("Write: %s\n", (fileStat.st_mode & S_IWUSR) ? "Yes" : "No");
  printf("Execute: %s\n", (fileStat.st_mode & S_IXUSR) ? "Yes" : "No");

  // Set new permissions
  if (chmod(filename, S_IRUSR | S_IWUSR) < 0) {
    perror("chmod");
    return 1;
  }

  printf("Permissions changed to Read and Write.\n");
  return 0;
}
