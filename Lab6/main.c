/**************************************************************
 * main.c
 * rev 1.0 25-Oct-2021 jc765212
 * Lab6
 * ***********************************************************/

#include "pico/stdlib.h"
#include <stdbool.h>
#include <stdio.h>
#define xSTEP 6
#define xDIR 7


void set_pins(bool step, bool dir){

  gpio_put(xDIR, dir);
  gpio_put(xSTEP, step);
  
}

void move_x(int step, bool dir){
  gpio_put(xDIR,dir);   // direction needs to be given befire step
  for(int i= 0; i<step; i++){
    gpio_put(xSTEP,1);
    sleep_us(1200);
    gpio_put(xSTEP,0);
    sleep_us(1200);
  }
}

int main(void)
{ 
  stdio_init_all();     // Initialise stdio
 
  gpio_init(xSTEP);
  gpio_init(xDIR);
  gpio_set_dir(xSTEP, true);
  gpio_set_dir(xDIR, true);


  bool step, dir = false;

  while (true)
  {
   
  int ch1 = getchar_timeout_us(1000);
    if (ch1 != PICO_ERROR_TIMEOUT){
     switch(ch1){
      case '1': 
          move_x(2000,false);   //move left
          break;
        
      case '2':  
          move_x(2000,true);    //move right
          break;

    }
  }
  sleep_ms(20);
  }
}
