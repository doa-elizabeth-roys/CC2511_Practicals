/**************************************************************
 * main.c
 * rev 1.0 08-Oct-2021 jc765212
 * Assignment1
 * ***********************************************************/

#include "pico/stdlib.h"
#include <stdbool.h>

#define RED_LED 11
#define GREEN_LED 12
#define BLUE_LED 13

#define SW1 2
#define SW2 3
#define SW3 4

#define RESET 30

int main(void) {

  stdio_init_all();   // *Initialise stdio
  gpio_init(RED_LED);   //GPIO initialisation
  gpio_init(GREEN_LED); 
  gpio_init(BLUE_LED);

  gpio_set_dir(RED_LED, true);
  gpio_set_dir(GREEN_LED, true);
  gpio_set_dir(BLUE_LED, true);

  gpio_init(SW1);
  gpio_init(SW2);  
  gpio_init(SW3);

  while (true) {
    gpio_put(RED_LED, !gpio_get(SW1));
    gpio_put(GREEN_LED, !gpio_get(SW2));
    gpio_put(BLUE_LED, !gpio_get(SW3));
    sleep_ms(10);

  }
}
