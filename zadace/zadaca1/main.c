#include <stdio.h>
#include <string.h>
#include <unistd.h>

void mycat(char*);
void mytouch(char*);
void myls(char*);
void print_help();

int main(int argc, char* argv[]) {
  char input[100];
  while (1) {
    write(STDOUT_FILENO, "> ", 2);
    int len = read(STDIN_FILENO, input, 100);

    if (len <= 0) {
      perror("Failed to read from stdin!");
      continue;
    }

    input[len - 1] = 0;

    char* command = strtok(input, " ");

    char* argument = strtok(NULL, "");

    if (strcmp(command, "mycat") == 0) {
      mycat(argument);
    } else if (strcmp(command, "myecho") == 0) {
      if (argument)
        write(STDOUT_FILENO, argument, strlen(argument));
      write(STDOUT_FILENO, "\n", 1);
    } else if (strcmp(command, "mytouch") == 0) {
      mytouch(argument);
    } else if (strcmp(command, "myls") == 0) {
      myls(argument);
    } else if (strcmp(command, "exit") == 0) {
      return 0;
    } else if (strcmp(command, "help") == 0) {
      print_help();
    } else {
      printf("Invalid option!\n");
    }
  }
  return 0;
}

void print_help() {
  printf(
      "Commands:\n"
      "mycat path       -- opens provied path and writes contents to stdout\n"
      "myecho string    -- writes the string to stdout\n"
      "mytouch filename -- creates file if it doesn't exist, else modifies "
      "access time\n"
      "myls [path]      -- lists all inodes inside current directory or "
      "directory at path\n"
      "exit             -- quits gracefully\n"
  );
}

