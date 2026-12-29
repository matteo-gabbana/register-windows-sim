#ifndef STACK_H
#define STACK_H

#include "config.h"

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint32_t data[MAX_STACK_SIZE][WINDOW_BLOCK_DIMENSION];
    // data[i] = procedure block (2 in registers and 2 loc registers)
    int block_count;
} Stack;

// STACK METHODS
void stack_init(Stack *stack);
bool stack_push(Stack *stack, const uint32_t *block);
bool stack_pop(Stack *stack, uint32_t *block);
void print_block(const uint32_t *block);
void stack_dump(const Stack *stack);

#endif