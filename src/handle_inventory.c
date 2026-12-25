#include "handle_inventory.h"
#include "inventory.h"
#include "terminal_constants.h"
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>

static char *type_name(ItemType item_type) {
  switch(item_type) {
    case SEMEN: return "SEMEN";
    case CAT: return "CAT";
    case KERAMIK: return "KERAMIK";
    case SANITASI: return "SANITASI";
    case ELEKTRONIK : return "ELEKTRONIK";
  }
  return "unknown";
}

int handle_add(Inventory *inventory) {
  printf(CLEAR_SCREEN);
  printf(CURSOR_HOME);
  printf("/// Tambah Menu ///\n");
  printf("Kelompok:\n  1. Semen  2. Cat  3. Keramik  4. Sanitasi  5. Elektronik\n");
  printf("Masukkan tipe menu (1-5): ");
  char type_input[16];
  fgets(type_input, 16, stdin);
  type_input[strcspn(type_input, "\r\n")] = '\0';
  int type = atoi(type_input);
  if (type < 1 || type > 5) {
    printf("Masukkan angka 1-5.\n");
    return -1;
  }

  printf("Nama      : ");
  char name[NAME_MAX_LEN];
  fgets(name, NAME_MAX_LEN, stdin);
  name[strcspn(name, "\r\n")] = '\0';
  
  printf("Deskripsi : ");
  char desc[DESC_MAX_LEN];
  fgets(desc, DESC_MAX_LEN, stdin);
  desc[strcspn(desc, "\r\n")] = '\0';

  char price_input[32];
  printf("Harga     : ");
  fgets(price_input, 32, stdin);
  price_input[strcspn(price_input, "\r\n")] = '\0';

  char *eptr;
  errno = 0;
  double price = strtod(price_input, &eptr);
  if (*eptr != '\0' || errno == ERANGE || price < 0) {
    printf("Invalid price %s\n", price_input);
    return -1;
  }

  if (inventory_add(inventory, (ItemType)type, name, desc, price) == -1) {
    return -1;
  }
  return 0;
}

int handle_update(Inventory *inventory) {

}

int handle_remove(Inventory *inventory) {

}

int list_inventory(Inventory *inventory) {
  if (inventory == NULL) return -1;
  printf(CLEAR_SCREEN);
  printf(CURSOR_HOME);
  int n = inventory->size;
  printf("/// Daftar Menu ///\n");
  if (n == 0) {
    printf("Inventory kosong\n");
    return 0;
  }
  for (int i = 0; i < n; i++) {
    Item *current = inventory_at(inventory, i);
    printf("%-3d | %-10s | %-25s | %-35s | %-6f\n", 
            i+1, type_name(current->type), current->name, 
            current->description, current->price
    );
  }
}
