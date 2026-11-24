#ifndef ADT_MESIN_KATA_H
#define ADT_MESIN_KATA_H

#include <stdbool.h>
#include <stddef.h>

#include "adt/mesin_karakter.h"

// Lebih besar dari batas teks agar spasi atau baris baru di sekitar masukan tidak memicu overflow
// sebelum dipangkas. Batas panjang teks dicek oleh pemakai (lihat TEXT_MAX_LENGTH di io/input.h).
#define WORD_CAPACITY 2048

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
