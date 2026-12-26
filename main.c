#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "gbc.h"
#include "tools.h"

////////////// Definitions /////////////

#define RESET "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define GRAS "\033[1m"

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

// Find the ROM size and put it on the core->ROM_size value
void size_ROM(gbc* core) {
  
  FILE *flux = fopen(core->ROM_path, "rb"); // rb for binary file 
  
  if (!flux) { // when the flux failed
    printf(RED "Impossible to open the ROM : %s" RESET "\n", core->ROM_path);
  } else { // when the flux is open 
    // find the size of the ROM
    fseek(flux, 0, SEEK_END);
    core->ROM_size = ftell(flux);
    printf(GREEN "Success to read the size of the ROM : %s" RESET  "\n", core->ROM_path);
  };
  fclose(flux);
   
}

// Read the ROM file from the start address to the end address (excluded), if their are the same we read from the start address to the end of the file
// It returns an array of uint8_t corresponding to the read values
uint8_t* read_ROM(gbc* core,  const uint32_t start_address, const uint32_t end_address) {
  
  if (start_address>end_address) { // View if the address are available
    printf(RED "Address selected are not availabe" RESET "\n");
    return NULL;
  };
    
  FILE* flux = fopen(core->ROM_path, "rb"); // rb for binary file 
  
  if (!flux) { // when the flux failed
    printf(RED "Impossible to open the ROM : %s" RESET "\n", core->ROM_path);
    return NULL;
  } else { // when the flux is open 
    fseek(flux, start_address, SEEK_SET);
    uint32_t end = (start_address==end_address) ? core->ROM_size : end_address;
    uint32_t len = end-start_address;
    uint8_t* data = calloc(len, sizeof(uint8_t));
    if (!data){return NULL;};
    fread(data, len, sizeof(uint8_t), flux);
    fclose(flux);
    printf(GREEN "Success to read the ROM : %s" RESET  "\n", core->ROM_path);
    return data;
  };
}

void load_header(gbc* core) {
  uint8_t* header = read_ROM(core , 0x0, 0x14F + 1);
  printf("Title : " GRAS RED);
  for(int i = 0x134; i<0x13E + 1; i++) {
    printf("%c", header[i]);
  };
  printf(RESET "\n");
}

gbc* create_gbc(const char* ROM_file) {
  gbc* core = calloc(1, sizeof(gbc));
  
  // create the path to the ROM
  int len = strlen(ROM_file) + strlen("ROM/"); 
  char* s = calloc(len, sizeof(char));
  strcat(s, "ROM/");
  strcat(s, ROM_file);
  core->ROM_path = s;
  
  // find the size of the ROM
  size_ROM(core);
  return core;
}

void kill_gbc(gbc* core) {
  free(core->ROM);
  core->ROM = NULL;
  free(core);
  core=NULL;
}

int main() {
  gbc* core = create_gbc("Pokemon_Version_Argent.gbc"); 
  load_header(core);
  kill_gbc(core);
  return 0;
} 
