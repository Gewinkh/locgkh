#ifndef CSV_READER_H
#define CSV_READER_H

#define BUFFER_SIZE 64

// formated in YYYY-MM-DD;add;sub
struct weekOfComtribution{
    int addition;
    int subtraction;
    char year[5];
    char month[3];
    char day[3];
};

void isCSV(char *csv);
void sumOfLines(char *csvFile);
int lineCounter(FILE *csvFile);
int allLineOfCode(int limit);

#endif