#ifndef UTILS_STR_H
#define UTILS_STR_H

#include <stdbool.h>
#include <stddef.h>

size_t strLength(const char *text);

// false kalau source tidak muat di destSize (dest tetap berakhiran '\0')
bool strCopy(char *dest, size_t destSize, const char *source);

// Hasilnya wajib di-free, NULL kalau malloc gagal
char *strDuplicate(const char *text);

// Negatif jika a < b, 0 jika sama, positif jika a > b
int strCompare(const char *a, const char *b);
int strCompareIgnoreCase(const char *a, const char *b);

bool strEquals(const char *a, const char *b);
bool strEqualsIgnoreCase(const char *a, const char *b);
bool strContainsIgnoreCase(const char *text, const char *needle);

// false kalau bukan bilangan bulat atau di luar rentang int
bool strParseInt(const char *text, int *out);

bool strIsDigit(char c);
bool strIsLower(char c);
bool strIsAlpha(char c);
bool strIsAlnum(char c);
bool strIsSpace(char c);
char strToLower(char c);

#endif
