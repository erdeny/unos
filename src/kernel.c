#include "kernel.h"

#include <stddef.h>

typedef struct {
	task_fn_t entry;
} tcb_t;

static tcb_t tasks[KERNEL_MAX_TASKS];
static uint8_t task_count = 0;

void kernel_init(void) { task_count = 0; }

uint8_t kernel_add_task(task_fn_t task_fn) {
	if (task_fn == NULL || task_count >= KERNEL_MAX_TASKS) {
		return 0; // TODO: design a proper API contract later
	}

	tasks[task_count].entry = task_fn;
	task_count++;

	return 1;
}

void kernel_run_once() {
	for (uint8_t i = 0; i < task_count; i++) {
		tasks[i].entry();
	}
}