#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "tools.h"

#define RESET "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define GRAS "\033[1m"

// print values of an array from the start address to the end address (excluded)
void show_array(uint8_t* tab, const uint32_t start_address, const uint32_t end_address) { // show the memory value from the start address to the end one
  if (end_address<start_address){
    printf(RED "Address are not available" RESET "\n");
  }
  for (int i = start_address; i < end_address; i ++) {
    printf("%02x ",tab[i]);
  };
  printf("\n");
}
