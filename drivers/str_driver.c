#include <stdio.h>
#include <stdlib.h>

#include "utils/str.h"

static int failures = 0;

static void check(const char *name, bool passed) {
    printf("[%s] %s\n", passed ? "OK" : "GAGAL", name);
    if (!passed) {
        failures++;
    }
}

static bool parsesTo(const char *text, int expected) {
    int value;
    return strParseInt(text, &value) && value == expected;
}

static bool notParsed(const char *text) {
    int value = 7;
    return !strParseInt(text, &value) && value == 7;
}

int main(void) {
    check("strLength", strLength("") == 0 && strLength("abc") == 3);

    char small[4];
    check("strCopy muat", strCopy(small, sizeof(small), "abc") && strEquals(small, "abc"));
    check("strCopy terpotong", !strCopy(small, sizeof(small), "abcd") && strEquals(small, "abc"));

    char *copy = strDuplicate("Portal");
    check("strDuplicate", copy != NULL && strEquals(copy, "Portal"));
    free(copy);

    check("strCompare", strCompare("a", "b") < 0 && strCompare("b", "a") > 0 && strCompare("a", "a") == 0 &&
                            strCompare("ab", "a") > 0);
    check("strEqualsIgnoreCase", strEqualsIgnoreCase("PorTal", "pOrtAL") && !strEqualsIgnoreCase("Portal", "Porta"));
    check("strCompareIgnoreCase", strCompareIgnoreCase("apel", "BUKU") < 0);

    check("strContainsIgnoreCase cocok", strContainsIgnoreCase("Portal Kampus", "KAMPUS") &&
                                             strContainsIgnoreCase("Portal", "ort") &&
                                             strContainsIgnoreCase("Portal", ""));
    check("strContainsIgnoreCase tidak cocok", !strContainsIgnoreCase("Portal", "portals") &&
                                                   !strContainsIgnoreCase("", "a"));

    check("strParseInt valid", parsesTo("0", 0) && parsesTo("42", 42) && parsesTo("-7", -7) &&
                                   parsesTo("2147483647", 2147483647) && parsesTo("-2147483648", -2147483647 - 1));
    check("strParseInt ditolak", notParsed("") && notParsed("-") && notParsed("+1") && notParsed("1.5") &&
                                     notParsed("12a") && notParsed(" 1") && notParsed("2147483648") &&
                                     notParsed("-2147483649") && notParsed("99999999999999999999"));

    check("klasifikasi karakter", strIsDigit('5') && !strIsDigit('a') && strIsLower('a') && !strIsLower('A') &&
                                      strIsAlpha('Z') && strIsAlnum('9') && !strIsAlnum('_') && strIsSpace('\n'));
    check("strToLower", strToLower('Q') == 'q' && strToLower('q') == 'q' && strToLower('1') == '1');

    return failures == 0 ? 0 : 1;
}
