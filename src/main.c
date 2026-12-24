#include <stdio.h>
#include "handle_menu.h"

int main() {
  int choice = get_menu_choice();
  
  printf("%d\n", choice);
  return 0;
}