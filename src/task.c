#include "task.h"
#include <stdint.h>
#include <string.h>

#define INITIAL_SREG 0x80U
#define STACK_PATTERN 0xAAU
#define STACK_GUARD_SIZE 4U
#define STACK_GUARD_PATTERN 0xA5U

static uint8_t *stack_push(uint8_t *sp, uint8_t value) {
	*sp = value;
	return sp - 1;
}

uint8_t *task_init_stack(uint8_t *stack, task_fn_t bootstrap) {
	memset(stack, STACK_PATTERN, TASK_STACK_SIZE);
	memset(stack, STACK_GUARD_PATTERN, STACK_GUARD_SIZE);

	uint8_t *sp = &stack[TASK_STACK_SIZE - 1U];

	uintptr_t pc = (uintptr_t)bootstrap;

	sp = stack_push(sp, (uint8_t)pc);
	sp = stack_push(sp, (uint8_t)(pc >> 8));

	sp = stack_push(sp, 0U);

	sp = stack_push(sp, INITIAL_SREG);

	for (uint8_t i = 1U; i < 32U; i++) {
		sp = stack_push(sp, 0U);
	}

	return sp;
}

uint16_t task_measure_stack(uint8_t *stack) {
	uint16_t untouched = STACK_GUARD_SIZE;

	while (untouched < TASK_STACK_SIZE && stack[untouched] == STACK_PATTERN) {
		untouched++;
	}

	return TASK_STACK_SIZE - untouched;
}

uint8_t task_stack_guard_ok(uint8_t *stack) {
	for (uint8_t i = 0; i < STACK_GUARD_SIZE; i++) {
		if (stack[i] != STACK_GUARD_PATTERN) {
			return 0;
		}
	}
	
	return 1;
}