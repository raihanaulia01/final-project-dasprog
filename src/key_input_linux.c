#include "key_input.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

void init_terminal() {
  struct termios term;
  tcgetattr(STDIN_FILENO, &term);
  term.c_lflag &= ~(ICANON | ECHO); // Disable canonical mode and echo
  tcsetattr(STDIN_FILENO, TCSANOW, &term);
}

void reset_terminal() {
  struct termios term;
  tcgetattr(STDIN_FILENO, &term);
  term.c_lflag |= (ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &term);
}

int read_key() {
  char c;
  if (read(STDIN_FILENO, &c, 1) != 1)
    return 0;

  if (c == '\n' || c == '\r')
    return KEY_ENTER;

  if (c != '\033')
    return c; // for normal keys

  char sequence[2];

  if (read(STDIN_FILENO, &sequence[0], 1) != 1 ||
      read(STDIN_FILENO, &sequence[1], 1) != 1)
    return KEY_ESC;

  if (sequence[0] == '[' && sequence[1] == 'A')
    return KEY_UP;
  if (sequence[0] == '[' && sequence[1] == 'B')
    return KEY_DOWN;

  return KEY_ESC;
}
