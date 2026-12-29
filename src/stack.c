#include "stack.h"

#include <stdio.h>
#include <inttypes.h>
#include <string.h>

void print_block(const uint32_t *block) {

    for (int i=0; i<WINDOW_BLOCK_DIMENSION; i++) {
        printf("%" PRIu32 " ", block[i]);
    }
    printf("\n");
}

void stack_dump(const Stack *stack) {

    printf("\nSTACK (%d blocks):\n", stack->block_count);

    // dall'ultimo inserito (la cima) al primo
    for (int i=stack->block_count-1; i>=0; i--) {
        printf("[%d] in: ", i);
        for (int j = 0; j < N_IO_REGISTERS; j++) {
            printf("%" PRIu32 " ", stack->data[i][j]);
        }
        printf("| loc: ");
        for (int j=N_IO_REGISTERS;j<WINDOW_BLOCK_DIMENSION; j++) {
            printf("%" PRIu32 " ", stack->data[i][j]);
        }
        printf("\n");
    }
}

void stack_init(Stack *stack) {

    for (int i=0; i<MAX_STACK_SIZE; i++) {
        for (int j=0; j<WINDOW_BLOCK_DIMENSION; j++) {
            stack->data[i][j] = 0;
        }
    }
    stack->block_count = 0;
}

bool stack_push(Stack *stack, const uint32_t *block) {

    if (stack->block_count == MAX_STACK_SIZE) {
        return false;
    }

    memcpy(stack->data[stack->block_count], block, sizeof stack->data[0]);
    stack->block_count++;

    return true;
}

bool stack_pop(Stack *stack, uint32_t *block) {

    if (stack->block_count == 0) {
        return false;
    }

    stack->block_count--;
    memcpy(block, stack->data[stack->block_count], sizeof stack->data[0]);

    return true;
}