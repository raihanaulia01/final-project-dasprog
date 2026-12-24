#include "key_input.h"
#include <conio.h>

int read_key(void) {
  int c = _getch();

  // check special key prefix
  if (c == 0 || c == 224) {
    switch (_getch()) {
    case 72:
      return KEY_UP;
    case 80:
      return KEY_DOWN;
    default:
      return 0;
    }
  }

  if (c == '\r' || c == '\n')
    return KEY_ENTER;
  if (c == 27)
    return KEY_ESC;

  return c;
}

// unused because windows doesn't need it
void init_terminal() {}
void reset_terminal() {}