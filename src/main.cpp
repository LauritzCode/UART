#include <Arduino.h>
#include <avr/io.h>
#include <stdio.h>
#include <stdlib.h>
#include "setup/helpers.h"
#include "setup/I2C.h" 
#include "setup/ssd1306.h" 
#include "setup/macros.h"
#include "setup/spi.h"
#include "setup/uart.h"
#include <string.h>

volatile uint8_t sw_flag = 0;


void hw_init(){

// init LED as output
    DIRBIT(DDRG, LED_PIN); 

// init BTN 
    CLRBIT(DDRE, BTN_PIN);
    SETBIT(PORTE, BTN_PIN);

  
}



int main(void) {  

   SETBIT(DDRH, PH3);
   SETBIT(DDRH, PE4);

   
    hw_init();
    I2C_Init();
    InitializeDisplay();
    clear_display();
    interrupt_init();
    uart_init();
    print_centered("Message:", 1);
   
    while (1) {
     print_centered("Message:", 1);
    if (UCSR0A & (1 << RXC0)) {
        unsigned char cmd = USART_Receive();
        handle_command(cmd);
        
    }
}

 }




 ISR(INT4_vect) {
    sw_flag = 1;
 }