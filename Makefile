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

SOURCES = src/main.c src/scheduler.c src/context.S src/task.c src/timer.c src/uart.c
INCLUDE = include/scheduler.h include/task.h include/context.h include/timer.h include/uart.h

.PHONY: all flash size clean

all: build/unos.hex

build/unos.elf: $(SOURCES) $(INCLUDE) | build_folder
	$(CC) $(CFLAGS) $(SOURCES) $(LDFLAGS) -o $@

build/unos.hex: build/unos.elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@

build_folder:
	mkdir -p build

flash: build/unos.hex
	$(AVRDUDE) -p $(MCU) -c arduino -P $(PORT) -b $(BAUD) -D -U flash:w:$<:i

size: build/unos.elf
	$(AVRSIZE) -C --mcu=$(MCU) $<

disassemble: build/unos.elf
	avr-objdump -d $< > build/unos.lst

assembly: | build_folder
	$(CC) $(CFLAGS) -S src/$(FILE).c -o build/$(FILE).s

clean:
	rm -rf build/*