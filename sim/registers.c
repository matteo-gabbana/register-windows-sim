#include "registers.h"

#include <stdio.h>
#include <inttypes.h>

// section                  = in, loc, out
// relative_index           = internal section offset
//                          ex: loc[0], loc[1], out[0], ... 

int get_physical_index(int window, Section s, int relative_index) {

    int starting_window_position = window * WINDOW_BLOCK_DIMENSION;
    int position = starting_window_position + s;
    position += relative_index;
    return (position % N_REGISTERS);
}

void machine_init(Machine *m) {
    
    for (int i=0; i<N_REGISTERS; i++) {
        m->registers[i] = (uint32_t) 0;
    }
    m->cwp = 0;
    m->swp = 0;
    m->residents = 1; // main procedure
}

static void print_registers_section(const Machine *m, const int window, const int section_size, const Section section) {
    for (int j=0; j<section_size; j++) {
            int position = get_physical_index(window, section, j);
            printf("%" PRIu32 " ", m->registers[position]);
    }
}

static void windows_registers_map(const Machine *m) {

    printf("\nWINDOWS:");
    for (int i=0; i<N_WINDOWS; i++) {
        printf("\nw%d", i);
        printf("\nin registers: ");     print_registers_section(m, i, N_IO_REGISTERS, IN_SECTION);
        printf("\nloc registers: ");    print_registers_section(m, i, N_LOC_REGISTERS, LOC_SECTION);
        printf("\nout registers: ");    print_registers_section(m, i, N_IO_REGISTERS, OUT_SECTION);
    }
    printf("\n");
}

void machine_dump(const Machine *m) {

    printf("\nMACHINE STATUS:\n-cwp = %d\n-swp = %d\n-residents = %d\n",
            m->cwp,
            m->swp,
            m->residents);

    windows_registers_map(m);
}