#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include "gbc.h"
#include "tools.h"
#include "colors.h"

////////////// Definitions /////////////

#define width 160
#define heigth 144
#define ROM_bank_00 0x0000 // ROM bank 00 from cartbridge, fixed bank 
#define ROM_bank_01 0x4000 // ROM bank 01 from cartbridge, switchable bank via a mapper
#define VRAM 0x8000 // video RAM switchable
#define ERAM 0xA000 // external RAM
#define WRAM0 0xC000 // work RAM
#define WRAMX 0xD000 // work RAM, switchable bank
#define ECRAM 0xE000 // echo RAM, its uses is prohibited
#define OAM 0xFE00 // Object Attribute Memory
#define not_usable  0xFEA0 // not usable memory
#define IO_registers 0xFF00 // I/0 registers, more details after
#define HRAM 0xFF80 // High RAM
#define IE 0xFFFF // Interrupt enable register


////////////// Functions /////////////

// Read the ROM file at the address
// It returns an uint8_t corresponding to the read values
uint8_t read_ROM(gbc* core,  const uint32_t address) {
  return core->ROM->data[address];
}


int main() {
  gbc* core = create_gbc("cgb-acid2.gbc"); 
  load_header(core);
  kill_gbc(core);
  return 0;
} 
