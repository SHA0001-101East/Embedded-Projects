#ifndef __AVR_ATmega328P__
#define __AVR_ATmega328P__
#endif
#define F_CPU 16000000

// Libraries
#include <avr/io.h>
#include <util/delay.h>

// IO Pins
#define BUILT_IN_LED PB5
#define SERVO_PIN PD3

int main()
{   
    DDRB |= (1 << BUILT_IN_LED);
    DDRD |= (1 << SERVO_PIN);

    while (1)       // Main Loop
    {   
        for (int i = 0; i < 150; i++)
        {
            PORTD = (1 << SERVO_PIN);
            _delay_us(0.5 * 1000);
            PORTD = (0 << SERVO_PIN);
            _delay_us(20*1000 - 0.5 * 1000);
        }

        for (int i = 0; i < 150; i++)
        {
            PORTD = (1 << SERVO_PIN);
            _delay_us(2.5 * 1000);
            PORTD = (0 << SERVO_PIN);
            _delay_us(20*1000 - 2.5 * 1000);
        }
    }

    return 0;
}

// void set_angle(int angle)
// {
//     for (int i = 0; i < 150; i++)
//     {
//         const int pulse_width_ms = (int)((2.0/180.0) * angle + 0.5);
//         PORTD = (1 << SERVO_PIN);
//         _delay_us(pulse_width_ms * 1000);
//         PORTD = (0 << SERVO_PIN);
//         _delay_us(20*1000 - pulse_width_ms * 1000);
//     }
// }
