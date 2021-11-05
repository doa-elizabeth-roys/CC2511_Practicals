/**************************************************************
 * main.c
 * rev 1.0 05-Nov-2021 jc765212
 * Lab7
 * ***********************************************************/

#include "pico/stdlib.h"
#include <stdbool.h>
#include "hardware/uart.h"
#include "hardware/irq.h"
#include "hardware/pwm.h"
#include <stdio.h>
#include "terminal.h"

/// \tag::uart_advanced[]

#define UART_ID uart0
#define BAUD_RATE 115200
#define DATA_BITS 8
#define STOP_BITS 1
#define PARITY    UART_PARITY_NONE

#define GREEN_LED 12
#define RED_LED 11
#define BLUE_LED 13


// We are using pins 0 and 1, but see the GPIO function select table in the
// datasheet for information on which other pins can be used.
#define UART_TX_PIN 0
#define UART_RX_PIN 1

static int chars_rxed = 0;

#define BUF_SIZE 100
volatile char buf[BUF_SIZE];
volatile int buf_index = 0;
volatile bool input_ready;
int red, green, blue = 0;
int main();
// RX interrupt handler
void on_uart_rx() {
    while (uart_is_readable(UART_ID)) {
        uint8_t ch = uart_getc(UART_ID);
        switch(ch){
          case '\r':
          case '\n':
            buf[buf_index] = 0;
            input_ready = true;
          break;
          default:
            buf[buf_index] = ch;
            buf_index++;
          break;
        }
        
        if (uart_is_writable(UART_ID)) {
            uart_putc(UART_ID, ch);    //send it back
        }
        chars_rxed++;
    }
}

int main() {
  stdio_init_all();
  gpio_init(RED_LED);
  gpio_init(BLUE_LED);
  gpio_init(GREEN_LED);

  gpio_set_function(11, GPIO_FUNC_PWM);
  gpio_set_function(12, GPIO_FUNC_PWM);
  gpio_set_function(13, GPIO_FUNC_PWM);

  uint slice_num_RED = pwm_gpio_to_slice_num(RED_LED);
  uint slice_num_GREEN = pwm_gpio_to_slice_num(GREEN_LED);
  uint slice_num_BLUE = pwm_gpio_to_slice_num(BLUE_LED);

  pwm_set_enabled(slice_num_RED, true);
  pwm_set_enabled(slice_num_GREEN, true);
  pwm_set_enabled(slice_num_BLUE, true);
    // Set up our UART with a basic baud rate.
    uart_init(UART_ID, 2400);

    // Set the TX and RX pins by using the function select on the GPIO
    // Set datasheet for more information on function select
    gpio_set_function(UART_TX_PIN, GPIO_FUNC_UART);
    gpio_set_function(UART_RX_PIN, GPIO_FUNC_UART);

    // Actually, we want a different speed
    // The call will return the actual baud rate selected, which will be as close as
    // possible to that requested
    int __unused actual = uart_set_baudrate(UART_ID, BAUD_RATE);

    // Set UART flow control CTS/RTS, we don't want these, so turn them off
    uart_set_hw_flow(UART_ID, false, false);

    // Set our data format
    uart_set_format(UART_ID, DATA_BITS, STOP_BITS, PARITY);

    // Turn off FIFO's - we want to do this character by character
    uart_set_fifo_enabled(UART_ID, false);

    // Set up a RX interrupt
    // We need to set up the handler first
    // Select correct interrupt for the UART we are using
    int UART_IRQ = UART_ID == uart0 ? UART0_IRQ : UART1_IRQ;

    // And set up and enable the interrupt handlers
    irq_set_exclusive_handler(UART_IRQ, on_uart_rx);
    irq_set_enabled(UART_IRQ, true);

    // Now enable the UART to send interrupts - RX only
    uart_set_irq_enables(UART_ID, true, false);

    // OK, all set up.
    // Lets send a basic string out, and then run a loop and wait for RX interrupts
    // The handler will count them, but also reflect the incoming data back with a slight change!
    // uart_puts(UART_ID, "\nHello, uart interrupts\n");
    term_set_color(clrYellow, clrBlack);
    uart_puts(UART_ID, "\r\nCC2511 Lab7\r\n");
    uart_puts(UART_ID, "\r\nCommand prompt\r\n");

    while (1){
        while(!input_ready){
          __asm("wfi");
        }
        if(input_ready == true){
        if(sscanf(buf,"red %hhu", &red) == 1){
          
          pwm_set_gpio_level(RED_LED, red*red);
        }

        else if(sscanf(buf,"blue %hhu", &blue) == 1){
          
          pwm_set_gpio_level(BLUE_LED, blue*blue);
        }

        else if(sscanf(buf,"green %hhu", &green) == 1){
          
          pwm_set_gpio_level(GREEN_LED, green*green);
        }
       
        else if(0 == strcmp(buf, "off")){
         int red, green, blue = 0;
        
         pwm_set_gpio_level(RED_LED, red*red);
         pwm_set_gpio_level(BLUE_LED, blue*blue);
         pwm_set_gpio_level(GREEN_LED, green*green);
        }
      }

      term_move_to(1,4);
      term_erase_line();
      term_move_to(1,4);
      printf("RED : %d\n\r", red);
      printf("GREEN : %d\n\r", green);
      printf("BLUE : %d\n\r", blue);
      term_erase_line();

        input_ready = false;
        buf_index = 0;
  }
}

/// \end:uart_advanced[]
