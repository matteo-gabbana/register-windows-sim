// #include "window_register_calculation.h"

#include <stdio.h>
#include "registers.h"
#include "stack.h"

// #include <stdint.h>
#include <inttypes.h>

// #define NUM 16

// static void print_state(const char *action, bool ok, Machine *m)
// {
//     uint32_t value = 0;
//     register_read(m, LOC_SECTION, 0, &value);

//     printf("%-6s %-9s cwp=%d swp=%d residents=%d stack=%d loc0=%" PRIu32 "\n",
//            action, ok ? "ok" : "RIFIUTATA",
//            m->cwp, m->swp, m->residents, m->stack.block_count, value);
// }


int main(void) {

    // Machine m;
    // machine_init(&m);

    // uint32_t value = 0;
    
    // register_write(&m, OUT_SECTION, 0, 42);

    // procedure_call(&m);

    // if (register_read(&m, IN_SECTION, 0, &value)) {
    //     printf("in[0] = %" PRIu32 "\n", value);   // deve dare 42
    // }
    // if (!register_write(&m, IN_SECTION, 2, 1)) {
    //     printf("indice rifiutato, giusto\n");
    // }

    // Stack s;
    // stack_init(&s);

    // uint32_t first[WINDOW_BLOCK_DIMENSION]  = {1, 2, 3, 4};
    // uint32_t second[WINDOW_BLOCK_DIMENSION] = {5, 6, 7, 8};
    // uint32_t out[WINDOW_BLOCK_DIMENSION]    = {0};

    // stack_push(&s, first);
    // stack_push(&s, second);

    // for (int i = 0; i < 3; i++) {
    //     if (stack_pop(&s, out)) {
    //         print_block(out);
    //     } else {
    //         printf("pila vuota\n");
    //     }
    // }

    // Machine m;
    // machine_init(&m);
    // register_write(&m, LOC_SECTION, 0, 100);    // livello 0: il main

    // for (uint32_t level = 1; level <= 4; level++) {
    //     bool ok = procedure_call(&m);
    //     if (ok) {
    //         register_write(&m, LOC_SECTION, 0, 100 + level);
    //     }
    //     print_state("call", ok, &m);
    // }

    // for (int i = 0; i < 5; i++) {
    //     bool ok = procedure_return(&m);
    //     print_state("return", ok, &m);
    // }

    return 0;
}