#include <stdio.h>

#include "adt/mesin_kata.h"
#include "utils/str.h"

static int failures = 0;

static void check(const char *name, bool passed) {
    printf("[%s] %s\n", passed ? "OK" : "GAGAL", name);
    if (!passed) {
        failures++;
    }
}

static FILE *openWith(const char *content) {
    FILE *file = tmpfile();
    fputs(content, file);
    rewind(file);
    return file;
}

static char shiftBack(char c, void *context) {
    return (char)(c - *(int *)context);
}

static void testAdv(void) {
    FILE *file = openWith("a\r\nb");
    CharMachine machine;
    charMachineStart(&machine, file);

    charMachineAdv(&machine);
    check("adv karakter pertama", machine.current == 'a' && !machine.eof);
    charMachineAdv(&machine);
    check("adv melewati CR", machine.current == '\n');
    charMachineAdv(&machine);
    check("adv karakter terakhir", machine.current == 'b' && !machine.eof);
    charMachineAdv(&machine);
    check("adv sampai EOF", machine.eof);
    charMachineAdv(&machine);
    check("EOF tetap EOF", machine.eof);

    fclose(file);
}

static void testDecoder(void) {
    FILE *file = openWith("bcd");
    int shift = 1;
    CharMachine machine;
    charMachineStart(&machine, file);
    charMachineSetDecoder(&machine, shiftBack, &shift);

    Word word;
    bool found = wordReadUntil(&machine, &word, ";");
    check("decoder dipakai saat membaca", !found && strEquals(word.text, "abc"));

    fclose(file);
}

static void testReadUntil(void) {
    FILE *file = openWith("P1,\"Portal\"\nakhir");
    CharMachine machine;
    charMachineStart(&machine, file);
    Word word;

    check("berhenti di koma", wordReadUntil(&machine, &word, ",\n") && strEquals(word.text, "P1") &&
                                  machine.current == ',');
    check("berhenti di newline", wordReadUntil(&machine, &word, ",\n") && strEquals(word.text, "\"Portal\"") &&
                                     machine.current == '\n');
    check("sumber habis tanpa delimiter", !wordReadUntil(&machine, &word, ",\n") && strEquals(word.text, "akhir"));

    fclose(file);
}

static void testDelimiterOnly(void) {
    FILE *file = openWith(";;");
    CharMachine machine;
    charMachineStart(&machine, file);
    Word word;

    check("kata kosong", wordReadUntil(&machine, &word, ";") && word.length == 0);
    check("delimiter kedua tidak terlewat", wordReadUntil(&machine, &word, ";") && word.length == 0);
    check("lalu EOF", !wordReadUntil(&machine, &word, ";") && machine.eof);

    fclose(file);
}

static void testTrim(void) {
    Word word;
    wordClear(&word);
    const char *text = " \n Portal Timur \t";
    for (size_t i = 0; text[i] != '\0'; i++) {
        wordAppend(&word, text[i]);
    }
    wordTrim(&word);
    check("trim dua sisi", strEquals(word.text, "Portal Timur") && word.length == 12);

    wordClear(&word);
    wordAppend(&word, ' ');
    wordTrim(&word);
    check("trim whitespace saja", word.length == 0 && strEquals(word.text, ""));
}

static void testOverflow(void) {
    Word word;
    wordClear(&word);
    for (int i = 0; i < WORD_CAPACITY - 1; i++) {
        wordAppend(&word, 'x');
    }
    check("pas kapasitas belum overflow", !word.overflow && word.length == WORD_CAPACITY - 1);

    wordAppend(&word, 'y');
    check("melebihi kapasitas overflow", word.overflow && word.length == WORD_CAPACITY - 1 &&
                                             word.text[word.length] == '\0');

    wordClear(&word);
    check("clear mereset overflow", !word.overflow && word.length == 0);
}

int main(void) {
    testAdv();
    testDecoder();
    testReadUntil();
    testDelimiterOnly();
    testTrim();
    testOverflow();
    return failures == 0 ? 0 : 1;
}
