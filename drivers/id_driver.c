#include <stdio.h>

#include "adt/id.h"
#include "utils/str.h"

static int failures = 0;

static void check(const char *name, bool passed) {
    printf("[%s] %s\n", passed ? "OK" : "GAGAL", name);
    if (!passed) {
        failures++;
    }
}

static bool parses(const char *text, IdKind kind, int number) {
    EntityId id;
    return idParse(text, kind, &id) && id.kind == kind && id.number == number;
}

static bool rejects(const char *text, IdKind kind) {
    EntityId id;
    return !idParse(text, kind, &id);
}

int main(void) {
    check("P0, P12, B3, T1 valid", parses("P0", ID_PAGE, ROOT_PAGE_ID) && parses("P12", ID_PAGE, 12) &&
                                       parses("B3", ID_BLOCK, 3) && parses("T1", ID_TAG, 1));
    check("B0 dan T0 ditolak", rejects("B0", ID_BLOCK) && rejects("T0", ID_TAG));
    check("prefix salah ditolak", rejects("p1", ID_PAGE) && rejects("B1", ID_PAGE) && rejects("1", ID_PAGE));
    check("format angka salah ditolak", rejects("P", ID_PAGE) && rejects("P01", ID_PAGE) && rejects("P-1", ID_PAGE) &&
                                            rejects("P1a", ID_PAGE) && rejects("P 1", ID_PAGE));
    check("angka terlalu besar ditolak", rejects("P2147483648", ID_PAGE));
    check("angka terbesar valid", parses("P2147483647", ID_PAGE, 2147483647));

    char text[ID_TEXT_SIZE];
    idFormat(idMake(ID_BLOCK, 42), text);
    check("format B42", strEquals(text, "B42"));
    idFormat(idMake(ID_PAGE, 2147483647), text);
    check("format angka terbesar", strEquals(text, "P2147483647"));

    check("idEquals", idEquals(idMake(ID_TAG, 1), idMake(ID_TAG, 1)) && !idEquals(idMake(ID_TAG, 1), idMake(ID_PAGE, 1)));

    return failures == 0 ? 0 : 1;
}
