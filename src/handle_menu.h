#ifndef HANDLE_MENU
#define HANDLE_MENU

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

#endif