// BELUM DIIMPLEMENTASIKAN: stub agar build jalan. Wajib diganti PIC WP2 (Dylan).
#include "core/page.h"

#include <stdlib.h>

struct PageStore {
    int count;
};

PageStore *pageStoreCreate(void) {
    PageStore *store = malloc(sizeof(PageStore));
    if (store != NULL) {
        store->count = 0;
    }
    return store;
}

void pageStoreDestroy(PageStore *store) {
    free(store);
}

int pageStoreCount(const PageStore *store) {
    return store->count;
}
