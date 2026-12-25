#ifndef INVENTORY_H
#define INVENTORY_H
typedef enum { SEMEN=1, CAT, KERAMIK, SANITASI, ELEKTRONIK } ItemType;

#define NAME_MAX_LEN 128
#define DESC_MAX_LEN 256
typedef struct {
  ItemType type;
  char name[NAME_MAX_LEN];
  char description[DESC_MAX_LEN];
  double price;
} Item;

typedef struct {
  Item *items;
  int size;
  int capacity;
} Inventory;

int init_inventory(Inventory *inventory);
void free_inventory(Inventory *inventory);

int inventory_add(Inventory *inventory, ItemType item_type, char name[],
                  char desc[], double price);
int inventory_update(Inventory *inventory, int index, ItemType item_type,
                     char name[], char desc[], double price);
int inventory_remove(Inventory *inventory, int index);

Item *inventory_at(Inventory *inventory, int index);
int inventory_size(Inventory *inventory);

#endif