#include "core/keyword.h"

#include <stddef.h>
#include <stdlib.h>

#define INITIAL_CAPACITY 16

typedef struct {
    char *word;
    int count;
} KeywordEntry;

struct KeywordCounter {
    KeywordEntry *entries;
    int count;
    int capacity;
    bool sorted;
};

static bool isAlnumAscii(char ch) {
    return (ch >= 'a' && ch <= 'z') ||
           (ch >= 'A' && ch <= 'Z') ||
           (ch >= '0' && ch <= '9');
}

static char toLowerAscii(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return (char)(ch + ('a' - 'A'));
    }
    return ch;
}

static int compareAscii(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return (unsigned char)a[i] - (unsigned char)b[i];
        }
        i++;
    }
    return (unsigned char)a[i] - (unsigned char)b[i];
}

static bool equalsAscii(const char *a, const char *b) {
    return compareAscii(a, b) == 0;
}

static int findEntryIndex(const KeywordCounter *counter, const char *word) {
    for (int i = 0; i < counter->count; i++) {
        if (equalsAscii(counter->entries[i].word, word)) {
            return i;
        }
    }
    return -1;
}

static bool ensureCapacity(KeywordCounter *counter) {
    if (counter->count < counter->capacity) {
        return true;
    }

    int newCapacity = counter->capacity * 2;
    KeywordEntry *newEntries = malloc((size_t)newCapacity * sizeof(KeywordEntry));
    if (newEntries == NULL) {
        return false;
    }

    for (int i = 0; i < counter->count; i++) {
        newEntries[i] = counter->entries[i];
    }

    free(counter->entries);
    counter->entries = newEntries;
    counter->capacity = newCapacity;
    return true;
}

static Status insertToken(KeywordCounter *counter, char *token) {
    int existingIdx = findEntryIndex(counter, token);
    if (existingIdx != -1) {
        counter->entries[existingIdx].count++;
        counter->sorted = false;
        free(token);
        return STATUS_OK;
    }

    if (!ensureCapacity(counter)) {
        free(token);
        return STATUS_NO_MEMORY;
    }

    counter->entries[counter->count].word = token;
    counter->entries[counter->count].count = 1;
    counter->count++;
    counter->sorted = false;
    return STATUS_OK;
}

// true jika entry a harus tampil sebelum entry b
static bool comesBefore(const KeywordEntry *a, const KeywordEntry *b) {
    if (a->count != b->count) {
        return a->count > b->count;
    }
    return compareAscii(a->word, b->word) < 0;
}

static void sortEntries(KeywordCounter *counter) {
    for (int i = 1; i < counter->count; i++) {
        KeywordEntry key = counter->entries[i];
        int j = i - 1;
        while (j >= 0 && comesBefore(&key, &counter->entries[j])) {
            counter->entries[j + 1] = counter->entries[j];
            j--;
        }
        counter->entries[j + 1] = key;
    }
    counter->sorted = true;
}

KeywordCounter *keywordCounterCreate(void) {
    KeywordCounter *counter = malloc(sizeof(KeywordCounter));
    if (counter == NULL) {
        return NULL;
    }

    counter->entries = malloc(INITIAL_CAPACITY * sizeof(KeywordEntry));
    if (counter->entries == NULL) {
        free(counter);
        return NULL;
    }

    counter->count = 0;
    counter->capacity = INITIAL_CAPACITY;
    counter->sorted = true;
    return counter;
}

void keywordCounterDestroy(KeywordCounter *counter) {
    if (counter == NULL) {
        return;
    }
    for (int i = 0; i < counter->count; i++) {
        free(counter->entries[i].word);
    }
    free(counter->entries);
    free(counter);
}

Status keywordAddText(KeywordCounter *counter, const char *text) {
    if (counter == NULL) {
        return STATUS_INVALID;
    }
    if (text == NULL) {
        return STATUS_OK;
    }

    int i = 0;
    while (text[i] != '\0') {
        while (text[i] != '\0' && !isAlnumAscii(text[i])) {
            i++;
        }
        if (text[i] == '\0') {
            break;
        }

        int start = i;
        while (text[i] != '\0' && isAlnumAscii(text[i])) {
            i++;
        }
        int len = i - start;

        char *token = malloc((size_t)len + 1);
        if (token == NULL) {
            return STATUS_NO_MEMORY;
        }
        for (int k = 0; k < len; k++) {
            token[k] = toLowerAscii(text[start + k]);
        }
        token[len] = '\0';

        Status status = insertToken(counter, token);
        if (status != STATUS_OK) {
            return status;
        }
    }

    return STATUS_OK;
}

int keywordUniqueCount(const KeywordCounter *counter) {
    if (counter == NULL) {
        return 0;
    }
    return counter->count;
}

void keywordForEachTop(KeywordCounter *counter, int limit, KeywordVisitor visitor, void *context) {
    if (counter == NULL || visitor == NULL || limit <= 0) {
        return;
    }
    if (!counter->sorted) {
        sortEntries(counter);
    }

    int maxItems = limit < counter->count ? limit : counter->count;
    for (int i = 0; i < maxItems; i++) {
        visitor(counter->entries[i].word, counter->entries[i].count, context);
    }
}