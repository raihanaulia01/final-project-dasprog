#ifndef KEY_INPUT_H
#define KEY_INPUT_H

enum {
  KEY_UP = 1001,
  KEY_DOWN,
  KEY_ENTER,
  KEY_ESC
};

int read_key();
void init_terminal();
void reset_terminal();

#endif