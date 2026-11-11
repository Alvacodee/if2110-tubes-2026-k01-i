#include "adt/mesin_kata.h"

#include "utils/str.h"

static bool isDelimiter(char c, const char *delimiters) {
    for (size_t i = 0; delimiters[i] != '\0'; i++) {
        if (c == delimiters[i]) {
            return true;
        }
    }
    return false;
}

void wordClear(Word *word) {
    word->text[0] = '\0';
    word->length = 0;
    word->overflow = false;
}

void wordAppend(Word *word, char c) {
    if (word->length >= WORD_CAPACITY - 1) {
        word->overflow = true;
        return;
    }
    word->text[word->length] = c;
    word->length++;
    word->text[word->length] = '\0';
}

void wordTrim(Word *word) {
    size_t start = 0;
    while (start < word->length && strIsSpace(word->text[start])) {
        start++;
    }

    size_t end = word->length;
    while (end > start && strIsSpace(word->text[end - 1])) {
        end--;
    }

    size_t length = end - start;
    for (size_t i = 0; i < length; i++) {
        word->text[i] = word->text[start + i];
    }
    word->text[length] = '\0';
    word->length = length;
}

bool wordReadUntil(CharMachine *machine, Word *word, const char *delimiters) {
    wordClear(word);
    while (true) {
        charMachineAdv(machine);
        if (machine->eof) {
            return false;
        }
        if (isDelimiter(machine->current, delimiters)) {
            return true;
        }
        wordAppend(word, machine->current);
    }
}
