#include "uart.h"
#include <avr/io.h>
#include <string.h>

#define UART_BAUD 9600UL
#define UART_UBRR ((F_CPU / (16UL * UART_BAUD)) - 1UL)

void uart_init(void) {
	UBRR0H = (uint8_t)(UART_UBRR >> 8);
	UBRR0L = (uint8_t)UART_UBRR;

	UCSR0B = (1 << TXEN0);
	UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void uart_putc(char c) {
	while (!(UCSR0A & (1 << UDRE0))) {
	}
	UDR0 = c;
}

void uart_puts(const char *str) {
	if (str == NULL)
		return;

	while (*str != '\0') {
		uart_putc(*(str++));
	}
}

void uart_put_uint16(uint16_t number) {
	char buffer[5];
	uint8_t index = 0;

	do {
		buffer[index++] = '0' + (number % 10);
		number /= 10;
	} while (number > 0);
	
	while (index > 0) {
		uart_putc(buffer[--index]);
	}
}