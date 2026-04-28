#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

#include "constants.h"

void return_old_term(struct termios* term) {
  if (tcsetattr(STDIN_FILENO, 0, term) < 0) {
    perror("tcsetattr");
    exit(1);
  }
}

void game_over(struct winsize* ws, struct termios* term) {
  fprintf(
      stdout,
      "\033[2J\033[%d;%dHGAME OVER\n",
      ws->ws_row / 2,
      ws->ws_col / 2 - 5
  );
  fflush(stdout);
  return_old_term(term);
  exit(0);
}

void get_term(struct termios* term) {
  if (tcgetattr(STDIN_FILENO, term) < 0) {
    perror("tcgetattr");
    exit(1);
  }
}

void setup_term(struct termios* term) {
  term->c_lflag &= ~(ISIG | ICANON | ECHO);
  term->c_cc[VMIN] = 0;
  term->c_cc[VTIME] = 10;

  if (tcsetattr(STDIN_FILENO, 0, term) < 0) {
    perror("tcsetattr");
    exit(1);
  }
}

void get_term_size(struct winsize* ws, struct termios* term) {
  if (ioctl(STDOUT_FILENO, TIOCGWINSZ, ws) < 0) {
    perror("ioctl");
    return_old_term(term);
    exit(1);
  }
}

void handle_action(
    char input, int* write_amout, const char** action, struct termios* term
) {
  switch (input) {
    case 'w':
    case 'k':
      *action = up;
      *write_amout = 6;
      break;
    case 'h':
    case 'a':
      *action = left;
      *write_amout = 4;
      break;
    case 's':
    case 'j':
      *action = down;
      *write_amout = 6;
      break;
    case 'd':
    case 'l':
      *action = right;
      *write_amout = 3;
      break;
    case 'q':
      return_old_term(term);
  }
}
