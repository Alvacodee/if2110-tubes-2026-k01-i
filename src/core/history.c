// BELUM DIIMPLEMENTASIKAN: skeleton. Wajib diisi PIC WP3 (Hugo).
#include "core/history.h"

#include <stdlib.h>

struct History {
    int count; // TODO: ganti dengan dua ADT Stack (undo dan redo) dari header/adt/stack.h
};

History *historyCreate(void) {
    History *history = malloc(sizeof(History));
    if (history != NULL) {
        history->count = 0;
    }
    return history;
}

void historyDestroy(History *history) {
    // TODO: bebaskan isi kedua stack
    free(history);
}

void historyClear(History *history) {
    // TODO: kosongkan kedua stack
    history->count = 0;
}
