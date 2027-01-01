#include <stdio.h>
#include <string.h>
#include "cmd_controller.h"
#include "../core/csv_reader.h"

void cmdCheckArgument(int argc, char *argv[]) {
    printf("reached cmd_controller\n");
    switch (argc) {
        case 1:
            // App starten, kommt noch
            break;
        case 2:
            if (strcmp(argv[1], "--current") == 0) {
                printf("reached argv --current\n");
                // aktuelle Projekt-Scan kommt noch
            }
            break; 
        case 3:
            if (strcmp(argv[1], "--csv") == 0) {
                // printf("reached argv --csv\n");
                isCSV(argv[2]);
                break;
            } else if (strcmp(argv[1], "--") == 0) {
                printf("reached argv --\n");
                break; // gesetzter Path kommt noch
            } else {
                fprintf(stderr, "Invalid Argument (argc = 3)\n");
                break;
            }
        default:
            fprintf(stderr, "Invalid Argument\n");
            break;
    }
    // printf("reached after switch\n");
}