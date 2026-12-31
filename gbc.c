#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include "gbc.h"
#include "colors.h"

////////////// Functions /////////////

// Load the ROM file into the ROM memory of the gbc core
void load_ROM(gbc* core, const char* ROM_file) {

  // create the path to the ROM
  int len = strlen(ROM_file) + strlen("ROM/") + 1; 
  char* s = calloc(len, sizeof(char));
  strcat(s, "ROM/");
  strcat(s, ROM_file);
  
  FILE *flux = fopen(s, "rb"); // rb for binary file 
  
  fseek(flux, 0, SEEK_END);
  core->ROM->data = calloc(ftell(flux), sizeof(uint8_t));
  fseek(flux, 0, SEEK_SET);
  
  if (!flux) {
    printf(CRIMSON "Impossible to open the ROM :  %s\n" RESET, ROM_file);
  } else {

    int c; // We take this type because we read 1 byte par 1 byte with hexa values
    int i = 0;
    while ((c = fgetc(flux)) !=EOF) { // EOF is the end constant of a flux
      core->ROM->data[i] = c;
      i++;
    };
    printf("Success to copy the ROM :  %s\n", ROM_file);
  }
  fclose(flux);
  
  free(s);
  s=NULL;
}

//Read the header of the ROM and than grep the configuration values of it 
void load_header(gbc* core) {
  
  // Title of the game
  printf("Title : " BOLD SKY_BLUE);
  for(int i = 0x134; i<0x13E + 1; i++) {
    core->ROM->title[i-0x134] = (char) core->ROM->data[i];
    printf("%c", core->ROM->data[i]);
  };
  printf(RESET "\n");
  
  // Compatibility with monochrome mode
  core->ROM->mono_mode = core->ROM->data[0x143];
  printf("Monochrome compatibility mode : ");
  if (core->ROM->mono_mode == 0x80){
    printf(EMERALD "ON\n" RESET);
  } else {
    printf(CRIMSON "OFF\n" RESET);
  }
  
  // SGB compatibility
  core->ROM->sgb_mode = core->ROM->data[0x146];
  printf("SGB compatibility mode : ");
  if (core->ROM->sgb_mode == 0x03){
    printf(EMERALD "ON\n" RESET);
  } else {
    printf(CRIMSON "OFF\n" RESET);
  }
  
  // Cartbridge type 
  core->ROM->cart_type = core->ROM->data[0x0147];
  printf("cartbridge type : ");
  if (core->ROM->cart_type == 0x00){
    printf(GOLD "ROM ONLY\n" RESET);
  }
  
  // Size of ROM
  core->ROM->ROM_size = core->ROM->data[0x0148];
  printf("Rom size : ");
  if (core->ROM->ROM_size == 0x52){
    printf(EMERALD "1100 Kib\n" RESET);
  } else if (core->ROM->ROM_size == 0x53){
    printf(EMERALD "1200 Kib\n" RESET);
  } else if (core->ROM->ROM_size == 0x54){
    printf(EMERALD "1500 Kib\n" RESET);
  } else {
    printf(EMERALD "%d Kib\n" RESET, 32*(1<<core->ROM->ROM_size));
  };
  
  // Size of RAM
  core->ROM->RAM_size = core->ROM->data[0x0149]; 
  printf("RAM size : ");
  if (core->ROM->RAM_size == 0x00){
    printf(EMERALD "0 Kib\n" RESET);
  } else if (core->ROM->RAM_size == 0x01){
    printf(EMERALD "- Kib\n" RESET);
  } else if (core->ROM->RAM_size == 0x02){
    printf(EMERALD "8 Kib\n" RESET);
  } else if (core->ROM->RAM_size == 0x03){
    printf(EMERALD "32 Kib\n" RESET);
  } else if (core->ROM->RAM_size == 0x4){
    printf(EMERALD "128 Kib\n" RESET);
  } else {
    printf(EMERALD "64 Kib\n" RESET);
  }
  
  // Destination code 
  core->ROM->dest_code = core->ROM->data[0x014A];
  printf("Code destination : ");
  if (core->ROM->dest_code == 0x00){
    printf(SKY_BLUE "Japan\n" RESET);
  } else {
    printf(SKY_BLUE "not Japan\n" RESET);
  }
}

// Create the core of the gbc emulator 
gbc* create_gbc(const char* ROM_file) {
  gbc* core = calloc(1, sizeof(gbc)); 
  
  // Added the ROM to the core
  core->ROM = calloc(1, sizeof(rom));
  load_ROM(core , ROM_file);
  
  // Added the CPU registers to the core
  core->Cregisters = (cpu_registers) {.A = 0x11, .F = 0x80,
                                      .B = 0x00, .C = 0x00,
                                      .D = 0xFF, .E = 0x56,
                                      .H = 0x00, .L = 0x0D,
                                      .SP = 0xFFFE, .PC = 0x0100};
  return core;
}

// Kill the core of the emulator 
void kill_gbc(gbc* core) {
  free(core->ROM->data);
  core->ROM->data = NULL;
  free(core->ROM);
  core->ROM = NULL;
  free(core);
  core=NULL;
}


