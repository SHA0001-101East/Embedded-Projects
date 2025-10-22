#ifndef __AVR_ATmega328P__
#define __AVR_ATmega328P__
#endif

#define F_CPU 16000000U

#include <stdlib.h>
#include <string.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/wdt.h>
#include <util/delay.h>

#define BAUD_RATE 9600
#define BAUD_RATE_CALCULATE 103 // BAUD_RATE_CALCULATE F_CPU/16/BAUD_RATE-1
#define USART_BUFFER_LENGTH 1000

char* USART_buffer;
unsigned int USART_buffer_position = 0;

void USART_init()
{
    UCSR0B |= (1 << TXEN0);                                 // Enable Transmit
    UCSR0C |= (1 << UCSZ00) | (1 << UCSZ01);                // 8 Bit Transmission Mode
    UBRR0H = (unsigned char)(BAUD_RATE_CALCULATE>>8);       // Baud Rate bits
    UBRR0L = (unsigned char)BAUD_RATE_CALCULATE;            // Baud Rate Bits
}

void USART_Transmit_Char(unsigned char data)
{
    while (!(UCSR0A & (1 << UDRE0)));
    UDR0 = data;
}

void USART_Transmit_String(char* string)
{
    while (!(UCSR0A & (1 << UDRE0)));
    USART_buffer = string;
    if (USART_buffer[0] == '\0') return;


    UCSR0B |= (1 << UDRIE0); // Enable Data Register Empty Interrupt
    sei();                   // Enable Global Interrupts
}

ISR(USART_UDRE_vect)
{
    if (USART_buffer[USART_buffer_position] == '\0')    // Transmission Complete
    {
        free(USART_buffer);
        USART_buffer_position = 0;
        cli();                                          // Disable Global Interrupts
        UCSR0B ^= (1 << UDRIE0);                        // Disable Data Register Empty Interrupt
    }

    else
    {
        UDR0 = USART_buffer[USART_buffer_position];
        USART_buffer_position++;
    }

    return;
}

int main()
{   
    DDRB |= (1 << PB5);
    USART_init();
    while (1)
    {   
        PORTB ^= (1 << PB5);
        _delay_ms(1500);
        //USART_Transmit_Char('a');
        #define STRING_TO_SEND "this is a very large string this is a very large string.\n\0"
        char* string = strcpy(malloc((strlen(STRING_TO_SEND)+1)), STRING_TO_SEND); //don't worry
        USART_Transmit_String(string);
    }

    return 0;
}