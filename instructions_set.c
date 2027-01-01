#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include "gbc.h"
#include "tools.h"
#include "colors.h"


////////////// Functions /////////////

// procces the CPU instruction and returns the T-cycle use by this instruction
uint8_t instruction_process(gbc* core){
  switch ((core->opcode)>>6){
    case 0b00 : 
      printf("00\n");
      break;
    case 0b01:
      printf("01\n");
      break;
    case 0b10:
      printf("10\n");
      break;
    case 0b11:
      printf("11\n");
      break;
    default:
      printf("Unknow\n");
      break;
  };
    
}
