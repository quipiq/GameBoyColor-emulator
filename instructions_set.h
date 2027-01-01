#ifndef INSTRUCTIONS_SET_H
#define INSTRUCTIONS_SET_H

#include "gbc.h"

// procces the CPU instruction and returns the T-cycle use by this instruction
uint8_t instruction_process(gbc* core);

#endif


