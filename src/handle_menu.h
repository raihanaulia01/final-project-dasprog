#ifndef HANDLE_MENU
#define HANDLE_MENU

#include <stdio.h>

#define CLEAR_SCREEN    "\033[2J"
#define CURSOR_HOME     "\033[H"
#define CURSOR_POSITION "\033[%d;%dH"
#define CLEAR_LINE      "\033[2K"
#define HIGHLIGHT       "\033[7m"
#define BOLD            "\033[1m"
#define RESET_STYLE     "\033[0m"
#define HIDE_CURSOR     "\033[?25l"
#define SHOW_CURSOR     "\033[?25h"

typedef enum {
  ADD,
  UPDATE,
  DELETE_ITEM,
  LIST,
  EXIT
} SelectedMenu;

static const char *menu_items[] = {
  "(T)ambah Data",
  "(U)bah Data",
  "(H)apus Data",
  "Tampi(l)kan Data",
  "(K)eluar"
};

#define MENU_COUNT (sizeof(menu_items) / sizeof(menu_items[0]))
#define MENU_FIRST_ROW 3
#define MARKER_CHAR '>'

SelectedMenu get_menu_choice();
static void draw_menu();
static void draw_marker(int row, char marker);
static int shortcut_select(int key);

#endif