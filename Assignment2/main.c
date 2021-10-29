/**************************************************************
 * main.c
 * rev 1.0 29-Oct-2021 jc765212
 * Assignment2
 * ***********************************************************/

#include "pico/stdlib.h"
#include <stdbool.h>
#include <stdio.h>
#define xSTEP 6
#define xDIR 7
#define ySTEP 14
#define yDIR 15
#define zSTEP 2
#define zDIR 3
#define RED_LED 11
#define GREEN_LED 12
#define BLUE_LED 13



void set_pins(bool step, bool dir){

  gpio_put(xDIR, dir);
  gpio_put(xSTEP, step);
  gpio_put(yDIR,dir);
  gpio_put(ySTEP,step);
  gpio_put(zDIR,dir);
  gpio_put(zSTEP,step);
  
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

  void move_y(int step, bool dir){
  gpio_put(yDIR,dir);   
  for(int i= 0; i<step; i++){
    gpio_put(ySTEP,1);
    sleep_us(1200);
    gpio_put(ySTEP,0);
    sleep_us(1200);
  }
}

void move_z(int step, bool dir){
  gpio_put(zDIR,dir);   
  for(int i= 0; i<step; i++){
    gpio_put(zSTEP,1);
    sleep_us(1200);
    gpio_put(zSTEP,0);
    sleep_us(1200);
  }
}

int main(void)
{ 
  stdio_init_all();     // Initialise stdio
  gpio_init(RED_LED);   //GPIO initialisation
  gpio_init(GREEN_LED); 
  gpio_init(BLUE_LED);

  gpio_init(xSTEP);
  gpio_init(xDIR);
  gpio_set_dir(xSTEP, true);
  gpio_set_dir(xDIR, true);

  gpio_init(ySTEP);
  gpio_init(yDIR);
  gpio_set_dir(ySTEP, true);
  gpio_set_dir(yDIR, true);

  gpio_init(zSTEP);
  gpio_init(zDIR);
  gpio_set_dir(zSTEP, true);
  gpio_set_dir(zDIR, true);

  bool step, dir = false;

  gpio_set_dir(RED_LED, true);
  gpio_set_dir(BLUE_LED, true);
  gpio_set_dir(GREEN_LED, true);

  while (true)
  {
   
  int ch1 = getchar_timeout_us(1000);
    if (ch1 != PICO_ERROR_TIMEOUT){
     switch(ch1){
      case '1': 
          gpio_put(RED_LED,1);
          gpio_put(GREEN_LED,0);
          gpio_put(BLUE_LED,0);
          move_x(2000,false);   //move left
          break;
        
      case '2':  
          gpio_put(RED_LED,1);
          gpio_put(GREEN_LED,0);
          gpio_put(BLUE_LED,0);
          move_x(2000,true);    //move right
          break;

      case '3':
          gpio_put(GREEN_LED,1);
           gpio_put(RED_LED,0);
          gpio_put(BLUE_LED,0);
          move_y(1000,false);  //move up
          break;
        
      case '4':  
          gpio_put(GREEN_LED,1);
          gpio_put(RED_LED,0);
          gpio_put(BLUE_LED,0);
          move_y(1000,true);   //move down
          break;

      case '5':
          gpio_put(BLUE_LED,1);
          gpio_put(GREEN_LED,0);
           gpio_put(RED_LED,0);
          move_z(1000,false);  //move back
          break;
        
      case '6':  
          gpio_put(BLUE_LED,1);
          gpio_put(GREEN_LED,0);
           gpio_put(RED_LED,0);
          move_z(1000,true);   //move forward
          break;  
      }
    }
  }
  sleep_ms(20);
}
