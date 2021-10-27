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
  gpio_put(DIR, dir);
  gpio_put(STEP, step);
}

void move_x(int step, bool dir){
  gpio_put(DIR,dir);   // direction needs to be given befire step
  for(int i= 0; i<step; i++){
    gpio_put(STEP,1);
    sleep_us(9500);
    gpio_put(STEP,0);
    sleep_us(100);
  }

}

int main(void)
{
  stdio_init_all();
  gpio_init(STEP);
  gpio_init(DIR);
  gpio_set_dir(STEP, true);
  gpio_set_dir(DIR, true);
  bool step, dir = false;
  // set_pins(step, dir);

  while (true)
  {
    // int ch = getchar_timeout_us(1000);
    // if (ch != PICO_ERROR_TIMEOUT)
    // {
    //   switch (ch)
    //   {
    //   case 'f':
    //     printf("Toggle Forward");
    //     step = !step;
    //     set_pins(step, dir);
    //     break;
    //   case 'r':
    //     printf("Toggle Reverse");
    //     dir = !dir;
        
    //     break;
    //   }
    // }
   
  int ch1 = getchar_timeout_us(1000);
    if (ch1 != PICO_ERROR_TIMEOUT){
      switch(ch1){
       case '1':  
          move_x(200,false);
          break;
        
        case '2':  
          move_x(200,true);
          break;

        // case '0':  
        //   move_x(100,false);
        //   break;

      
      }
    }
  }
  sleep_ms(20);
}
