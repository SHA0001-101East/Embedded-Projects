// Default clock source is internal 8MHz RC oscillator
#define F_CPU 8000000UL
#define __AVR_ATmega328P__

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

int main()
{    
    DDRD |= (1 << PD6);

    TCCR0A |= (1 << COM0A1) | ( 0 << COM0A0) | (1 << WGM01) | (1 << WGM00);
    TCCR0B |= (0 << CS02) | (1 << CS01) | (0 << CS00) | (0 << WGM02); 

    OCR0A = 255;
    while (1)
    {
        OCR0A++;
        _delay_ms(50);
    }
    return 0;
}