#include <stdio.h>

#include "adt/stack.h"

static int failures = 0;

static void check(const char *name, bool passed) {
    printf("[%s] %s\n", passed ? "OK" : "GAGAL", name);
    if (!passed) {
        failures++;
    }
}

int main(void) {
    int a = 10, b = 20, c = 30;

    Stack s = stackCreate();
    check("stack baru kosong dan panjang 0", stackIsEmpty(s) && stackLength(s) == 0);
    check("pop dan getInfo pada stack kosong mengembalikan NULL",
          stackPop(&s) == NULL && stackGetInfo(s) == NULL);

    stackPush(&s, &a);
    check("push satu elemen", !stackIsEmpty(s) && stackLength(s) == 1 && stackGetInfo(s) == &a);

    stackPush(&s, &b);
    stackPush(&s, &c);
    check("push beberapa elemen (LIFO)", stackLength(s) == 3 && stackGetInfo(s) == &c);

    int *p1 = stackPop(&s);
    check("pop elemen teratas pertama", p1 == &c && stackLength(s) == 2 && stackGetInfo(s) == &b);

    int *p2 = stackPop(&s);
    check("pop elemen kedua", p2 == &b && stackLength(s) == 1 && stackGetInfo(s) == &a);

    int *p3 = stackPop(&s);
    check("pop elemen terakhir sampai kosong",
          p3 == &a && stackIsEmpty(s) && stackLength(s) == 0 && stackGetInfo(s) == NULL);

    check("pop lagi saat kosong mengembalikan NULL", stackPop(&s) == NULL);

    return failures == 0 ? 0 : 1;
}
