/** 
 * CC2511 Lab 10
 */

/* Assembler directives */

.syntax unified /* Use modern syntax                                                    */
.text           /* The "text" section of the executable is where code is placed.        */
.thumb_func     /* Specifies that main is a thumb mode function and will be offset by 1 */ 
.global main    /* Declare "main" as a global symbol (callable from other files).       */
.align 4        /* Make sure the starting address is a multiple of 4.                   */

/* Definitions */
/* These are equivalent to C macros. However, note that they use a comma. */

.EQU LED_PIN,                 25                //#define LED_PIN25
.EQU WAIT_LOOPS_ON,           10000000
.EQU WAIT_LOOPS_OFF,          10000000

/* Add definitions of register addresses used in the program */  

.EQU SIO_BASE,                0xd0000000       //#define SIO_BASE 0xd0000000
.EQU PAD_BASE,                0x4001c000       //#define PAD_BASE 0x4001c000
.EQU CTRL_ADDRESS,            0x40014000       //#define CTRL_ADDRESS 0x40014000
.EQU REG_GPIO_OE_SET,         0xd0000024       //#define REG_GPIO_OE_SET (SIO_BASE+0x024)
.EQU REG_GPIO_OUT_SET,        0xd0000014       //#define REG_GPIO_OUT_SET (SIO_BASE+0x014)
.EQU REG_GPIO_OUT_CLR,        0xd0000016       //#define REG_GPIO_OUT_CLR (SIO_BASE+0x016)
.EQU REG_PAD_GPIO25,          0x4001c068       //#define REG_PAD_GPIO25 (PAD_BASE+0x68)
.EQU REG_GPIO25_CTRL,         0x400140cc       //#define REG_GPIO25_CTRL (CTRL_ADDRESS+0x0cc)


/* Main function */
main:
  push {lr}

  /* Calculate any values that will be used throughout the program */
    //r1 = ~(1<<7)
    movs r0 , #0x80
    mvns  r1, r0

//r2 = (1<<6)
    movs r0 , #0x70
    mov  r2, r0 

   ldr r3, = REG_GPIO_OUT_SET
   ldr r0,[r3]                 //get the content of REG_GPIO_OUT_SET
   ands r0, r0,r1              //CONTENT_OF(REG_GPIO_OUT_SET) & ~(1<<7)    
                             
   orrs r0, r0, r2             //CONTENT_OF(REG_GPIO_OUT_SET) & ~(1<<7) | (1<<6)
   str r0, [r3]                //store the result back in r3

  /*  Initialise 3 registers*/ 

//CONTENT_OF(REG_PAD_GPIO25) = CONTENT_OF(REG_GPIO_OUT_SET) & ~(1<<7) | (1<<6);
  ldr r1, = REG_PAD_GPIO25 
  //ldr r4, [r1]
  str r3 , [r1]                //store the result  in r1

 //CONTENT_OF(REG_GPIO25_CTRL) = 5;
  ldr r4, = REG_GPIO25_CTRL
  ldr r2,[r4]
  movs r2, #5    
  str r2, [r4]

//CONTENT_OF(REG_GPIO_OE_SET) = (1<<25); 
    ldr r5, = REG_GPIO_OE_SET
    ldr r0, [r5]
    movs r0 , #0x26
    //movs r0 , #1
    //lsls r0, #25
    str  r0, [r5] 
                 

  while:
  /** TODO 
   *  Run in an endless loop that:
   *    (i)    Turns on the LED
   *    (ii)   Waits, by using an inner loop
   *    (iii)  Turns off the LED
   *    (iv)   Waits, by using an inner loop
   *    (v)    Returns to the top of the loop 
   */

	//pop {pc}  /* Return from this function, by popping the return address into the program counter (pc) */

    //Turns on the LED
    //CONTENT_OF(REG_GPIO_OUT_SET) = (1<<25); 
      ldr r2, = REG_GPIO_OUT_SET
      ldr r1, [r2]
      ldr r6, = LED_PIN
      ldr r3, [r6]
      mov r6,r2 
      
      //movs r0 , #1
      //lsls r0, #25
      //mov  r5, r0
        
    //Waits, by using an inner loop
          movs r0, #WAIT_LOOPS_ON  /* r0 = 10000000 */
     loop:
          subs r0,r0, #1   /* r0 -= 1 */
          cmp r0, #0   /* is r0 equal to zero? */
          bne loop     /* branch if not equal */

    //Turns off the LED
    //CONTENT_OF(REG_GPIO_OUT_CLR) = (1<<25); 
      ldr r7, = REG_GPIO_OUT_CLR
      ldr r, [r2]
      movs r0 , #1
      lsls r0, #25
      mov  r6, r0

    //Waits, by using an inner loop
          movs r0, #WAIT_LOOPS_OFF  /* r0 = 10000000 */
    myloop:
          subs r0, r0, #1   /* r0 -= 1 */
          cmp r0, #0   /* is r0 equal to zero? */
          bne myloop     /* branch if not equal */

