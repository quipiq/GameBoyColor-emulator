#ifndef GBC_H
#define GBC_H

#include <stdio.h>
#include <stdint.h>

typedef struct rom {
  uint8_t* data;
  char title[16]; // max size of a title is 16 
  uint8_t mono_mode;
  uint8_t sgb_mode;
  uint8_t cart_type;
  uint8_t dest_code;
  uint16_t ROM_size;
  uint16_t RAM_size;
} rom;

typedef struct gbc {
  rom* ROM; // pointer to the ROM array
  uint8_t registers[16]; // CPU registers
  uint8_t memory[0x10]; // Memory of the CPU
} gbc;

// Load the ROM file into the ROM memory of the gbc core
void load_ROM(gbc* core, const char* ROM_file);

//Read the header of the ROM and than grep the configuration values of it 
void load_header(gbc* core);

// Create the core of the gbc emulator 
gbc* create_gbc(const char* ROM_file);

// Kill the core of the emulator 
void kill_gbc(gbc* core);

#endif

