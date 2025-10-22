#ifndef __AVR_ATmega328P__
#define __AVR_ATmega328P__
#endif

#define F_CPU 16000000U

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/wdt.h>
#include <util/delay.h>

#define BAUD_RATE 9600
#define BAUD_RATE_CALCULATE 103 // BAUD_RATE_CALCULATE F_CPU/16/BAUD_RATE-1
#define USART_BUFFER_LENGTH 1000
#define STRING_TO_SEND "Hi, Hai and Haeyyyy.\n\0"

// US stands for ultrasonic sensor or whatever
#define LED_PIN PB5
#define US_TRIGGER_PIN PB2
#define US_ECHO_PIN PB3
#define US_TIMEOUT 800 // 50us / clock cycle time in us
#define US_PER_CLOCK_CYCLE (1000000.0/F_CPU)
#define US_PRE_SCALAR_FACTOR 8
#define US_PULSE_WIDTH_TO_CM 58.0f
#define US_WAIT_FOR_HIGH_NULL_VALUE -1
#define US_WAIT_FOR_LOW_NULL_VALUE -2


char* USART_buffer;
unsigned int USART_buffer_position = 0;
int writing_data = 0;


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
        UCSR0B &= ~(1 << UDRIE0);                       // Disable Data Register Empty Interrupt    }
        writing_data = 0;
    }
    else
    {
        UDR0 = USART_buffer[USART_buffer_position];
        USART_buffer_position++;
    }

    return;
}

void us_trigger()
{   
    // Hold High state for 10 micro seconds
    PORTB |= (1 << US_TRIGGER_PIN);
    _delay_us(10);
    PORTB &= ~(1 << US_TRIGGER_PIN);
}

void start_timer()
{
    TCNT1 = 0;
    TCCR1B |= (1 << CS11);      // Start timer with /8 pre-scalar
}

int stop_timer()
{
    TCCR1B &= ~(1 << CS11);
    return TCNT1;
}

uint16_t us_await_echo()
{
    start_timer();
    while (!(PINB & (1 << US_ECHO_PIN))) // wait for high
    {
        // if (TCNT1 > US_TIMEOUT)
        // {
        //     stop_timer();
        //     return US_WAIT_FOR_HIGH_NULL_VALUE ;
        // }
    }

    stop_timer();
    start_timer();

    while ((PINB & (1 << US_ECHO_PIN))) // wait for low
    {
        // if (TCNT1 > US_TIMEOUT)
        // {
        //     stop_timer();
        //     return US_WAIT_FOR_LOW_NULL_VALUE;
        // }
    }


    uint16_t clock_cycles_taken = stop_timer();
    return clock_cycles_taken;
}

int main()
{   
    DDRB |= (1 << LED_PIN);            // Built-in LED
    DDRB |= (1 << US_TRIGGER_PIN);     // Ultrasonic Trigger
    DDRB |= (0 << US_ECHO_PIN);        // Ultrasonic Echo

    USART_init();

    start_timer();

    while (1)
    {   
        PORTB ^= (1 << LED_PIN);
        if (!writing_data)
        {
            writing_data = 1;
            _delay_ms(10);      // in case sound waves overlap or whatever bs

            us_trigger();
            uint16_t clock_cycles_taken = us_await_echo();
            float time_taken_us = US_PER_CLOCK_CYCLE * clock_cycles_taken * US_PRE_SCALAR_FACTOR;
            float distance = time_taken_us/US_PULSE_WIDTH_TO_CM;
            char string_to_send[1000];
            sprintf(string_to_send, "Clock Cycles Taken: %5u     Distance: %3d cm\n", clock_cycles_taken, (int)distance);
            USART_Transmit_String(string_to_send);
        }

    }

    return 0;
}
