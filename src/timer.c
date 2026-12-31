#include "timer.h"

#include <avr/interrupt.h>
#include <avr/io.h>
#include <util/atomic.h>

#define TICK_HZ 1000UL
#define TIMER1_PRESCALER 64UL

static volatile uint32_t system_ticks = 0;

ISR(TIMER1_COMPA_vect) { system_ticks++; } // 1ms

void timer_init(void) {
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

uint32_t millis(void) {
	uint32_t ticks;

	ATOMIC_BLOCK(ATOMIC_RESTORESTATE) { ticks = system_ticks; }

	return ticks;
}