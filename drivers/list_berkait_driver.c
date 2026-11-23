#include <stdio.h>

#include "adt/list_berkait.h"

static int failures = 0;

static void check(const char *name, bool passed) {
    printf("[%s] %s\n", passed ? "OK" : "GAGAL", name);
    if (!passed) {
        failures++;
    }
}

static bool matchesOrder(LinkedList l, const int *expected, int count) {
    if (listLength(l) != count) {
        return false;
    }
    ListAddress curr = l;
    for (int i = 0; i < count; i++) {
        if (curr == NULL || *(int *)INFO(curr) != expected[i]) {
            return false;
        }
        curr = NEXT(curr);
    }
    return curr == NULL;
}

int main(void) {
    int a = 10, b = 20, c = 30, d = 40, e = 50;

    LinkedList l = listCreate();
    check("list baru kosong dan panjang 0", listIsEmpty(l) && listLength(l) == 0);

    check("delete pada list kosong mengembalikan NULL",
          listDeleteFirst(&l) == NULL && listDeleteLast(&l) == NULL && listDeleteAt(&l, 0) == NULL);

    listInsertFirst(&l, &b);
    listInsertFirst(&l, &a);
    listInsertLast(&l, &d);
    const int exp1[] = {10, 20, 40};
    check("insertFirst dan insertLast", !listIsEmpty(l) && matchesOrder(l, exp1, 3));

    listInsertAt(&l, &c, 2);
    listInsertAt(&l, &e, 4);
    const int exp2[] = {10, 20, 30, 40, 50};
    check("insertAt di tengah dan di akhir", matchesOrder(l, exp2, 5));

    listInsertAt(&l, &a, -1);
    listInsertAt(&l, &a, 6);
    check("insertAt posisi di luar rentang diabaikan", matchesOrder(l, exp2, 5));

    check("deleteAt posisi di luar rentang mengembalikan NULL",
          listDeleteAt(&l, -1) == NULL && listDeleteAt(&l, 5) == NULL && matchesOrder(l, exp2, 5));

    int *removedMid = listDeleteAt(&l, 2);
    const int exp3[] = {10, 20, 40, 50};
    check("deleteAt di tengah", removedMid == &c && matchesOrder(l, exp3, 4));

    int *removedFirst = listDeleteFirst(&l);
    const int exp4[] = {20, 40, 50};
    check("deleteFirst", removedFirst == &a && matchesOrder(l, exp4, 3));

    int *removedLast = listDeleteLast(&l);
    const int exp5[] = {20, 40};
    check("deleteLast", removedLast == &e && matchesOrder(l, exp5, 2));

    int *removedAt0 = listDeleteAt(&l, 0);
    int *removedSingleLast = listDeleteLast(&l);
    check("delete sampai list kembali kosong",
          removedAt0 == &b && removedSingleLast == &d && listIsEmpty(l) && listLength(l) == 0);

    return failures == 0 ? 0 : 1;
}
