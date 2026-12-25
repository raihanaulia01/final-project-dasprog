#ifndef STORAGE_H
#define STORAGE_H
#include "inventory.h"

// make sure buffer size is higher than 
// NAME_MAX_LEN + DESC_MAX_LEN in inventory.h
#define LINE_BUFFER_SIZE 512 
#define LINE_DELIMITER '|'
#define LINE_DELIMITER_STR "|"

int storage_load(char path[], Inventory *inventory);
int storage_save(char path[], Inventory *inventory);

#endif