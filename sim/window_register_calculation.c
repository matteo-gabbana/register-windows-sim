#include "config.h"

#include "window_register_calculation.h"

int next_window_location(int w) {
    return (w + 1) % N_WINDOWS;
}

int previous_window_location(int w) {
    return (w + 3) % N_WINDOWS;
}