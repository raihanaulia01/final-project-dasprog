#include "storage.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>

int storage_load(char path[], Inventory *inventory) {
  errno = 0;
  FILE *fptr;
  fptr = fopen(path, "r"); 
  if (fptr == NULL) {
    return errno == ENOENT ? 0 : -1;
  }
  char line[LINE_BUFFER_SIZE];
  int i = 0;
  while (fgets(line, LINE_BUFFER_SIZE, fptr) != NULL) {
    i++;
    line[strcspn(line, "\r\n")] = '\0';
    char *data[5];
    int count = 0;
    for (char *token = strtok(line, LINE_DELIMITER_STR);
        token != NULL && count < 5;
        token = strtok(NULL, LINE_DELIMITER_STR)) {
        data[count++] = token;
    }

    if (count != 4) {
      printf("Error loading inventory: invalid data length in menu\n");
      printf("  at line %d\n", i);
      fclose(fptr);
      return -1;
    }

    int item_type = atoi(data[0]); // TODO this is unsafe, change to strtol? (maybe)
    if (item_type < 1 || item_type > 5) {
      printf("Data type '%d' is out of range 1-5.\n", item_type);
      fclose(fptr);
      return -1;
    }
    
    char *eptr;
    errno = 0;
    double price = strtod(data[3], &eptr);
    if (*eptr != '\0' || errno == ERANGE || price < 0) {
      printf("Invalid price %s\n", data[3]);
      fclose(fptr);
      return -1;
    }

    if (inventory_add(inventory, (ItemType)item_type, data[1], data[2], price) == -1) {
      printf("Failed to add item\n");
      fclose(fptr);
      return -1;
    }
  }
  fclose(fptr);
  return 0;
}

int storage_save(char path[], Inventory *inventory) {
  if (inventory == NULL) return -1;
  FILE *fptr;
  fptr = fopen(path, "w");
  if (fptr == NULL) return -1;
  int inv_size = inventory_size(inventory);
  
  for (int i = 0; i < inv_size; i++) {
    char line[LINE_BUFFER_SIZE];
    Item *item = inventory_at(inventory, i);

    snprintf(line, sizeof(line), "%d%c%s%c%s%c%f\n", 
             (int)item->type, LINE_DELIMITER, 
             item->name, LINE_DELIMITER, 
             item->description, LINE_DELIMITER, 
             item->price
    );
    fputs(line, fptr);
  }
  fclose(fptr);
  return 0;
}