#include "scheduler.h"
#include "timer.h"
#include "uart.h"

#include <avr/interrupt.h>
#include <avr/io.h>
#include <avr/sleep.h>

void task_led1(void) {
	for (;;) {
		PORTB ^= (1 << PB5);
		task_sleep(200);
	}
}

void task_led2(void) {
	for (;;) {
		PORTB ^= (1 << PB4);
		task_sleep(750);
	}
}

int main(void) {
	DDRB |= (1 << DDB5) | (1 << DDB4);

	scheduler_init();
	timer_init();
	uart_init();

	uart_puts("unos\r\n");

	scheduler_add_task(task_led1);
	scheduler_add_task(task_led2);

	set_sleep_mode(SLEEP_MODE_IDLE);
	sei();

	for (;;) {
		scheduler_start(); // TODO: cpu sleep
	}
}