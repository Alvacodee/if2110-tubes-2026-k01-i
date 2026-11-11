// BELUM DIIMPLEMENTASIKAN: stub agar build jalan. Wajib diganti PIC WP3 (Hugo).
#include "core/history.h"

#include <stdlib.h>

struct History {
    int count;
};

History *historyCreate(void) {
    History *store = malloc(sizeof(History));
    if (store != NULL) {
        store->count = 0;
    }
    return store;
}

void historyDestroy(History *store) {
    free(store);
}

void historyClear(History *history) {
    history->count = 0;
}
