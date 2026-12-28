// #include "window_register_calculation.h"

#include <stdio.h>
#include "registers.h"

// #include <stdint.h>
// #include <inttypes.h>

// #define NUM 16

int main(void) {

    for (int w = 0; w < N_WINDOWS; w++) {
        printf("w%d: in0 = %d, loc0 = %d, out0 = %d\n", 
            w,
            get_physical_index(w, IN_SECTION, 0), 
            get_physical_index(w, LOC_SECTION, 0),
            get_physical_index(w, OUT_SECTION, 0));
    }
    printf("\n\n");

    // uint32_t registers[NUM] = {0};

    // for (int i=0; i < NUM; i++) {
    //     registers[i] = i * 10;
    //     printf("%" PRIu32 "\t", registers[i]);
    //     if ((i + 1) % 4 == 0) {
    //         printf("\n");
    //     }
    // }

    return 0;
}