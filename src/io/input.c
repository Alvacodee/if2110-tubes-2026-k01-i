#include "io/input.h"

#include <stdio.h>

#include "utils/str.h"

static CharMachine stdinMachine;
static bool stdinStarted = false;
static const char *promptColor = "";
static const char *promptReset = "";

static bool hasNewline(const Word *word) {
    for (size_t i = 0; i < word->length; i++) {
        if (word->text[i] == '\n') {
            return true;
        }
    }
    return false;
}

void inputSetPromptColor(const char *color, const char *reset) {
    promptColor = color != NULL ? color : "";
    promptReset = reset != NULL ? reset : "";
}

InputStatus inputReadText(const char *prompt, Word *out) {
    if (!stdinStarted) {
        charMachineStart(&stdinMachine, stdin);
        stdinStarted = true;
    }

    if (prompt != NULL) {
        printf("%s\n", prompt);
    }
    printf("%s>>> %s", promptColor, promptReset);
    fflush(stdout);

    if (!wordReadUntil(&stdinMachine, out, ";")) {
        return INPUT_EOF;
    }

    wordTrim(out);
    if (out->overflow || out->length > TEXT_MAX_LENGTH) {
        return INPUT_TOO_LONG;
    }
    if (out->length == 0) {
        return INPUT_EMPTY;
    }
    if (hasNewline(out)) {
        return INPUT_INVALID;
    }
    return INPUT_OK;
}

InputStatus inputReadInt(const char *prompt, int *out) {
    Word word;
    InputStatus status = inputReadText(prompt, &word);
    if (status == INPUT_OK && !strParseInt(word.text, out)) {
        return INPUT_INVALID;
    }
    return status;
}

InputStatus inputReadId(const char *prompt, IdKind kind, int *out) {
    Word word;
    InputStatus status = inputReadText(prompt, &word);
    if (status != INPUT_OK) {
        return status;
    }

    EntityId id;
    if (!idParse(word.text, kind, &id)) {
        return INPUT_INVALID;
    }
    *out = id.number;
    return INPUT_OK;
}

bool inputConfirm(const char *prompt) {
    while (true) {
        Word word;
        InputStatus status = inputReadText(prompt, &word);
        if (status == INPUT_EOF) {
            return false;
        }
        if (status == INPUT_OK && strEquals(word.text, "Y")) {
            return true;
        }
        if (status == INPUT_OK && strEquals(word.text, "N")) {
            return false;
        }
        printf("Jawaban harus Y atau N.\n");
    }
}

const char *inputStatusMessage(InputStatus status) {
    switch (status) {
        case INPUT_EMPTY:
            return "Masukan tidak boleh kosong.";
        case INPUT_TOO_LONG:
            return "Masukan terlalu panjang (maksimal 1024 karakter).";
        case INPUT_INVALID:
            return "Format masukan tidak valid.";
        case INPUT_EOF:
            return "Masukan berakhir.";
        case INPUT_OK:
            break;
    }
    return "";
}
