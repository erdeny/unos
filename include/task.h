#ifndef TASK_H
#define TASK_H

#include <stdint.h>

#define TASK_STACK_SIZE 192U

typedef void (*task_fn_t)(void);

typedef enum {
	TASK_UNUSED = 0,
	TASK_READY,
	TASK_RUNNING,
	TASK_BLOCKED
} task_state_t;

typedef struct {
	uint8_t *sp;
	task_fn_t entry;
	task_state_t state;
	uint32_t wake_tick;
} tcb_t;

uint8_t *task_init_stack(uint8_t *stack, task_fn_t bootstrap);
uint16_t task_measure_stack(uint8_t *stack);
uint8_t task_stack_guard_ok(uint8_t *stack);

#endif