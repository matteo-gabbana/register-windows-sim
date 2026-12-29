#ifndef REGISTERS_H
#define REGISTERS_H

#include "config.h"

#include <stdint.h>

typedef enum {
    IN_SECTION = 0,
    LOC_SECTION = N_IO_REGISTERS, 
    OUT_SECTION = N_IO_REGISTERS + N_LOC_REGISTERS
} Section;

int get_physical_index(int window, Section section, int k);

typedef struct {
    uint32_t registers[N_REGISTERS];
    int cwp;
    int swp;
    int residents;
} Machine;

void machine_init(Machine *m);

void machine_dump(const Machine *m);

// void windows_registers_map(const Machine *m);

// void print_registers_section(const int window, const int section_size, const int section_start);

#endif