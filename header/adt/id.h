#ifndef ADT_ID_H
#define ADT_ID_H

#include <stdbool.h>

#define ROOT_PAGE_ID 0
#define ID_TEXT_SIZE 12

typedef enum {
    ID_PAGE = 'P',
    ID_BLOCK = 'B',
    ID_TAG = 'T'
} IdKind;

typedef struct {
    IdKind kind;
    int number;
} EntityId;

EntityId idMake(IdKind kind, int number);

// Hanya bentuk baku: P0 dan P12 valid; p1, P01, P-1, B0, T0 ditolak
bool idParse(const char *text, IdKind kind, EntityId *out);

void idFormat(EntityId id, char out[ID_TEXT_SIZE]);
bool idEquals(EntityId a, EntityId b);

#endif
