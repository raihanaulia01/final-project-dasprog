#ifndef HANDLE_MENU
#define HANDLE_MENU

typedef enum {
  ADD,
  UPDATE,
  DELETE_ITEM,
  LIST,
  EXIT
} SelectedMenu;

#define MENU_FIRST_ROW 2
#define MARKER_CHAR '>'

SelectedMenu get_menu_choice();

#endif