#ifndef REGISTERS_H
#define REGISTERS_H

#include "config.h"

#include <stdint.h>
#include <stdbool.h>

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

bool register_write(Machine *m, Section section, int offset, uint32_t value);

bool register_read(Machine *m, Section section, int offset, uint32_t *value);

bool procedure_call(Machine *m);

bool procedure_return(Machine *m);

#endif