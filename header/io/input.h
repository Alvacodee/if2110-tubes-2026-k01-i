#ifndef IO_INPUT_H
#define IO_INPUT_H

#include <stdbool.h>

#include "adt/id.h"
#include "adt/mesin_kata.h"

// Panjang maksimal satu masukan dan satu field CSV (revisi spesifikasi 23 Nov)
#define TEXT_MAX_LENGTH 1024

typedef enum {
    INPUT_OK,
    INPUT_EMPTY,
    INPUT_TOO_LONG,
    INPUT_INVALID,
    INPUT_EOF
} InputStatus;

// Warna penanda ">>> ", misalnya kode ANSI. NULL berarti tanpa warna.
void inputSetPromptColor(const char *color, const char *reset);

// prompt boleh NULL
InputStatus inputReadText(const char *prompt, Word *out);
InputStatus inputReadInt(const char *prompt, int *out);
InputStatus inputReadId(const char *prompt, IdKind kind, int *out);

// Mengulang sampai dijawab Y atau N; EOF dianggap N
bool inputConfirm(const char *prompt);

const char *inputStatusMessage(InputStatus status);

#endif
