/**************************************************************
 * main.c
 * rev 1.0 22-Oct-2021 jc765212
 * Lab5
 * ***********************************************************/

#include "pico/stdlib.h"
#include <stdbool.h>
#include "hardware/pwm.h"
#include <stdio.h>
#define CONTENT_OF(addr) (*(volatile uint32_t *)addr)
#define PAD_CONTROL_BASE 0x4001c000
#define REG_PAD_CONTROL_GPIO15 (PAD_CONTROL_BASE + 0x40)
#define CTRL_PDE 0x4
#define CTRL_PUE 0x8
#define PIN15 15
#define GREEN_LED 13
#define RED_LED 11
#define BLUE_LED 12

int main(void)
{

  stdio_init_all();
  gpio_init(RED_LED);
  gpio_init(BLUE_LED);
  gpio_init(GREEN_LED);
  // gpio_set_dir(RED_LED, true);
  // gpio_set_dir(BLUE_LED, true);
  // gpio_set_dir(GREEN_LED, true);

  // CONTENT_OF(REG_PAD_CONTROL_GPIO15) &= ~CTRL_PDE;
  // CONTENT_OF(REG_PAD_CONTROL_GPIO15) &= ~CTRL_PUE;

  // while (true)
  // {
  //   int result = gpio_get(PIN15);

  //   if (result == 0)
  //   {
  //     gpio_put(BLUE_LED, 0);
  //   }
  //   else
  //   {
  //     gpio_put(BLUE_LED, 1);
  //   }

  //   int ch = getchar_timeout_us(0);
  //   if (ch != PICO_ERROR_TIMEOUT)
  //   {

  //     switch (ch)
  //     {
  //     case 'u':
  //       printf("Pin 15 to pullup\r\n");
  //       CONTENT_OF(REG_PAD_CONTROL_GPIO15) &= ~CTRL_PDE;
  //       CONTENT_OF(REG_PAD_CONTROL_GPIO15) |= CTRL_PUE;
  //       break;

  //     case 'd':
  //       printf("Pin 15 to pulldown\r\n");
  //       CONTENT_OF(REG_PAD_CONTROL_GPIO15) |= CTRL_PDE;
  //       CONTENT_OF(REG_PAD_CONTROL_GPIO15) &= ~CTRL_PUE;
  //       break;

  //     case 'o':
  //       printf("Pin 15 to pull none\r\n");
  //       CONTENT_OF(REG_PAD_CONTROL_GPIO15) &= ~CTRL_PDE;
  //       CONTENT_OF(REG_PAD_CONTROL_GPIO15) &= ~CTRL_PUE;
  //       break;

  //     default:
  //       printf("Pin 15 to pull none\r\n");
  //       CONTENT_OF(REG_PAD_CONTROL_GPIO15) &= ~CTRL_PDE;
  //       CONTENT_OF(REG_PAD_CONTROL_GPIO15) &= ~CTRL_PUE;
  //       break;
  //     }
  //   }
  //set the GPIO function for each pin.
  gpio_set_function(11, GPIO_FUNC_PWM);
  gpio_set_function(12, GPIO_FUNC_PWM);
  gpio_set_function(13, GPIO_FUNC_PWM);

  uint slice_num_RED = pwm_gpio_to_slice_num(RED_LED);
  uint slice_num_GREEN = pwm_gpio_to_slice_num(GREEN_LED);
  uint slice_num_BLUE = pwm_gpio_to_slice_num(BLUE_LED);

  pwm_set_enabled(slice_num_RED, true);
  pwm_set_enabled(slice_num_GREEN, true);
  pwm_set_enabled(slice_num_BLUE, true);

  int red_level = 0;
  int green_level = 0;
  int blue_level = 0;
  while (true)
  {
    int ch2 = getchar_timeout_us(0);
    if (ch2 != PICO_ERROR_TIMEOUT)
    {
      if (ch2 == 'r')
      {
        red_level = red_level + 1;
        if (red_level > 255)
        {
          red_level = 255;
        }
        pwm_set_gpio_level(RED_LED, red_level * red_level);
      }
      if (ch2 == 'R')
      {
        red_level = red_level - 1;
        if (red_level < 0)
        {
          red_level = 0;
        }
        pwm_set_gpio_level(RED_LED, red_level * red_level);
      }

      if (ch2 == 'g')
      {
        green_level = green_level + 1;
        if (green_level > 255)
        {
          green_level = 255;
        }
        pwm_set_gpio_level(GREEN_LED, green_level * green_level);
      }
      if (ch2 == 'G')
      {
        green_level = green_level - 1;
        if (green_level < 0)
        {
          green_level = 0;
        }
        pwm_set_gpio_level(GREEN_LED, green_level * green_level);
      }

      if (ch2 == 'b')
      {
        blue_level = blue_level + 1;
        if (blue_level > 255)
        {
          blue_level = 255;
        }
        pwm_set_gpio_level(BLUE_LED, blue_level * blue_level);
      }

      if (ch2 == 'B')
      {
        blue_level = blue_level - 1;
        if (blue_level < 0)
        {
          blue_level = 0;
        }
        pwm_set_gpio_level(BLUE_LED, blue_level * blue_level);
        
      }
      sleep_ms(1);
    }
  }
}