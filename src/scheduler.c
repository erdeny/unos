#include "scheduler.h"
#include "context.h"
#include "task.h"
#include "timer.h"
#include <avr/interrupt.h>
#include <avr/sleep.h>
#include <stdint.h>
#include <util/atomic.h>

#define NO_TASK 255

static tcb_t tasks[MAX_TASKS];
static uint8_t task_stacks[MAX_TASKS][TASK_STACK_SIZE];
static uint8_t *main_sp;
static uint8_t current_task = NO_TASK;

static void task_bootstrap(void) {
	tasks[current_task].entry();

	tasks[current_task].state = TASK_UNUSED;

	for (;;) {
		yield();
	}
}

static void wake_sleeping_tasks(void) {
	uint32_t now = millis();

	for (uint8_t i = 0; i < MAX_TASKS; i++) {

		if (tasks[i].state == TASK_BLOCKED) {

			// wake tick max -> 2,147,483,647 (0x7FFFFFFF)
			if ((int32_t)(now - tasks[i].wake_tick) >= 0) {
				tasks[i].state = TASK_READY;
			}
		}
	}
}

static uint8_t find_next_ready_task(void) {

	wake_sleeping_tasks();

	// round-robin

	uint8_t start = current_task;

	if (start == NO_TASK) {
		start = MAX_TASKS - 1U;
	}

	for (uint8_t offset = 1; offset <= MAX_TASKS; offset++) {

		uint8_t i = (start + offset) % MAX_TASKS;

		if (tasks[i].state == TASK_READY) {
			return i;
		}
	}

	return NO_TASK;
}

uint16_t task_stack_usage(uint8_t task_id) {
	if (task_id >= MAX_TASKS)
		return 0;

	return task_measure_stack(task_stacks[task_id]);
}

void scheduler_init(void) {
	current_task = NO_TASK;

	for (uint8_t i = 0; i < MAX_TASKS; i++) {

		tasks[i].sp = 0;
		tasks[i].entry = 0;
		tasks[i].state = TASK_UNUSED;
	}
}

uint8_t scheduler_add_task(task_fn_t entry) {
	if (entry == 0) {
		return 0;
	}

	for (uint8_t i = 0; i < MAX_TASKS; i++) {

		if (tasks[i].state == TASK_UNUSED) {

			tasks[i].entry = entry;

			tasks[i].sp = task_init_stack(task_stacks[i], task_bootstrap);

			tasks[i].state = TASK_READY;

			return 1;
		}
	}

	return 0;
}

void scheduler_start() {
	cli();
	uint8_t first = find_next_ready_task();

	if (first == NO_TASK) {
		sleep_enable();
		sei();
		sleep_cpu();
		sleep_disable();
		return;
	}
	sei();

	current_task = first;
	tasks[first].state = TASK_RUNNING;

	context_switch(&main_sp, tasks[first].sp);
}

void yield(void) {
	uint8_t old = current_task;

	if (old == NO_TASK) {
		return;
	}

	uint8_t next = find_next_ready_task();

	// current task remains runnable
	if (tasks[old].state == TASK_RUNNING) {

		if (next == NO_TASK) {
			return;
		}

		tasks[old].state = TASK_READY;
	}

	// no runnable task remains
	if (next == NO_TASK) {
		current_task = NO_TASK;

		context_switch(&tasks[old].sp, main_sp);

		return;
	}

	tasks[next].state = TASK_RUNNING;
	current_task = next;

	context_switch(&tasks[old].sp, tasks[next].sp);
}

void task_sleep(uint32_t duration) {
	if (current_task == NO_TASK)
		return;

	if (duration == 0) {
		yield();
		return;
	}

	if (duration > TASK_SLEEP_MAX_MS)
		duration = TASK_SLEEP_MAX_MS;

	tasks[current_task].wake_tick = millis() + duration;
	tasks[current_task].state = TASK_BLOCKED;

	yield();
}