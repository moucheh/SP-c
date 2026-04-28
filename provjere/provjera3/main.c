#include <asm-generic/ioctls.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/fcntl.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

#include "constants.h"
#include "helpers.h"

int main(int argc, char* argv[]) {
  struct termios term;

  get_term(&term);

  struct termios oldTerm = term;

  setup_term(&term);

  const char* action = right;

  char input;
  int write_amout = 3;

  struct winsize ws;
  int row, col;

  get_term_size(&ws, &oldTerm);

  fprintf(stdout, "\033[2J\033[%d;%dH", ws.ws_row / 2, 3);
  fflush(stdout);

  int n = 0;

  while (1) {
    fprintf(stdout, "\033[6n");
    fflush(stdout);
    fscanf(stdin, "\033[%d;%dR", &row, &col);
    n = read(STDIN_FILENO, &input, 1);

    handle_action(input, &write_amout, &action, &oldTerm);

    if (n < 0) {
      perror("read");
      return_old_term(&oldTerm);
      exit(1);
    }

    if (row <= 2 || row >= ws.ws_row || col <= 2 || col >= ws.ws_col) {
      game_over(&ws, &oldTerm);
    }

    if (action != right) {
      if (write(STDOUT_FILENO, action, write_amout) != write_amout) {
        perror("write");
        return_old_term(&oldTerm);
        exit(1);
      }
    }

    if (write(STDOUT_FILENO, "o", 1) != 1) {
      perror("write");
      return_old_term(&oldTerm);
      exit(1);
    }
  }

  return_old_term(&oldTerm);
  return 0;
}
