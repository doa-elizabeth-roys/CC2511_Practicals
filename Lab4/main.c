/**************************************************************
 * main.c
 * rev 1.0 27-Aug-2021 jc765212
 * Lab4
 * ***********************************************************/

#define RED_LED 11
#define GREEN_LED 12
#define BLUE_LED 13
#include <stdio.h>
#include "pico/stdlib.h"
#include <stdbool.h>


int main(void) {
  // Initialise components and variables
  stdio_init_all();   // *Initialise stdio
  gpio_init(RED_LED);   //GPIO initialisation
  gpio_init(GREEN_LED); 
  gpio_init(BLUE_LED);

 
  while (true) {
    // printf("Hello World\r\n");
    // sleep_us(1);   

    gpio_put(RED_LED , 1);   // Set both high
    gpio_put(RED_LED , 0);   // Set both low
    gpio_put(GREEN_LED ,1);
    gpio_put(GREEN_LED ,0);
    gpio_put(BLUE_LED ,1);
    gpio_put(BLUE_LED ,0);
    
    int ch = getchar_timeout_us(1000);
    if (ch != PICO_ERROR_TIMEOUT) {
// Handle the various ch 
      switch(ch){
       case 'r': printf("TOGGLE RED !\r\n");
        break;
       case 'g': printf("TOGGLE Green !\r\n");
        break;
       case 'b': printf("TOGGLE BLUE !\r\n");
        break;
       default : printf("WRONG INPUT !\r\n");
        break;
    } 
  }
// Wait for a while
       sleep_ms(20);
  }
}
