#ifndef CLOCK_H
#define CLOCK_H

#include <stdio.h>
#include <stdint.h>
#include "gbc.h"

// a type to manage the differ recharge of TIMA register
typedef struct {
    uint16_t clock;
    uint8_t overflow_delay;
    bool overflow_pending;
} Timer;

// return the value of the bit of CPU clock follow for the TAC frequency selection
bool TAC_freq_bit(gbc* core);

// Update the IO timer
void timer_update(gbc* core);

// Update the intern CPU's clock and update ppu and dma about with number of T-cycle 
void clock_update(gbc* core, uint8_t cycles);

#endif
