#include "uart.h"
#include "macros.h"
#include "helpers.h"
#include <Arduino.h>
#include "setup/I2C.h" 
#include "setup/ssd1306.h" 

#define BAUD 9600
#define MYUBRRF F_CPU/8/BAUD -1
#define MYUBRRH F_CPU/16/BAUD -1 // half speed

#define CMD_HELLO    0x44
#define CMD_CLEAR    0x45
#define CMD_INT      0x46
#define CMD_OLE      0x47



void uart_init() {

    // Enable TX & RX 

    SETBIT(UCSR0B, RXEN0);
    SETBIT(UCSR0B, TXEN0); 

    // 
    CLRBIT(UCSR0C, UMSEL01);
    CLRBIT(UCSR0C, UMSEL00);

    CLRBIT(UCSR0C, UPM01);
    CLRBIT(UCSR0C, UPM00);

    CLRBIT(UCSR0B, UCSZ02);
    SETBIT(UCSR0C, UCSZ01);
    SETBIT(UCSR0C, UCSZ00);

    SETBIT(UCSR0A, U2X0);
    UBRR0H = (MYUBRRF) >> 8;
    UBRR0L = (MYUBRRF);

}
unsigned char USART_Receive(void) {
/* Wait for data to be received */
while ( !(UCSR0A & (1<<RXC0)) )
;
/* Get and return received data from buffer */
return UDR0;
}

void uart_transmit(unsigned char data) {

    /* Wait for empty transmit buffer */
    while ( !( UCSR0A & (1<<UDRE0)) )
    ;
    /* Put data into buffer, sends the data */
    UDR0 = data;
}

void uart_print(const char *str) {
    while (*str) {
        uart_transmit(*str++);
    }
}


void handle_command(unsigned char cmd) {
    switch (cmd) {
        case CMD_HELLO:
            clear_display();
            print_centered("Robootie online", 4);
            break;
        case CMD_CLEAR:
            clear_display();
            break;
        case CMD_INT:
            clear_display();
            print_centered("int cock", 4);
            break;
        case CMD_OLE:
            clear_display();
            print_centered("Hej, Ole", 4);
            break;
        case 'H':
            clear_display();
            print_centered("H detected", 4);
            SETBIT(PORTH, PE4);
            CLRBIT(PORTH, PE3);
            break;
        case 'X':
            clear_display();
            print_centered("Light detected", 4);
            SETBIT(PORTH, PE3);
            CLRBIT(PORTH, PE4);
            break;
        default:
            clear_display();
            uart_print("Unknown cmd\n");
            CLRBIT(PORTH, PE3);
            CLRBIT(PORTH, PE4);
            break;
    }
}

