#include "usart_driver.h"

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

void USART_Await_Transmit_String(char* string)
{
    while (!(UCSR0A & (1 << UDRE0)));
    USART_buffer = string;
    if (USART_buffer[0] == '\0') return;

    for (int i = 0; USART_buffer[i] != '\0'; i++)
    {
        while (!(UCSR0A & (1 << UDRE0)));
        UDR0 = USART_buffer[i];
    }
}

ISR(USART_UDRE_vect)
{
    if (USART_buffer[USART_buffer_position] == '\0')    // Transmission Complete
    {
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