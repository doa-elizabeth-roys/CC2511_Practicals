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
  stdio_init_all();     // Initialise stdio
  gpio_init(RED_LED);   //GPIO initialisation
  gpio_init(GREEN_LED); 
  gpio_init(BLUE_LED);

  gpio_put(RED_LED , 0); 
  gpio_put(BLUE_LED , 0); 
  gpio_put(GREEN_LED ,0); 
 
  while (true) {
    // printf("Hello World\r\n");
    // sleep_us(1);   

     gpio_set_dir(RED_LED, true);
     gpio_set_dir(BLUE_LED, true);
     gpio_set_dir(GREEN_LED, true);

    int ch = getchar_timeout_us(1000);
    if (ch != PICO_ERROR_TIMEOUT) {
// Handle the various ch 
      switch(ch){
       case 'r': printf("TOGGLE RED !\r\n");
                 gpio_put(RED_LED, !(gpio_get(RED_LED)));      //code to toggle
                 gpio_put(GREEN_LED, 0);
                 gpio_put(BLUE_LED, 0);
                 break;
       
       case 'g': printf("TOGGLE Green !\r\n");
                gpio_put(GREEN_LED, !(gpio_get(GREEN_LED)));
                gpio_put(RED_LED, 0);
                 gpio_put(BLUE_LED, 0);
                break;

       case 'b': printf("TOGGLE BLUE !\r\n");
                 gpio_put(BLUE_LED, !(gpio_get(BLUE_LED)));
                 gpio_put(RED_LED, 0);
                 gpio_put(GREEN_LED, 0);
                 break;

       default : printf("WRONG INPUT !\r\n");
                  gpio_put(RED_LED , 0); 
                  gpio_put(BLUE_LED , 0); 
                  gpio_put(GREEN_LED ,0); 
                  break;
                  
       // Wait for a while
       sleep_ms(20);
    } 
  }

  }
}
