#ifndef GBC_H
#define GBC_H

#include <stdio.h>
#include <stdint.h>

typedef struct gbc {
  char* ROM_path; // path to the ROM file
  uint8_t* ROM; // pointer to the ROM array
  uint32_t ROM_size; // size of the ROM 
  uint8_t registers[16]; // CPU registers
  uint8_t memory[0x10]; // Memory of the CPU
} gbc;

#endif

