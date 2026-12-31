#ifndef MEMORY_H
#define MEMORY_H

#include <stdio.h>
#include <stdint.h>
#include "gbc.h"

// Return the CPU register associated with a number from 0 to 7
uint8_t* get_r(gbc* core, uint8_t r);

// Set the register pointer at the value "value"
void set_r(uint8_t value, uint8_t* reg);

// Read the memory at the address given by following the official GBC memory mapping
uint8_t read_memory(gbc* core, uint16_t address);

// wrtie data at the address given, considering that the address is available in written mode
void write_memory(gbc* core, uint16_t address, uint8_t data);

// Update the intern CPU's clock and registers associate to it
void clock_update(gbc* core);

#endif
