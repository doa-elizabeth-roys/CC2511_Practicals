/**************************************************************
 * main.c
 * rev 1.0 26-Nov-2021 jc765212
 * Lab9
 * ***********************************************************/

#include "pico/stdlib.h"
#include <stdbool.h>
#include "hardware/pwm.h"
#include "hardware/uart.h"
#include "hardware/adc.h"
#include <stdio.h>
#include <stdlib.h>
#include "pico.h"
#include "hardware/timer.h"

#define RED_LED 11
#define GREEN_LED 12
#define BLUE_LED 13
#define LRD 26

float previous_voltage = 0;
float current_voltage = 0;
absolute_time_t rising_time;
absolute_time_t falling_time;
int64_t low_pulse;
int64_t high_pulse;
bool transmitting = true;
float delta_high = 0.6f;
float delta_low = 0.6f;
bool quiet = false;

void transmit_once(uint32_t delay)
{
  transmitting = true;
  gpio_put(RED_LED, 1);
  gpio_put(BLUE_LED, 1);
  gpio_put(GREEN_LED, 1);
  sleep_ms(delay);

  gpio_put(RED_LED, 0);
  gpio_put(BLUE_LED, 0);
  gpio_put(GREEN_LED, 0);
  sleep_ms(delay);
}

void always_on(uint32_t delay)
{
  gpio_put(RED_LED, 1);
  gpio_put(BLUE_LED, 1);
  gpio_put(GREEN_LED, 1);
  sleep_ms(delay);
}

void always_off(uint32_t delay)
{
  gpio_put(RED_LED, 0);
  gpio_put(BLUE_LED, 0);
  gpio_put(GREEN_LED, 0);
  sleep_ms(delay);
}

int main(void)
{
  stdio_init_all();
  printf("\n\rLab 9\r\n");
  gpio_init(RED_LED);
  gpio_init(GREEN_LED);
  gpio_init(BLUE_LED);

  gpio_set_dir(RED_LED, true);
  gpio_set_dir(BLUE_LED, true);
  gpio_set_dir(GREEN_LED, true);

  adc_init();
  adc_gpio_init(LRD);
  // Select ADC input 0
  adc_select_input(0);

  while (true)
  {
    int ch1 = getchar_timeout_us(0);
    // int ch2 = getchar_timeout_us(0);
    if (ch1 != PICO_ERROR_TIMEOUT)
    {
      // if (ch2 != PICO_ERROR_TIMEOUT)
      // {
      if (ch1 == 't')
      {
        // if(ch2 == 'h'){
        //   transmitting = true;
        //   printf("\n\rLED is on\n\r");
        //   always_on(1000);
        // }
        // if(ch2 == 'l'){
        //   transmitting = true;
        //   printf("\r\nLED is off\r\n");
        //   always_off(1000);
        // }
        //}
        transmitting = true;
        printf("Mode => transmit\r\n");
      }

      else if (ch1 == 'r')
      {
        transmitting = false;
        printf("Mode => receive\r\n");
      }

      else if (ch1 == 'q')
      {
        quiet = !quiet;
        printf("\r\nQuiet => %d\r\n", quiet);
      }
    }

    if (transmitting == true)
    {
      transmit_once(50); //send pulse of 50ms.
      //transmit_once(60);    //send pulse of 60ms.
    }
    else if (transmitting == false)
    {
      int r = 0;
      int report_period = 100;
      const float conversion_factor = 3.3f / (1 << 12);
      uint16_t result = adc_read();
      current_voltage = result * conversion_factor;

      if (++r >= report_period) //To control the print statement
      {
        printf("\r\nRaw value: 0x%03x, voltage: %f V\n\r", result, result * conversion_factor);
        r = 0;
      }

      if (current_voltage > (previous_voltage + delta_high))
      {
        printf("\r\nRising Edge %f => %f , change = %f\n\r", previous_voltage, current_voltage, current_voltage - previous_voltage);
        rising_time = get_absolute_time();
        low_pulse = (absolute_time_diff_us(falling_time, rising_time))/1000;
        printf("Low pulse : %f\r\n", (float)low_pulse);
      }
      else if (current_voltage < (previous_voltage - delta_low))
      {
        printf("\r\nFalling Edge %f => %f , change = %f\n\r", previous_voltage, current_voltage,
                   (current_voltage - previous_voltage));
        falling_time = get_absolute_time();
        high_pulse = (absolute_time_diff_us(rising_time, falling_time))/1000;
        printf("High pulse : %f\r\n", (float)high_pulse);
      }
      else
      {
        // Do nothing
       if (!quiet){
         printf("Old, New, Change : %f, %f, %f\r\n", previous_voltage, 
                 current_voltage,(current_voltage - previous_voltage));
       }
      }
      // int64_t pulse_width = (absolute_time_diff_us(rising_time, falling_time)) / 1000; Calculating pulse width
      // printf("\r\nPulse Width :%i ms\r\n", pulse_width);
      previous_voltage = current_voltage;
      sleep_ms(10);
    }
  }
}
