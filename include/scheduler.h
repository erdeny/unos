#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "task.h"

#define MAX_TASKS 2U

void scheduler_init(void);
uint8_t scheduler_add_task(task_fn_t entry);
void scheduler_start(void);
void yield(void);

#endif