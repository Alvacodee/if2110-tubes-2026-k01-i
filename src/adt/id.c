#include "adt/id.h"

#include <stdio.h>

#include "utils/str.h"

EntityId idMake(IdKind kind, int number) {
    EntityId id = {kind, number};
    return id;
}

bool idParse(const char *text, IdKind kind, EntityId *out) {
    if (text[0] != (char)kind || !strIsDigit(text[1])) {
        return false;
    }

    const char *digits = text + 1;
    if (digits[0] == '0' && digits[1] != '\0') {
        return false;
    }

    int number;
    if (!strParseInt(digits, &number)) {
        return false;
    }
    if (number == 0 && kind != ID_PAGE) {
        return false;
    }

    *out = idMake(kind, number);
    return true;
}

void idFormat(EntityId id, char out[ID_TEXT_SIZE]) {
    snprintf(out, ID_TEXT_SIZE, "%c%d", (char)id.kind, id.number);
}

bool idEquals(EntityId a, EntityId b) {
    return a.kind == b.kind && a.number == b.number;
}
