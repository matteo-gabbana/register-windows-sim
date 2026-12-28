#ifndef CONFIG_H
#define CONFIG_H

#define N_WINDOWS               4
#define N_IO_REGISTERS          2
#define N_LOC_REGISTERS         2
#define WINDOW_BLOCK_DIMENSION  (N_IO_REGISTERS + N_LOC_REGISTERS)
#define N_REGISTERS             (N_WINDOWS * WINDOW_BLOCK_DIMENSION)
#define MAX_STACK_SIZE          100

#endif