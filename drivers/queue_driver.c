#include <stdio.h>
#include <stdlib.h>

#include "adt/queue.h"

static int failures = 0;

static void check(const char *name, bool passed) {
    printf("[%s] %s\n", passed ? "OK" : "GAGAL", name);
    if (!passed) {
        failures++;
    }
}

int main(void) {
    // Test inisialisasi queue
    Queue *q = queueCreate();
    check("queueCreate", q != NULL);
    check("queue awal kosong", queueIsEmpty(q) && queueSize(q) == 0);

    // Test kasus gagal: dequeue pada queue kosong
    int out = -1;
    check("dequeue queue kosong gagal", !queueDequeue(q, &out) && out == -1);

    // Test enqueue dan urutan FIFO
    check("enqueue 10", queueEnqueue(q, 10));
    check("enqueue 20", queueEnqueue(q, 20));
    check("enqueue 30", queueEnqueue(q, 30));
    check("size menjadi 3 dan tidak kosong", !queueIsEmpty(q) && queueSize(q) == 3);

    check("dequeue pertama = 10", queueDequeue(q, &out) && out == 10 && queueSize(q) == 2);
    check("dequeue kedua = 20", queueDequeue(q, &out) && out == 20 && queueSize(q) == 1);
    check("dequeue ketiga = 30", queueDequeue(q, &out) && out == 30 && queueSize(q) == 0);
    check("queue kembali kosong setelah semua di-dequeue", queueIsEmpty(q));

    // Test re-enqueue setelah dikosongkan total (memastikan pointer front & rear ter-reset)
    check("enqueue ulang 99", queueEnqueue(q, 99));
    check("enqueue ulang 100", queueEnqueue(q, 100));
    check("dequeue dengan outValue NULL", queueDequeue(q, NULL) && queueSize(q) == 1);
    check("dequeue elemen tersisa = 100", queueDequeue(q, &out) && out == 100 && queueIsEmpty(q));

    // Test keamanan parameter NULL
    check("operasi pada NULL aman",
          queueIsEmpty(NULL) && queueSize(NULL) == 0 &&
          !queueEnqueue(NULL, 5) && !queueDequeue(NULL, &out));
    queueDestroy(NULL);

    // Test destroy saat queue masih berisi (simulasi early exit pada BFS)
    queueEnqueue(q, 1);
    queueEnqueue(q, 2);
    queueEnqueue(q, 3);
    queueDestroy(q);
    check("queueDestroy pada queue berisi tanpa segfault", true);

    return failures == 0 ? 0 : 1;
}