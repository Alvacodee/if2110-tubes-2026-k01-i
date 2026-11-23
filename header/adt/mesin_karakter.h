#ifndef ADT_MESIN_KARAKTER_H
#define ADT_MESIN_KARAKTER_H

#include <stdbool.h>
#include <stdio.h>

// Untuk dekripsi saat LOAD_ENCRYPTED
typedef char (*CharDecoder)(char c, void *context);

typedef struct {
    FILE *source;
    char current;
    bool eof;
    CharDecoder decoder;
    void *decoderContext;
} CharMachine;

// Belum membaca karakter; panggil charMachineAdv sebelum memakai current
void charMachineStart(CharMachine *machine, FILE *source);

void charMachineSetDecoder(CharMachine *machine, CharDecoder decoder, void *context);

// Membaca karakter berikutnya, '\r' dilewati
void charMachineAdv(CharMachine *machine);

#endif
