#ifndef CORE_KEYWORD_H
#define CORE_KEYWORD_H

#include <stdbool.h>

#include "core/status.h"

typedef struct KeywordCounter KeywordCounter;

typedef void (*KeywordVisitor)(const char *word, int count, void *context);

KeywordCounter *keywordCounterCreate(void);
void keywordCounterDestroy(KeywordCounter *counter);

// Memecah teks menjadi token [A-Za-z0-9] huruf kecil lalu menambah frekuensinya
Status keywordAddText(KeywordCounter *counter, const char *text);

int keywordUniqueCount(const KeywordCounter *counter);

// Mengunjungi maksimal limit kata teratas (frekuensi menurun, lalu kata menaik)
void keywordForEachTop(KeywordCounter *counter, int limit, KeywordVisitor visitor, void *context);

#endif