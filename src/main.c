#include <stdio.h>
#include "inventory.h"
#include "storage.h"
#include "handle_menu.h"
#include "handle_inventory.h"
#include "key_input.h"

#define DATA_PATH "./data/data.txt"

int main() {
  Inventory inventory;
  if (init_inventory(&inventory) == -1) {
    printf("Error initializing inventory.\n");
    return 1;
  }
  if (storage_load(DATA_PATH, &inventory) == -1) {
    printf("Error loading data at %s\n", DATA_PATH);
    free_inventory(&inventory);
    return 1;
  }
  
  while (1) {
    init_terminal();
    int choice = get_menu_choice();
    reset_terminal();
    printf("\n");
    switch (choice) {
      case ADD:         handle_add(&inventory); break;
      case UPDATE:      handle_update(&inventory); break;    
      case DELETE_ITEM: handle_remove(&inventory); break;
      case LIST:        handle_list(&inventory); break;
      case EXIT:        free_inventory(&inventory); return 0;
    }

    if (storage_save(DATA_PATH, &inventory) == -1) {
      printf("Error saving data to %s\n", DATA_PATH);
      free_inventory(&inventory);
      reset_terminal();
      return 1;
    }
    printf("\n\nPress Enter to continue...");
    getchar();
  }
}
