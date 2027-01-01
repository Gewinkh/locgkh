#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "csv_reader.h"

struct weekOfComtribution *woc;

void isCSV(char *csvFileName) {
    // printf("reached CSV check\n");
    int len = strlen(csvFileName);
    if (len > 5 && strcmp(csvFileName + len - 4, ".csv") == 0) {
        // printf("correct csv\n");
        sumOfLines(csvFileName);
    }
}

void sumOfLines(char *csvFile) {
    FILE *csv = fopen(csvFile, "r");
    if (csv == NULL) {
        fprintf(stderr, "Unable to open file.\n");
    } else {
        // printf("reached opened file\n");
        char *buffer = calloc(BUFFER_SIZE + 3, sizeof(char));
        fgets(buffer, BUFFER_SIZE, csv);
        buffer = buffer + 3; // Wer dieses BOM da implementiert hat bei CSV´s, gehört gepeinigt
        if (strcmp(buffer, "\"DateTime\";\"Additions\";\"Deletions\"\n") == 0) {
            // printf("reached correct format\n");
            int lines = lineCounter(csv);
            // printf("lines: %d\n", lines);
            woc = calloc(lines, sizeof(woc));
            int counter = 0;
            char *end;
            int i,j = 0;
            rewind(csv);
            fgets(buffer, BUFFER_SIZE, csv); // Erste Zeile Überspringen
            while (fgets(buffer, BUFFER_SIZE, csv) != NULL && counter <= lines) {
                // printf("reached analising CSV: %d\n%s", counter, buffer);
                memcpy(woc[counter].year, buffer + 1, 4);
                woc[counter].year[4] = '\n';
                // printf("%s", woc[counter].year);
                memcpy(woc[counter].month, buffer + 6, 2);
                woc[counter].month[2] = '\n';
                // printf("%s", woc[counter].month);
                memcpy(woc[counter].day, buffer + 9, 2);
                woc[counter].day[2] = '\n';
                // printf("%s", woc[counter].day);
                i = 11;
                while (buffer[i] != ';') {
                    i++;
                }
                end = &buffer[i];
                (woc + counter)->addition = (int)strtol(buffer + i + 1, &end, 10);
                // printf("add: %d\n", ((woc + counter)->addition));
                i++;
                while (buffer[i] != ';') {
                    i++;
                }
                j = i;
                while (buffer[j] != '\n') {
                    j++;
                }
                end = &buffer[j];
                (woc + counter)->subtraction = (signed int)strtol(buffer + i + 1, &end, 10);
                // printf("sub: %d\n", ((woc + counter)->subtraction));
                counter++;
            }
            printf("Lines of code: %d\n", allLineOfCode(lines));
        }
        // printf("1\n");
        free(buffer - 3);
        // printf("2\n");
        buffer = NULL;
        // printf("3\n");
    }
    // printf("4\n");
    free(woc);
    // printf("5\n");
    woc = NULL;
    // printf("6\n");
    fclose(csv);
    // printf("7\n");
    csv = NULL;
    // printf("8\n");
}

int lineCounter(FILE *csvFile) {
    int counter = 0;
    char buffer[64];
    FILE *csvReader = csvFile;
    while (fgets(buffer, sizeof(buffer), csvReader) != NULL && buffer[0] != '\n') {
        counter++;
    }
    return counter;
}

int allLineOfCode(int limit) {
    int sum = 0;
    for (int i = 0; i < limit; i++) {
        sum += (woc + i)->addition + (woc + i)->subtraction;
    }
    return sum;
}