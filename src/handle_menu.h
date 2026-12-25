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
  "(T) Tambah Data",
  "(U) Ubah Data",
  "(H) Hapus Data",
  "(L) Tampilkan Data",
  "(K) Keluar"
};

#define MENU_COUNT (sizeof(menu_items) / sizeof(menu_items[0]))
#define MENU_FIRST_ROW 2
#define MARKER_CHAR '>'

SelectedMenu get_menu_choice();

#endif