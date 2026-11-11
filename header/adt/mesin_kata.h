#ifndef ADT_MESIN_KATA_H
#define ADT_MESIN_KATA_H

#include <stdbool.h>
#include <stddef.h>

#include "adt/mesin_karakter.h"

#define WORD_CAPACITY 1024

typedef struct {
    char text[WORD_CAPACITY];
    size_t length;
    bool overflow;
} Word;

void wordClear(Word *word);
void wordAppend(Word *word, char c);
void wordTrim(Word *word);

// Membaca dari karakter setelah current sampai ketemu delimiter (delimiter menjadi current).
// false kalau sumber habis lebih dulu.
bool wordReadUntil(CharMachine *machine, Word *word, const char *delimiters);

#endif
