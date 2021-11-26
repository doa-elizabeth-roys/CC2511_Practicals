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
float new_voltage = 0;
absolute_time_t rising_time;
absolute_time_t falling_time;
bool transmitting = true;

int main(void)
{
  stdio_init_all();
  gpio_init(RED_LED); //GPIO initialisation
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
    if (ch1 != PICO_ERROR_TIMEOUT)
    {
      if (transmitting == true)
      {
        transmitting =  true;
        gpio_put(RED_LED, 1);
        gpio_put(BLUE_LED, 1);
        gpio_put(GREEN_LED, 1);
        sleep_ms(1000);

        gpio_put(RED_LED, 0);
        gpio_put(BLUE_LED, 0);
        gpio_put(GREEN_LED, 0);
        sleep_ms(1000);

        
      }
      if (transmitting == false)
      {
        transmitting = false;
        const float conversion_factor = 3.3f / (1 << 12);
        uint16_t result = adc_read();
        new_voltage = result * conversion_factor;

        printf("\r\nRaw value: 0x%03x, voltage: %f V\n\r", result, result * conversion_factor);
        sleep_ms(1000);

        if (new_voltage > (previous_voltage+ 120))
        {
          printf("Rising Edge\n\r");
          rising_time = get_absolute_time();
        }
        else
        {
          printf("Falling Edge\n\r");
          falling_time = get_absolute_time();
        }
        previous_voltage = new_voltage;
        int64_t pulse_width = (absolute_time_diff_us(rising_time, falling_time)) / 1000;
        printf("Pulse Width :%i ms\r\n", pulse_width);
      }
    }
  }
}
