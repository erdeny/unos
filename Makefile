CC = avr-gcc
OBJCOPY = avr-objcopy
AVRDUDE = avrdude
AVRSIZE = avr-size

MCU = atmega328p
F_CPU = 16000000UL
PORT ?= /dev/ttyUSB0
BAUD = 115200

CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Iinclude -std=gnu11 -Os -Wall -Wextra -ffunction-sections -fdata-sections
LDFLAGS = -mmcu=$(MCU) -Wl,--gc-sections

SOURCES = src/main.c src/kernel.c

.PHONY: all flash size clean

all: build/main.hex

build/main.elf: $(SOURCES) include/kernel.h | build_folder
	$(CC) $(CFLAGS) $(SOURCES) $(LDFLAGS) -o $@

build/main.hex: build/main.elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@

build_folder:
	mkdir -p build

flash: build/main.hex
	$(AVRDUDE) -p $(MCU) -c arduino -P $(PORT) -b $(BAUD) -D -U flash:w:$<:i

size: build/main.elf
	$(AVRSIZE) -C --mcu=$(MCU) $<

clean:
	rm -rf build/*