/**************************************************************
 * main.c
 * rev 1.0 24-Sep-2021 007adm
 * Lab8
 * ***********************************************************/

#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/adc.h"
#include "hardware/pwm.h"

#define LRD 26
#define RED_LED 11

int main()
{
    stdio_init_all();
    gpio_init(RED_LED);
    gpio_set_dir(RED_LED, true);
    gpio_set_function(RED_LED, GPIO_FUNC_PWM);
    uint red = pwm_gpio_to_slice_num(RED_LED);
    pwm_set_enabled(red, RED_LED);

    adc_init();
    adc_gpio_init(LRD);
    // Select ADC input 0
    adc_select_input(0);

    while (1)
    {
        // 12-bit conversion max value == ADC_VREF == 3.3 V
        const float conversion_factor = 3.3f / (1 << 12);
        uint16_t result = adc_read();
        int red_level = (result*conversion_factor*255)/3.3f;
        pwm_set_gpio_level(RED_LED, red_level*red_level);
        printf("Raw value: 0x%03x, voltage: %f V, Red level :%i\n", result, result * conversion_factor, red_level*red_level);
        sleep_ms(500);
    }
}