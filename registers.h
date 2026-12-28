#ifndef REGISTERS_H
#define REGISTERS_H

#include "config.h"

typedef enum {  IN_SECTION = 0,
                LOC_SECTION = N_IO_REGISTERS, 
                OUT_SECTION = N_IO_REGISTERS + N_LOC_REGISTERS } Section;

int get_physical_index(int window, Section section, int k);

#endif