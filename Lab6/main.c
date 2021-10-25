/**************************************************************
 * main.c
 * rev 1.0 25-Oct-2021 jc765212
 * Lab6
 * ***********************************************************/

#include "pico/stdlib.h"
#include <stdbool.h>
#include <stdio.h>
#define STEP 20
#define DIR 21


void set_pins(bool step, bool dir){
  gpio_put(STEP, step);
  gpio_put(DIR, dir);
}
int main(void)
{
  gpio_init(STEP);
  gpio_init(DIR);
  gpio_set_dir(STEP, true);
  gpio_set_dir(DIR, true);
  bool step, dir = false;
  set_pins(step, dir);

  while (true)
  {
    int ch = getchar_timeout_us(1000);
    if (ch != PICO_ERROR_TIMEOUT)
    {
      switch (ch)
      {
      case 'f':
        printf("Toggle Forward");
        step = !step;
        
        break;
      case 'r':
        printf("Toggle Reverse");
        dir = !dir;
        
        break;
      }
    }
  }
  sleep_ms(20);
}
