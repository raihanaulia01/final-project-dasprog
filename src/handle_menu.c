#include "handle_menu.h"
#include "key_input.h"
#include "terminal_constants.h"
#include <stdio.h>

static const char *menu_items[] = {
  "(T) Tambah Data",
  "(U) Ubah Data",
  "(H) Hapus Data",
  "(L) Tampilkan Data",
  "(K) Keluar"
};

#define MENU_COUNT (int)(sizeof(menu_items) / sizeof(menu_items[0]))

static void draw_menu();
static void draw_row(int index, int is_selected);
static int shortcut_select(int key);
static void set_cursor_to_end();

SelectedMenu get_menu_choice() {
  int selected = ADD;
  draw_menu();
  draw_row(selected, 1);
  while (1) {
    int key = read_key();
    int shortcut = shortcut_select(key);

    if (shortcut != -1) {
      draw_row(selected, 0);
      selected = shortcut;
      draw_row(selected, 1);
      set_cursor_to_end();
      return selected;
    }
    
    if (key == KEY_UP) {
      draw_row(selected, 0);
      selected = (selected + (int)MENU_COUNT - 1) % (int)MENU_COUNT;
      draw_row(selected, 1);
    } else if (key == KEY_DOWN) {
      draw_row(selected, 0);
      selected = (selected + 1) % (int)MENU_COUNT;
      draw_row(selected, 1);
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
  printf("/// Inventory Toko Bangunan ///\n");
  for (int i = 0; i < MENU_COUNT; i++) {
    printf("  %s\n", menu_items[i]);
  }
  fflush(stdout);
}

static void draw_row(int index, int is_selected) {
  printf(CURSOR_POSITION, MENU_FIRST_ROW + index, 1);
  if (is_selected) {
    printf("%s %c%s %s", HIGHLIGHT, MARKER_CHAR, menu_items[index], RESET_STYLE);
  }
  else {
    printf("  %s ", menu_items[index]);
  }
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
