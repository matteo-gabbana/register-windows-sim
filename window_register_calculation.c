#include "window_register_calculation.h"

int next_window_location(int w) {
    return (w + 1) % 4;
}

int previous_window_location(int w) {
    return (w + 3) % 4;
}