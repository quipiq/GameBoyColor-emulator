#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include "gbc.h"
#include "tools.h"
#include "colors.h"
#include "memory.h"

// Return the CPU register associated with a number from 0 to 7
uint8_t* get_r(gbc* core, uint8_t r){
  switch(r){
    case 0 : 
      return &(core->Cregisters.B);
      break;
    case 1 : 
      return &(core->Cregisters.C);
      break;
    case 2 : 
      return &(core->Cregisters.D);
      break;
    case 3 : 
      return &(core->Cregisters.E);
      break;
    case 4 : 
      return &(core->Cregisters.H);
      break;
    case 5 : 
      return &(core->Cregisters.L);
      break;
    case 6 : 
      // A changer en mémoire[(HL)]
      return &(core->Cregisters.B);
      break;
    case 7 : 
      return &(core->Cregisters.A);
      break;
    default:
      return NULL;
      break;
  }
}

// Set the register pointer at the value "value"
void set_r(uint8_t value, uint8_t* reg){
  *reg = value;
}

// Read the memory at the address given by following the official GBC memory mapping
uint8_t read_memory(gbc *core, uint16_t address){
  if (address<0x4000){
    return core->ROM->data[address];
  } else if (address<0x8000){
    uint32_t ad = (0x4000*core->ROM_bank) + address-0x4000; // true address in ROM data, bank of size 0x4000
    return core->ROM->data[ad];
  } else if (address<0xA000){
    uint32_t ad = address-0x8000; // true address in the VRAM bank
    uint8_t VRAM_bank = core->IO_registers[0x4F];
    return core->VRAM[VRAM_bank][ad];
  } else if (address<0xC000){
    uint32_t ad = (0x2000*core->ERAM_bank) + address-0xA000; // true address in external RAM data, bank of size 0x2000
    return core->ROM->data[ad];
  } else if (address<0xD000){
    uint32_t ad = address-0xC000; // true address in the WRAM bank 0
    return core->WRAM[0][ad];
  } else if (address<0xE000){
    uint32_t ad = address-0xD000; // true address in the WRAM bank n
    uint8_t WRAM_bank = core->IO_registers[0x70];
    return core->WRAM[WRAM_bank][ad];
  } else if (address<0xFE00){
    uint32_t ad = address - 0xD000; // true address in the echo RAM, and so in the WRAM bank 0
    return core->WRAM[0][ad];
  } else if (address<0xFEA0){
    uint32_t ad = address-0xFE00; // true address in the object attibute memory
    return core->OAM[ad];
  } else if (address<0xFF80){
    uint32_t ad = address-0xFF00; // true address in the IO registers
    return core->IO_registers[ad];
  } else if (address<0xFFFF){
    uint32_t ad = address-0xFF80; // true address in the high RAM
    return core->HRAM[ad];
  } else if (address==0xFFFF){
    return core->IE;
  } else {
    printf(CRIMSON "Invalid address\n" RESET);
    return 0x00;
  };
}

// wrtie data at the address given, considering that the address is available in written mode
void write_memory(gbc* core, uint16_t address, uint8_t data){ 
  if (address<0xA000){
    uint32_t ad = address-0x8000; // true address in the VRAM bank
    uint8_t VRAM_bank = core->IO_registers[0x4F];
    core->VRAM[VRAM_bank][ad] = data;
  } else if (address<0xC000){
    uint32_t ad = (0x2000*core->ERAM_bank) + address-0xA000; // true address in external RAM data, bank of size 0x2000
    core->ROM->data[ad] = data;
  } else if (address<0xD000){
    uint32_t ad = address-0xC000; // true address in the WRAM bank 0
    core->WRAM[0][ad] = data;
  } else if (address<0xE000){
    uint32_t ad = address-0xD000; // true address in the WRAM bank n
    uint8_t WRAM_bank = core->IO_registers[0x70];
    core->WRAM[WRAM_bank][ad] = data;
  } else if (address<0xFE00){
    uint32_t ad = address - 0xD000; // true address in the echo RAM, and so in the WRAM bank 0
    core->WRAM[0][ad] = data;
  } else if (address<0xFEA0){
    uint32_t ad = address-0xFE00; // true address in the object attibute memory
    core->OAM[ad] = data;
  } else if (address<0xFF80){
    uint32_t ad = address-0xFF00; // true address in the IO registers
    // Make functions associate to set up value at IO registers
  } else if (address<0xFFFF){
    uint32_t ad = address-0xFF80; // true address in the high RAM
    core->HRAM[ad] = data;
  } else if (address==0xFFFF){
    core->IE = data;
  } else {
    printf(CRIMSON "Invalid address\n" RESET);
  };
}

// Update the intern CPU's clock and registers associate to it
void clock_update(gbc* core){
  core->clock ++;
  core->IO_registers[0x04] = (core->clock >> 8) & 0b11111111; 
}









