// BELUM DIIMPLEMENTASIKAN: stub agar build jalan. Wajib diganti PIC WP5 (Fauzi).
#include "core/tag.h"

#include <stdlib.h>

struct TagStore {
    int count;
};

TagStore *tagStoreCreate(void) {
    TagStore *store = malloc(sizeof(TagStore));
    if (store != NULL) {
        store->count = 0;
    }
    return store;
}

void tagStoreDestroy(TagStore *store) {
    free(store);
}

int tagStoreCount(const TagStore *store) {
    return store->count;
}
