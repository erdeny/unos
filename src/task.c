#include "task.h"
#include <stdint.h>

#define INITIAL_SREG 0x80U

static uint8_t *stack_push(uint8_t *sp, uint8_t value) {
	*sp = value;
	return sp - 1;
}

uint8_t *task_init_stack(uint8_t *stack, task_fn_t bootstrap) {
	uint8_t *sp = &stack[TASK_STACK_SIZE - 1U];

	uintptr_t pc = (uintptr_t)bootstrap;

	sp = stack_push(sp, (uint8_t)pc);
	sp = stack_push(sp, (uint8_t)(pc >> 8));

	sp = stack_push(sp, 0U);

	sp = stack_push(sp, INITIAL_SREG);

	// alternative: sp -= 31U; if array is zero-initialized
	for (uint8_t i = 1U; i < 32U; i++) {
		sp = stack_push(sp, 0U);
	}

	return sp;
}