#include "handle_menu.h"
#include "key_input.h"
#include "terminal_constants.h"
#include <stdio.h>

static void draw_menu();
static void draw_marker(int row, char marker);
static int shortcut_select(int key);
static void set_cursor_to_end();

SelectedMenu get_menu_choice() {
  int selected = ADD;
  draw_menu();
  draw_marker(MENU_FIRST_ROW+selected, MARKER_CHAR);
  while (1) {
    int key = read_key();
    int shortcut = shortcut_select(key);
    if (shortcut == EXIT) {
      set_cursor_to_end();
      return EXIT;
    }

    if (shortcut != -1) {
      draw_marker(MENU_FIRST_ROW + selected, ' ');
      selected = shortcut;
      draw_marker(MENU_FIRST_ROW + selected, MARKER_CHAR);
      set_cursor_to_end();
      return selected;
    }
    
    if (key == KEY_UP) {
      draw_marker(MENU_FIRST_ROW + selected, ' ');
      selected = (selected + (int)MENU_COUNT - 1) % (int)MENU_COUNT;
      draw_marker(MENU_FIRST_ROW + selected, MARKER_CHAR);
    } else if (key == KEY_DOWN) {
      draw_marker(MENU_FIRST_ROW + selected, ' ');
      selected = (selected + 1) % (int)MENU_COUNT;
      draw_marker(MENU_FIRST_ROW + selected, MARKER_CHAR);
    } else if (key == KEY_ENTER) {
      set_cursor_to_end();
      return selected;
    }
  }
}

static void set_cursor_to_end() {
  printf(CURSOR_POSITION, MENU_FIRST_ROW + (int)MENU_COUNT, 1);
  fflush(stdout);
}

static void draw_menu() {
  printf(CLEAR_SCREEN);
  printf(CURSOR_HOME);
  printf("\nInventory Toko Bangunan\n");
  for (int i = 0; i < MENU_COUNT; i++) {
    printf("  %s\n", menu_items[i]);
  }
  fflush(stdout);
}

// TODO add highlighting
static void draw_marker(int row, char marker) {
  printf(CURSOR_POSITION, row, 2);
  printf("%c", marker);
  fflush(stdout);
}

static int shortcut_select(int key) {
  if (key >= 'A' && key <= 'Z')
    key += 32;
  switch (key) {
    case 't': return ADD;
    case 'u': return UPDATE;
    case 'h': return DELETE_ITEM;
    case 'l': return LIST;
    case 'k': return EXIT;
    default: return -1;
  }
}
