#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include "gbc.h"
#include "tools.h"
#include "colors.h"
#include "instructions_set.h"
#include "memory.h"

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

void cycle(gbc* core){
  clock_update(core);
  core->opcode = read_ROM(core, core->Cregisters.PC);
  core->Cregisters.PC += 1;
  printf("instruction :" MAGENTA_VIBRANT " %02x\n" RESET, core->opcode);
  instruction_process(core);
}

int main() {
  gbc* core = create_gbc("cgb-acid2.gbc"); 
  load_header(core);
  /*for(int i = 0; i<6; i++){
    cycle(core);
  };*/
  read_memory(core, 0x1C67);
  
  kill_gbc(core);
  return 0;
} 
