// #include "window_register_calculation.h"

#include <stdio.h>
#include "registers.h"

// #include <stdint.h>
#include <inttypes.h>

// #define NUM 16

int main(void) {

    Machine m;
    machine_init(&m);

    uint32_t value = 0;
    
    register_write(&m, OUT_SECTION, 0, 42);

    procedure_call(&m);

    if (register_read(&m, IN_SECTION, 0, &value)) {
        printf("in[0] = %" PRIu32 "\n", value);   // deve dare 42
    }
    if (!register_write(&m, IN_SECTION, 2, 1)) {
        printf("indice rifiutato, giusto\n");
    }

    return 0;
}