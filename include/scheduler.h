#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "task.h"
#include <stdint.h>

#define MAX_TASKS 2U

#define TASK_SLEEP_MAX_MS UINT32_C(2147483647)

uint16_t task_stack_usage(uint8_t task_id);
void scheduler_init(void);
uint8_t scheduler_add_task(task_fn_t entry);
void scheduler_start(void);
void yield(void);
void task_sleep(uint32_t duration);

#endif