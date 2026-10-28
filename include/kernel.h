#ifndef KERNEL_H
#define KERNEL_H

#include <stdint.h>

typedef void (*task_fn_t)(void);

#define KERNEL_MAX_TASKS 4U

void kernel_init(void);
uint8_t kernel_add_task(task_fn_t task_fn);
void kernel_run_once(void);

#endif