#ifndef IO_CSV_H
#define IO_CSV_H

#include <stdbool.h>
#include <stdio.h>
#include "adt/mesin_kata.h"
#include "cipher.h"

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

typedef struct {
    FILE *file;
    xorCtx *cipher;
} CsvWriter;


bool CsvWrite(FILE *file, const char *text);
bool csvWriterPutByte(CsvWriter *writer, unsigned char data);
bool csvWriterWriteText(CsvWriter *writer, const char *text);
bool csvWriterWriteInt(CsvWriter *writer, int value);
bool csvWriterWriteField(CsvWriter *writer,  const char *text);
CsvReadStatus csvRead(CharMachine *machine, CsvRecord *record);
#endif
