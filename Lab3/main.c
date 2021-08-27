/**************************************************************
 * main.c
 * rev 1.0 20-Aug-2021 jc765212
 * Lab3
 * ***********************************************************/

//#include "pico/stdlib.h"
#define SIO_BASE 0xd0000000
#define PAD_BASE 0x4001c000
#define CTRL_ADDRESS 0x40014000
#define LED_PIN25
#define CONTENT_OF(addr) (*(volatile uint32_t*)addr)

#define REG_GPIO_OE_SET (SIO_BASE+0x024)
#define REG_GPIO_OUT_SET (SIO_BASE+0x014)
#define REG_GPIO_OUT_CLR (SIO_BASE+0x016)
#define REG_PAD_GPIO25 (PAD_BASE+0x68)
#define REG_GPIO25_CTRL (CTRL_ADDRESS+0x0cc)

#include <stdbool.h>

typedef unsigned long uint32_t;

int main(void) {
  // Initialise components and variables
  // Enable the pads
  CONTENT_OF(REG_PAD_GPIO25) = CONTENT_OF(REG_GPIO_OUT_SET) & ~(1<<7) | (1<<6);

  // select the GPIO function

  CONTENT_OF(REG_GPIO25_CTRL) = 5;

  // set data direction

  CONTENT_OF(REG_GPIO_OE_SET) = (1<<25); 

  while (true) {
    //  Repeated code here

    CONTENT_OF(REG_GPIO_OUT_SET) = (1<<25);    //on
     
    for (uint32_t i = 0; i < 8000000; i++){     //wait
      __asm volatile ("nop");
    }

    CONTENT_OF(REG_GPIO_OUT_CLR) = (1<<25);     //off
    
    for (uint32_t i = 0; i < 8000000; i++){     //wait
      __asm volatile ("nop");
    }
  }
  
}

