#include "window_register_calculation.h"

#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define NUM 16

int main(void) {

    for (int w = 0; w < 4; w++) {
        printf("w%d: prec = %d, succ = %d\n", w, previous_window_location(w), next_window_location(w));
    }
    printf("\n\n");

    uint32_t registers[NUM] = {0};

    for (int i=0; i < NUM; i++) {
        registers[i] = i * 10;
        printf("%" PRIu32 "\t", registers[i]);
        if ((i + 1) % 4 == 0) {
            printf("\n");
        }
    }

    return 0;
}