#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "tools.h"
#include "colors.h"

// print values of an array from the start address to the end address (excluded)
void show_array(uint8_t* tab, const uint32_t start_address, const uint32_t end_address) { // show the memory value from the start address to the end one
  if (end_address<start_address){
    printf(CRIMSON "Address are not available" RESET "\n");
  }
  for (uint32_t i = start_address; i < end_address; i ++) {
    printf("%02x ",tab[i]);
  };
  printf("\n");
}
