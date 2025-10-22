
BUILD_DIR = build
TARGET = $(BUILD_DIR)/main
SRC = main.c usart_driver.c
TERA_TERM_PATH = "C:\Program Files\teraterm5\ttermpro.exe"

all: compile hex upload term

makedir:
	if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"

assembly: | makedir
	avr-gcc -S -fverbose-asm -Wall -Os -o $(TARGET).asm $(SRC)

compile: | makedir
	avr-gcc -mmcu=atmega328p -Wall -Os -o $(TARGET).elf $(SRC)

hex: | makedir
	avr-objcopy -j .text -j .data -O ihex $(TARGET).elf $(TARGET).hex 

upload: | makedir
	avrdude -c arduino -p m328p -P COM3 -b 115200 -U flash:w:$(TARGET).hex

term:
	$(TERA_TERM_PATH)