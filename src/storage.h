#ifndef STORAGE_H
#define STORAGE_H
#include "inventory.h"

#define LINE_BUFFER_SIZE 512
#define LINE_DELIMITER ','

int storage_load(char path[], Inventory *inventory);
int storage_save(char path[], Inventory *inventory);

#endif