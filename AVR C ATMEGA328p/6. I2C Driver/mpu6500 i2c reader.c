// This program uses the I2C (TWI in atmega datasheet) protocol 
// to read a mpu6500 gyroscope + acceleromter chip's registers
// to measure the aforementioned (duhhhh)

#ifndef __AVR_ATmega328P__
#define __AVR_ATmega328P__
#endif
#define F_CPU 16000000U

// Built-in Libraries
#include <stdio.h>
#include <avr/io.h>
#include <util/delay.h>

// Header Files
#include "usart_driver.h"

#define true 1
#define false 0

// IO PINS
#define BUILT_IN_LED PB5

// TWI Stands for two-wire interface in the ATMEGA328p Datasheet
// Basically means i2c
#define SLAVE_ADDRESS           0B1101000
#define SLA_W (SLAVE_ADDRESS << 1) | 0
#define SLA_R (SLAVE_ADDRESS << 1) | 1

//  TWI STATUS CODES -- Assumes Pre-scalar bits are set to 0
#define TWI_START               0x08
#define TWI_START_REPEATING     0x10
#define TWI_SLAW_ACK            0x18
#define TWI_SLAW_NACK           0x20
#define TWI_DATA_TRANSMIT_ACK   0x28
#define TWI_DATA_TRANSMIT_NACK  0x30
#define TWI_ARBITRATION_LOST    0x38
#define TWI_SLAR_ACK            0x40
#define TWI_SLAR_NACK           0x48
#define TWI_DATA_RECEIVED_ACK   0x50
#define TWI_DATA_RECEIVED_NACK  0x58

// MPU6500 REGISTER CODES
#define MPU_ACCEL_XOUT_H        0x3B
#define MPU_COUNT               14
#define MPU_WHO_AM_I            117

// Conversion Units
#define ACCEL_SENS_SCALE 16384.0     // LSB/g
#define GYRO_SENS_SCALE  131.0       // LSB (degree/s) degree per second
#define TEMP_SENS_SCALE  333.87
#define GRAVITY          9.80665     // duhhhh

// Other Defines
#define ms_delay 30
#define TWI_reset_interrupt_flag() TWCR = (1 << TWINT) | (1 << TWEN) // (interrupt reset flag) | (twi enable flag)
#define MPU_CALIBRATION_SAMPLE_SIZE 1000

//Enums
typedef enum TWI_ERROR
{
    TWI_START_ERROR,
    TWI_SLAW_ACK_ERROR,
    TWI_DATA_TRANSMIT_ERROR,
    TWI_START_REPEATING_ERROR,
    TWI_SLAR_ACK_ERROR,
    TWI_DATA_RECEIVED_ERROR
} TWI_ERROR;

// Variables
uint8_t mpu_data_array[MPU_COUNT];
uint8_t mpu_single_data_byte = 0;
char string_to_send[200];

float accel_x, accel_y, accel_z;
float gyro_x, gyro_y, gyro_z;
float offset_accel_x = 0, offset_accel_y = 0, offset_accel_z = 0;
float offset_gyro_x = 0, offset_gyro_y = 0, offset_gyro_z = 0;
float temperature = 0;


inline void TWI_init()
{
    // set the bit rate
    TWBR = (uint8_t)12; // magic number oooh ahhh scaryyyy you must be so scared!!!
}

int TWI_await_status_code(int code)
{
    while (! (TWCR & (1 << TWINT)));    // Wait for TWI Interrupt Flag
    if (TWSR != code) return false;     //Error
    else return true;
}

int TWI_start()
{   
    TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWSTA);
    return TWI_await_status_code(TWI_START);
}

int TWI_stop()
{
    TWI_reset_interrupt_flag() | (1<<TWSTO);
}

TWI_ERROR read_mpu6500()
{
    if (!TWI_start()) return TWI_START_ERROR;

    TWDR = SLA_W;               // we want to write to the slave (write which register we want to read from)
    TWI_reset_interrupt_flag();
    if (!TWI_await_status_code(TWI_SLAW_ACK)) return TWI_SLAR_ACK_ERROR;

    TWDR = MPU_ACCEL_XOUT_H;    // register we want to start reading from
    TWI_reset_interrupt_flag();
    if(!TWI_await_status_code(TWI_DATA_TRANSMIT_ACK)) return TWI_DATA_TRANSMIT_ERROR;

    TWI_reset_interrupt_flag() | (1 << TWSTA);           // Repeated start (begin reading process)
    if(!TWI_await_status_code(TWI_START_REPEATING)) return TWI_START_REPEATING_ERROR;

    TWDR = SLA_R;                                        // let the slave know we want to begin reading
    TWI_reset_interrupt_flag();
    if(!TWI_await_status_code(TWI_SLAR_ACK)) return TWI_SLAR_ACK_ERROR;

    // data received ack means keep receiving while nack means we want to stop
    for (int i = 0; i < MPU_COUNT - 1; i++)
    {
        TWI_reset_interrupt_flag() | (1 << TWEA);
        if(!TWI_await_status_code(TWI_DATA_RECEIVED_ACK)) return TWI_DATA_RECEIVED_ERROR;
        mpu_data_array[i] = TWDR;
    }

    TWI_reset_interrupt_flag();
    if(!TWI_await_status_code(TWI_DATA_RECEIVED_NACK)) return TWI_DATA_RECEIVED_ERROR;
    mpu_data_array[MPU_COUNT-1] = TWDR;

    TWI_stop();

    parse_data_mpu6500();
}

void parse_data_mpu6500()
{
    int16_t raw_accel_x = (int16_t)((mpu_data_array[0] << 8) | (mpu_data_array[1]));
    int16_t raw_accel_y = (int16_t)((mpu_data_array[2] << 8) | (mpu_data_array[3]));
    int16_t raw_accel_z = (int16_t)((mpu_data_array[4] << 8) | (mpu_data_array[5]));
    int16_t raw_temp    = (int16_t)((mpu_data_array[6] << 8) | (mpu_data_array[7]));
    int16_t raw_gyro_x  = (int16_t)((mpu_data_array[8] << 8) | (mpu_data_array[9]));
    int16_t raw_gyro_y  = (int16_t)((mpu_data_array[10] << 8) | (mpu_data_array[11]));
    int16_t raw_gyro_z  = (int16_t)((mpu_data_array[12] << 8) | (mpu_data_array[13]));

    accel_x = raw_accel_x / ACCEL_SENS_SCALE * GRAVITY + offset_accel_x;
    accel_y = raw_accel_y / ACCEL_SENS_SCALE * GRAVITY + offset_accel_y;
    accel_z = raw_accel_z / ACCEL_SENS_SCALE * GRAVITY + offset_accel_z;

    temperature = raw_temp/TEMP_SENS_SCALE + 21;

    gyro_x = raw_gyro_x / GYRO_SENS_SCALE + offset_gyro_x;
    gyro_y = raw_gyro_y / GYRO_SENS_SCALE + offset_gyro_y;
    gyro_z = raw_gyro_z / GYRO_SENS_SCALE + offset_gyro_z;
}

int calibrate_mpu6500()
{
    float avrg_accel_x = 0, avrg_accel_y = 0, avrg_accel_z = 0;
    float avrg_gyro_x = 0, avrg_gyro_y = 0, avrg_gyro_z = 0;

    for (int i = 0; i < MPU_CALIBRATION_SAMPLE_SIZE; i++)
    {
        read_mpu6500();
        avrg_accel_x += accel_x;
        avrg_accel_y += accel_y;
        avrg_accel_z += accel_z;
        avrg_gyro_x  += gyro_x;
        avrg_gyro_y  += gyro_y;
        avrg_gyro_z  += gyro_z;
    }

    avrg_accel_x /= 1000.0f;
    avrg_accel_y /= 1000.0f;
    avrg_accel_z /= 1000.0f;
    avrg_gyro_x  /= 1000.0f;
    avrg_gyro_y  /= 1000.0f;
    avrg_gyro_z  /= 1000.0f;

    offset_accel_x = -avrg_accel_x;
    offset_accel_y = -avrg_accel_y;
    offset_accel_z = GRAVITY -avrg_accel_z;
    offset_gyro_x  = -avrg_gyro_x;
    offset_gyro_y  = -avrg_gyro_y;
    offset_gyro_z  = -avrg_gyro_z;
}


int main()
{   
    DDRB |= (1 << BUILT_IN_LED);

    USART_init();
    TWI_init();

    USART_Await_Transmit_String("Hello World!\n\0");

    calibrate_mpu6500();

    while (1)       // Main Loop
    {   
        _delay_ms(ms_delay);
        PORTB ^= (1 << BUILT_IN_LED);           // switch LED on and off each loop

        int status = read_mpu6500();
        if (!status)
        {
            sprintf(string_to_send, "Read failed with error %d\n\0", status);
            USART_Await_Transmit_String(string_to_send);
            continue;
        }

        char accel_x_str[16], accel_y_str[16], accel_z_str[16];
        char gyro_x_str[16], gyro_y_str[16], gyro_z_str[16];
        char temperature_str[16];

        float_to_string(temperature, temperature_str, 2);
        
        float_to_string(accel_x, accel_x_str, 2);
        float_to_string(accel_y, accel_y_str, 2);
        float_to_string(accel_z, accel_z_str, 2);

        float_to_string(gyro_x, gyro_x_str, 2);
        float_to_string(gyro_y, gyro_y_str, 2);
        float_to_string(gyro_z, gyro_z_str, 2);

        sprintf(string_to_send, "Acceleration: x = %s y = %s z = %s   Rotation: x = %s y = %s z = %s    Temperature: %s\n", 
                accel_x_str, accel_y_str, accel_z_str, gyro_x_str, gyro_y_str, gyro_z_str, temperature_str);
        USART_Await_Transmit_String(string_to_send);
    }

    return 0;
}

void float_to_string(float value, char* buffer, int decimal_places) {
    char temp[16];
    int int_part = (int)value;
    int frac_part;
    int is_negative = 0;
    if (value < 0) {
        value = -value;
        int_part = -int_part;
        is_negative = 1;
    }
    frac_part = (int)((value - int_part) * (decimal_places == 2 ? 100 : 10) + 0.5f); // rounding

    // Compose the number into temp
    if (decimal_places == 2)
        sprintf(temp, "%s%d.%02d", is_negative ? "-" : "", int_part, frac_part);
    else
        sprintf(temp, "%s%d.%d", is_negative ? "-" : "", int_part, frac_part);

    // Pad with spaces to fixed width (e.g., 7 chars)
    int width = 7;
    int len = strlen(temp);
    int pad = width - len;
    for (int i = 0; i < pad; i++) {
        buffer[i] = ' ';
    }
    strcpy(buffer + pad, temp);
}