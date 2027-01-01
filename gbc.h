#ifndef GBC_H
#define GBC_H

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct rom {
  uint8_t* data;
  char title[16]; // max size of a title is 16 
  uint8_t mono_mode;
  uint8_t sgb_mode;
  uint8_t cart_type;
  uint8_t dest_code;
  uint16_t ROM_size;
  uint16_t RAM_size;
  bool IME;
} rom;

typedef struct cpu_registers {
  uint8_t A; // Accumulator registers  
  uint8_t F; // Flag register 
  uint8_t B; // tempory registers
  uint8_t C; // tempory registers
  uint8_t D; // tempory registers
  uint8_t E; // tempory registers
  uint8_t H; // tempory registers
  uint8_t L; // tempory registers
  uint16_t SP; // Stack pointe
  uint16_t PC; // Program counter
} cpu_registers; 

typedef struct gbc {
  rom* ROM; // pointer to the ROM array
  uint8_t VRAM[2][0x2000]; // video RAM switchable
  uint8_t* ERAM; // external RAM, its size depend on the header parameters
  uint8_t WRAM[8][0x1000]; // work RAM, switchable bank
  uint8_t OAM [0x00A0]; // Object Attribute Memory
  uint8_t IO_registers [0x0080]; // I/0 registers, more details after
  uint8_t HRAM [0x007F]; // High RAM
  uint8_t IE; // Interrupt enable register
  uint16_t ROM_bank;
  uint8_t ERAM_bank;
  uint8_t opcode;
  cpu_registers Cregisters; // CPU registers
  uint16_t clock; // intern clock of the CPU 
  uint8_t TIMA_delay;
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

