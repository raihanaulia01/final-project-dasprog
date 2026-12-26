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

static int check_str(const char *str) {
  if (str == NULL) return 1;
  if (strlen(str) == 0) return 1;
  int is_blank = 1;
  while (*str != '\0') {
    if (*str != ' ') {
      is_blank = 0;
    } if (*str == '|') {
      return 1;
    }
    str++;
  }
  return is_blank;
}

static int input_item(int *type, char name[], char desc[], double *price) {
  printf("Kelompok:\n  1. Semen  2. Cat  3. Keramik  4. Sanitasi  5. Elektronik\n");
  printf("Masukkan kelompok menu (1-5): ");
  char type_input[16];
  fgets(type_input, 16, stdin);
  type_input[strcspn(type_input, "\r\n")] = '\0';
  *type = atoi(type_input);
  if (*type < 1 || *type > 5) {
    printf("Masukkan angka 1-5.\n");
    return -1;
  }

  printf("Nama      : ");
  fgets(name, NAME_MAX_LEN, stdin);
  name[strcspn(name, "\r\n")] = '\0';
  if (check_str(name)) {
    printf("Error: Input kosong atau mengandung '|'.\n");
    return -1;
  }
  
  printf("Deskripsi : ");
  fgets(desc, DESC_MAX_LEN, stdin);
  desc[strcspn(desc, "\r\n")] = '\0';
  if (check_str(desc)) {
    printf("Error: Input kosong atau mengandung '|'.\n");
    return -1;
  }

  char price_input[32];
  printf("Harga     : ");
  fgets(price_input, 32, stdin);
  price_input[strcspn(price_input, "\r\n")] = '\0';

  char *eptr;
  errno = 0;
  *price = strtod(price_input, &eptr);
  if (eptr == price_input || *eptr != '\0' || errno == ERANGE || *price < 0) {
    printf("Invalid price %s\n", price_input);
    return -1;
  }
  return 0;
}

static int list_inventory(Inventory *inventory) {
  if (inventory == NULL) return -1;
  int n = inventory->size;
  if (n == 0) {
    printf("Inventory kosong\n");
    return 0;
  }
  for (int t = SEMEN; t <= ELEKTRONIK; t++) {
    printf("\n--- %s ---\n", type_name((ItemType)t));
    for (int i = 0; i < inventory->size; i++) {
      Item *current = inventory_at(inventory, i);
      if (current->type == (ItemType)t) {
        printf("%-3d | %-25s | %-35s | %-6f\n",
               i + 1, current->name, current->description, current->price);
      }
    }
  }
  return 0;
}


int handle_add(Inventory *inventory) {
  printf(CLEAR_SCREEN);
  printf(CURSOR_HOME);
  printf("/// Tambah Menu ///\n");
  int type;
  char name[NAME_MAX_LEN];
  char desc[DESC_MAX_LEN];
  double price;
  if (input_item(&type, name, desc, &price) == -1) {
    return -1;
  }

  if (inventory_add(inventory, (ItemType)type, name, desc, price) == -1) {
    return -1;
  }
  printf("Berhasil tambah data.\n");
  return 0;
}

int handle_update(Inventory *inventory) {
  printf(CLEAR_SCREEN);
  printf(CURSOR_HOME);
  printf("/// Update Menu ///\n");
  list_inventory(inventory);
  printf("\nEnter index to update: ");
  int index = -1;
  
  // TODO this automatically returns to the 
  //      main menu when a character is entered. 
  //      also the same in handle_remove.
  //      check the return value of scanf?
  scanf("%d", &index); 
  getchar(); // consume trailing newline
  index--;
  if (index < 0 || index >= inventory->size) {
    printf("Index %d out of range.\n", index+1);
    return -1;
  }

  Item *item = inventory_at(inventory, index);
  printf("Item to update:\n");
  printf("Kelompok  : %s\nNama      : %s\nDeskripsi : %s\nHarga     : %lf\n\n",
    type_name(item->type), item->name, item->description, item->price
  );

  int type;
  char name[NAME_MAX_LEN];
  char desc[DESC_MAX_LEN];
  double price;
  if (input_item(&type, name, desc, &price) == -1) {
    return -1;
  }
  if (inventory_update(inventory, index, (ItemType)type, name, desc, price) == -1) {
    return -1;
  }
  printf("\nBerhasil ubah data.\n");
  return 0;
}

int handle_remove(Inventory *inventory) {
  printf(CLEAR_SCREEN);
  printf(CURSOR_HOME);
  printf("/// Remove Menu ///\n");
  list_inventory(inventory);

  printf("\nEnter index to remove: ");
  int index = -1;
  scanf("%d", &index);
  getchar();
  index--;
  if (index < 0 || index >= inventory->size) {
    printf("Index %d out of range.\n", index+1);
    return -1;
  }

  Item *item = inventory_at(inventory, index);
  printf("Item to remove:\n");
  printf("Kelompok  : %s\nNama      : %s\nDeskripsi : %s\nHarga     : %lf\n\n",
    type_name(item->type), item->name, item->description, item->price
  );
  char option;
  printf("Yakin hapus? (y/N): ");
  scanf("%c", &option);
  getchar();
  if (option == 'y' || option == 'Y')  {
    if (inventory_remove(inventory, index) == -1) return -1;
    printf("Berhasil hapus.\n");
  } else {
    printf("Cancelled remove.\n");
  }
  return 0;
}

int handle_list(Inventory *inventory) {
  printf(CLEAR_SCREEN);
  printf(CURSOR_HOME);
  printf("/// Daftar Menu ///\n");
  return list_inventory(inventory);
}
