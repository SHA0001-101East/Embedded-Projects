TARGET = main
SRC = main.c

$(TARGET).elf: $(SRC)
	avr-gcc -Wall -Os -o $@ $^

$(TARGET).hex: $(TARGET).elf
	avr-objcopy -j .text -j .data -O ihex $^ $@

upload:
	avrdude -c arduino -p m328p -P COM3 -b 115200 -U flash:w:$(TARGET).hex

all: $(TARGET).elf $(TARGET).hex upload