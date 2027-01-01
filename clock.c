#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "gbc.h"

// return the value of the bit of CPU clock follow for the TAC frequency selection
bool TAC_freq_bit(gbc* core){
  uint8_t freq_bits = core->IO_registers[0x07]&0b11; // keep the two bits of frequency of TAC
  uint8_t bits[4] = {9, 3, 5, 7};
  return (core->clock & (0b1 << bits[freq_bits]))!=0;
}

void timer_update(gbc* core){
  bool temp_freq_bit = TAC_freq_bit(core);

  core->clock ++;

  // manage of DIV 
  ////// we must add the condition about stop mod, check the doc
  core->IO_registers[0x04] = core->clock >> 8; 
  
  //manage of TIMA 
  if (core->TIMA_delay>0){ // when we are waited the recharge after an overflow
    if (--core->TIMA_delay == 0){
      core->IO_registers[0x05] = core->IO_registers[0x06];
      core->IO_registers[0x0F] |= 1<<2; // Adding the interrupt request in IF 
    }
  }
  
  if (core->IO_registers[0x07] & 0b100) { // cehck if the enable bit of TAC is ON
    if(temp_freq_bit && !TAC_freq_bit(core)){ // chaneg on the falling edge
      if(core->IO_registers[0x05]==0xFF){ // if an overflow will append
        core->IO_registers[0x05] = 0;
        core->TIMA_delay = 4; // start the delay for recharge
      } else {
        core->IO_registers[0x05] ++;
      }
    }
  }
  
}

// Update the intern CPU's clock and update ppu and dma about with number of T-cycle 
void clock_update(gbc* core, uint8_t cycles){
  for(int i = 0; i<cycles; i++){
    timer_update(core);
    //ppu_update(core);
    //dma_update(core);
  };
}
