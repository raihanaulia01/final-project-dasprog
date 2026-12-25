#ifndef TERMINAL_CONSTANTS_H
#define TERMINAL_CONSTANTS_H

#define CLEAR_SCREEN    "\033[2J"
#define CURSOR_HOME     "\033[H"
#define CURSOR_POSITION "\033[%d;%dH"
#define CLEAR_LINE      "\033[2K"
#define HIGHLIGHT       "\033[7m"
#define BOLD            "\033[1m"
#define RESET_STYLE     "\033[0m"
#define HIDE_CURSOR     "\033[?25l"
#define SHOW_CURSOR     "\033[?25h"

#endif