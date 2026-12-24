#include "inventory.h"
#include <stdlib.h>
#include <string.h>

static int update_capacity(Inventory *inventory, int new_capacity);

int init_inventory(Inventory *inventory) {
  if (inventory == NULL) return -1;

  inventory->capacity = 4;
  inventory->size = 0;
  inventory->items = malloc(inventory->capacity * sizeof(Item));

  if (inventory->items == NULL) {
    inventory->capacity = 0;
    return -1;
  }

  return 0;
}

void free_inventory(Inventory *inventory) {
  if (inventory == NULL) return;
  free(inventory->items);
  inventory->items = NULL;
  inventory->size = 0;
  inventory->capacity = 0;
}

int inventory_add(Inventory *inventory, ItemType item_type, char name[], char desc[], double price) {
  if (inventory == NULL) return -1;
  if (inventory->size == inventory->capacity) {
    int new_capacity = inventory->capacity * 2;
    if (update_capacity(inventory, new_capacity) == -1) return -1;
  }

  Item *item = &inventory->items[inventory->size];
  item->type = item_type;
  strcpy(item->name, name);
  strcpy(item->description, desc);
  item->price = price;
  
  inventory->size++;
  return 0;
}

int inventory_update(Inventory *inventory, int index, ItemType item_type, char name[], char desc[], double price) {
  if (inventory == NULL || index < 0 || index >= inventory->size) return -1;
  Item *item = &inventory->items[index];
  item->type = item_type;
  strcpy(item->name, name);
  strcpy(item->description, desc);
  item->price = price;

  return 0;
}

int inventory_remove(Inventory *inventory, int index) {
  if (inventory == NULL || index < 0 || index >= inventory->size) return -1;
  for (int i = index; i < inventory->size-1; i++) {
    inventory->items[i] = inventory->items[i+1];
  }
  inventory->size--;
  return 0;
}

Item *inventory_at(Inventory *inventory, int index) {
  if (inventory == NULL || index < 0 || index > inventory->size-1) return NULL;
  return &inventory->items[index];
}

int inventory_size(Inventory *inventory) {
  if (inventory == NULL) return -1;
  return inventory->size;
}

static int update_capacity(Inventory *inventory, int new_capacity) {
  if (inventory == NULL) return -1;

  Item *new_items = realloc(inventory->items, new_capacity*sizeof(Item));
  if (new_items == NULL) return -1;

  inventory->items = new_items;
  inventory->capacity = new_capacity;
  return 0;
}
