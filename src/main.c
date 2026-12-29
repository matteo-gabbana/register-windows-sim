// #include "window_register_calculation.h"

#include <stdio.h>
#include <inttypes.h>
#include <string.h>

#include "registers.h"
#include "stack.h"

// static void clear_screen(void) {

//     printf("\033[2J\033[H");
// }

static void print_menu(void) {

    printf("\n\n=======================================================\n");
    printf("           CIRCULAR REGISTER BUFFER SIMULATOR\n");
    printf("=======================================================\n");
    printf("\ncall: call a new procedure");
    printf("\nret:  return to the previous procedure\n");
    printf("\nset [section] [offset] [value]:  set the value of a specific register");
    printf("\nget [section] [offset]:          get the value of a specific register\n");
    printf("\ndump: print a complete overview\n");
    printf("\nexit: quit the simulator\n\n");
}

static bool parse_section(const char *text, Section *section) {

    if (strcmp(text, "in") == 0) {
        *section = IN_SECTION;
        return true;
    }
    if (strcmp(text, "loc") == 0) {
        *section = LOC_SECTION;
        return true;
    }
    if (strcmp(text, "out") == 0) {
        *section = OUT_SECTION;
        return true;
    }

    return false;
}

int main(void) {

    Machine m;
    machine_init(&m);

    char buffer[64];
    char opcode[5];
    char section[4];
    int offset;
    bool quit = false;
    bool unvalid_command = false;
    bool show_dump = false;
    char debug_message[100];
    strcpy (debug_message, "empty");

    uint32_t value = 0;

    while (!quit) {

        // clear_screen();
        print_menu();

        if (unvalid_command) {
            printf("Unvalid command!\n");
            unvalid_command = false;
        }

        if (show_dump) {
            printf("******************************");
            machine_dump(&m);
            printf("******************************\n\n");
            show_dump = false;
        }

        if (strcmp(debug_message, "empty") != 0) {
            if (strcmp(debug_message, "Register value: ") == 0) {
                printf("%s%" PRIu32 "\n", debug_message, value);
            } else {
                printf("%s\n", debug_message);
            }

            strcpy(debug_message, "empty");
        }

        printf("> "); 
        fflush(stdout);

        value = 0;

        if (fgets(buffer, sizeof buffer, stdin) != NULL) {
            
            int args = sscanf(buffer, "%4s %3s %d %" SCNu32, opcode, section, &offset, &value);

            // if (args <= 0) {
            //     continue;
            // }

            if (args == 1) {
                if (strcmp(opcode, "exit") == 0) {
                    quit = true;

                    continue;
                }
                if (strcmp(opcode, "call") == 0) {
                    if (procedure_call(&m)) {
                        strcpy(debug_message, "Procedure called successfully!");
                    } else {
                        strcpy(debug_message, "Unable to call a new procedure...");
                    }

                    continue;
                }
                if (strcmp(opcode, "ret") == 0) {
                    if (procedure_return(&m)) {
                        strcpy(debug_message, "Returned to the previous procedure successfully!");
                    } else {
                        strcpy(debug_message, "Unable to return to the previous procedure...");
                    }
                    
                    continue;
                }
                if (strcmp(opcode, "dump") == 0) {
                    show_dump = true;

                    continue;
                }
            }

            if (args == 3) {
                if (strcmp(opcode, "get") == 0) {
                    
                    Section parsed_section;
                    if (!parse_section(section, &parsed_section)) {
                        unvalid_command = true;
                    } else if (register_read(&m, parsed_section, offset, &value)) {
                        strcpy(debug_message, "Register value: ");
                    } else {
                        strcpy(debug_message, "Unable to read the register value...");
                    }

                    continue;
                }
            }

            if (args == 4) {
                if (strcmp(opcode, "set") == 0) {

                    Section parsed_section;
                    if (!parse_section(section, &parsed_section)) {
                        unvalid_command = true;
                    } else if (register_write(&m, parsed_section, offset, value)) {
                        strcpy(debug_message, "Register successfully modified!");
                    } else {
                        strcpy(debug_message, "Unable to modify the register...");
                    }

                    continue;
                }
            }

            unvalid_command = true;

        } else {
            quit = true;
        }
    }

    return 0;
}