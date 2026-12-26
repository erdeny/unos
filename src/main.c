#include "scheduler.h"

#include <avr/interrupt.h>
#include <avr/io.h>
#include <stdint.h>
#include <util/atomic.h>

#define TICK_HZ 1000UL
#define TIMER1_PRESCALER 64UL

static volatile uint32_t system_ticks = 0;
static volatile uint16_t counter_100ms = 0;

ISR(TIMER1_COMPA_vect) { system_ticks++; } // 1ms

static void timer1_init(void) {
	TCCR1A = 0;
	TCCR1B = 0;
	TCNT1 = 0;

	// (16,000,000 / 64 / 1,000) - 1 = 249
	OCR1A = (uint16_t)((F_CPU / TIMER1_PRESCALER / TICK_HZ) - 1UL);

	TIFR1 = (1 << OCF1A);   // clear t1 compare match flag
	TIMSK1 = (1 << OCIE1A); // enable t1 compare match A interrupt
	TCCR1B =
	    (1 << WGM12) | (1 << CS11) | (1 << CS10); // ctc mode & prescaler = 64
}

static uint32_t millis(void) {
	uint32_t ticks;

	ATOMIC_BLOCK(ATOMIC_RESTORESTATE) { ticks = system_ticks; }

	return ticks;
}

void task_led1(void) {

	for (;;) {
		static uint32_t last_toggle = 0;
		static uint8_t led_state = 0;

		uint32_t now = millis();

		if ((now - last_toggle) >= 500U) {
			last_toggle = now;
			led_state ^= 1U;

			if (led_state)
				PORTB |= (1 << PB5);
			else
				PORTB &= ~(1 << PB5);
		}
		yield();
	}
}

void task_led2(void) {

	for (;;) {
		static uint32_t last_toggle = 0;
		static uint8_t led_state = 0;

		uint32_t now = millis();

		if ((now - last_toggle) >= 750U) {
			last_toggle = now;
			led_state ^= 1U;

			if (led_state)
				PORTB |= (1 << PB4);
			else
				PORTB &= ~(1 << PB4);
		}
		yield();
	}
}


int main(void) {
	DDRB |= (1 << DDB5) | (1 << DDB4);
	timer1_init();

	scheduler_init();
	sei();
	scheduler_add_task(task_led1);
	scheduler_add_task(task_led2);

	scheduler_start();

	for (;;) {
	}
}