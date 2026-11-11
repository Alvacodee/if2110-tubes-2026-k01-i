// BELUM DIIMPLEMENTASIKAN: stub agar build jalan. Wajib diganti PIC WP3 (Hugo).
#include "core/block.h"

#include <stdlib.h>

struct BlockStore {
    int count;
};

BlockStore *blockStoreCreate(void) {
    BlockStore *store = malloc(sizeof(BlockStore));
    if (store != NULL) {
        store->count = 0;
    }
    return store;
}

void blockStoreDestroy(BlockStore *store) {
    free(store);
}

int blockStoreCount(const BlockStore *store) {
    return store->count;
}
