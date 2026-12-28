#include "registers.h"

// section                  = in, loc, out
// relative_index           = internal section offset
//                          ex: loc[0], loc[1], out[0], ... 

int get_physical_index(int window, Section s, int relative_index) {
    int starting_window_position = window * WINDOW_BLOCK_DIMENSION;
    int position = starting_window_position + s;
    position += relative_index;
    return (position % N_REGISTERS);
}