#ifndef HANDLE_INVENTORY
#define HANDLE_INVENTORY
#include "inventory.h"

int handle_add(Inventory *inventory);
int handle_update(Inventory *inventory);
int handle_remove(Inventory *inventory);
int list_inventory(Inventory *inventory);

#endif