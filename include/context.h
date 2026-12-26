#ifndef CONTEXT_H
#define CONTEXT_H

#include <stdint.h>

void context_switch(
    uint8_t **old_sp,
    uint8_t *new_sp
);

#endif