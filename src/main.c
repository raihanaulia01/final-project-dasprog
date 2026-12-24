#include <stdio.h>
#include "handle_menu.h"

int main() {
  int choice = get_menu_choice();
  // printf("%d\n", choice);
  // TODO actual flow of the program
  switch (choice) {
    case ADD:         printf("%d\n", ADD);break;
    case UPDATE:      printf("%d\n", UPDATE);break;    
    case DELETE_ITEM: printf("%d\n", DELETE_ITEM);break;
    case LIST:        printf("%d\n", LIST);break;
    case EXIT:        printf("%d\n", EXIT);break;
  }
  return 0;
}
