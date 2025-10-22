#ifndef USART_DRIVER_H
#define USART_DRIVER_H

#ifndef __AVR_ATmega328P__
#define __AVR_ATmega328P__
#endif

#include <avr/interrupt.h>

#define BAUD_RATE 9600
#define BAUD_RATE_CALCULATE 103 // BAUD_RATE_CALCULATE F_CPU/16/BAUD_RATE-1
#define USART_BUFFER_LENGTH 1000

void USART_init();
void USART_Transmit_Char(unsigned char data);
void USART_Transmit_String(char* string);
void USART_Await_Transmit_String(char* string);
ISR(USART_UDRE_vect);

#endif