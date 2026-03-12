#pragma once

void uart_init();
unsigned char USART_Receive(void);
void uart_transmit();
void uart_print(const char *str);
void handle_command(unsigned char cmd);