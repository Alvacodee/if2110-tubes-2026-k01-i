#ifndef IO_CSV_H
#define IO_CSV_H

#include <stdbool.h>
#include <stdio.h>
#include "adt/mesin_kata.h"

#define CSV_MAX_FIELDS 6

typedef struct{
    Word fields[CSV_MAX_FIELDS];
    int count;
}CsvRecord;

typedef enum{
    CSV_READ_OK,
    CSV_READ_EOF,
    CSV_READ_ERROR
}CsvReadStatus;

bool csvWrite(FILE *file, const char *text);
CsvReadStatus csvRead(CharMachine *machine, CsvRecord *record);
#endif
