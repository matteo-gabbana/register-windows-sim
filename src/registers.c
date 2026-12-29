#include "registers.h"
#include "window_register_calculation.h"

#include <stdio.h>
#include <inttypes.h>

// section                  = in, loc, out
// relative_index           = internal section offset
//                          ex: loc[0], loc[1], out[0], ... 

static int get_section_size(Section section) {

    if (section == LOC_SECTION) {
        return N_LOC_REGISTERS;
    }
    return N_IO_REGISTERS;
}

int get_physical_index(int window, Section section, int relative_index) {

    int starting_window_position = window * WINDOW_BLOCK_DIMENSION;
    int position = starting_window_position + section;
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
    stack_init(&m->stack);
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

    printf("\nMACHINE STATUS:\n-cwp = %d\n-swp = %d\n-residents = %d (main + %d)\n",
            m->cwp,
            m->swp,
            m->residents,
            m->residents-1);

    windows_registers_map(m);

    stack_dump(&m->stack);
}

bool register_write(Machine *m, Section section, int offset, uint32_t value) {

    if (offset < 0 || offset >= get_section_size(section)) {
        return false;
    }

    int physical_index = get_physical_index(m->cwp, section, offset);
    m->registers[physical_index] = value;

    return true;
}

bool register_read(const Machine *m, Section section, int offset, uint32_t *value) {

    if (offset < 0 || offset >= get_section_size(section)) {
        return false;
    }

    int physical_index = get_physical_index(m->cwp, section, offset);
    *value = m->registers[physical_index];

    return true;
}

static bool block_spill(Machine *m) {

    if (!stack_push(&m->stack, &m->registers[m->swp * WINDOW_BLOCK_DIMENSION])) {
        return false;
    }

    m->swp = next_window_location(m->swp);
    m->residents--;

    return true;
}

static bool block_fill(Machine *m) {

    if (!(stack_pop(&m->stack, &m->registers[previous_window_location(m->swp) * WINDOW_BLOCK_DIMENSION]))) {
        return false;
    }

    m->swp = previous_window_location(m->swp);
    m->residents++;

    return true;
}

bool procedure_call(Machine *m) {

    if (m->residents == N_WINDOWS - 1 && !block_spill(m)) {
        return false;
    }

    m->cwp = next_window_location(m->cwp);
    m->residents++;
    return true;
}

bool procedure_return(Machine *m) {

    if (m->residents == 1 && !block_fill(m)) {
        return false;
    }


    m->cwp = previous_window_location(m->cwp);
    m->residents--;
    return true;
}