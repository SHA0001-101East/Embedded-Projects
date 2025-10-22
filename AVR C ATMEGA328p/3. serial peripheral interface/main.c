#ifndef __AVR_ATmega328P__
#define __AVR_ATmega328P__
#endif

#define F_CPU 16000000UL
#define BAUD_RATE 9600
// #define BAUD_RATE_CALCULATE F_CPU/16/BAUD_RATE-1
#define BAUD_RATE_CALCULATE 103

#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/wdt.h>
#include <util/delay.h>

void USART_init()
{
    UCSR0B |= (1 << TXEN0);
    UCSR0C |= (1 << UCSZ00) | (1 << UCSZ01);
    UBRR0H = (unsigned char)(BAUD_RATE_CALCULATE>>8);
    UBRR0L = (unsigned char)BAUD_RATE_CALCULATE;
}

void USART_Transmit_Char(unsigned char data)
{
    while (!(UCSR0A & (1 << UDRE0)));
    UDR0 = data;
}

int main()
{   
    DDRB |= (1 << PB5);
    USART_init();
    while (1)
    {   
        PORTB ^= (1 << PB5);
        _delay_ms(1500);
        USART_Transmit('a');
    }

    return 0;
}