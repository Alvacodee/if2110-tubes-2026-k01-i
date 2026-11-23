#include "utils/str.h"

#include <stdint.h>
#include <stdlib.h>

size_t strLength(const char *text) {
    size_t length = 0;
    while (text[length] != '\0') {
        length++;
    }
    return length;
}

bool strCopy(char *dest, size_t destSize, const char *source) {
    if (destSize == 0) {
        return false;
    }

    size_t i = 0;
    while (source[i] != '\0' && i < destSize - 1) {
        dest[i] = source[i];
        i++;
    }
    dest[i] = '\0';
    return source[i] == '\0';
}

char *strDuplicate(const char *text) {
    size_t size = strLength(text) + 1;
    char *copy = malloc(size);
    if (copy != NULL) {
        strCopy(copy, size, text);
    }
    return copy;
}

int strCompare(const char *a, const char *b) {
    size_t i = 0;
    while (a[i] != '\0' && a[i] == b[i]) {
        i++;
    }
    return (unsigned char)a[i] - (unsigned char)b[i];
}

int strCompareIgnoreCase(const char *a, const char *b) {
    size_t i = 0;
    while (a[i] != '\0' && strToLower(a[i]) == strToLower(b[i])) {
        i++;
    }
    return (unsigned char)strToLower(a[i]) - (unsigned char)strToLower(b[i]);
}

bool strEquals(const char *a, const char *b) {
    return strCompare(a, b) == 0;
}

bool strEqualsIgnoreCase(const char *a, const char *b) {
    return strCompareIgnoreCase(a, b) == 0;
}

bool strContainsIgnoreCase(const char *text, const char *needle) {
    for (size_t start = 0;; start++) {
        size_t i = 0;
        while (needle[i] != '\0' && text[start + i] != '\0' &&
               strToLower(text[start + i]) == strToLower(needle[i])) {
            i++;
        }
        if (needle[i] == '\0') {
            return true;
        }
        if (text[start] == '\0') {
            return false;
        }
    }
}

bool strParseInt(const char *text, int *out) {
    size_t i = 0;
    bool negative = text[0] == '-';
    if (negative) {
        i = 1;
    }
    if (text[i] == '\0') {
        return false;
    }

    int64_t limit = negative ? -(int64_t)INT32_MIN : INT32_MAX;
    int64_t value = 0;
    while (text[i] != '\0') {
        if (!strIsDigit(text[i])) {
            return false;
        }
        value = value * 10 + (text[i] - '0');
        if (value > limit) {
            return false;
        }
        i++;
    }

    *out = (int)(negative ? -value : value);
    return true;
}

bool strIsDigit(char c) {
    return c >= '0' && c <= '9';
}

bool strIsLower(char c) {
    return c >= 'a' && c <= 'z';
}

bool strIsAlpha(char c) {
    return strIsLower(c) || (c >= 'A' && c <= 'Z');
}

bool strIsAlnum(char c) {
    return strIsAlpha(c) || strIsDigit(c);
}

bool strIsSpace(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v' || c == '\f';
}

char strToLower(char c) {
    if (c >= 'A' && c <= 'Z') {
        return (char)(c - 'A' + 'a');
    }
    return c;
}
