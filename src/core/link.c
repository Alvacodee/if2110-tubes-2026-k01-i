// BELUM DIIMPLEMENTASIKAN: stub agar build jalan. Wajib diganti PIC WP4 (Chatima).
#include "core/link.h"

#include <stdlib.h>

struct LinkGraph {
    int count;
};

LinkGraph *linkGraphCreate(void) {
    LinkGraph *store = malloc(sizeof(LinkGraph));
    if (store != NULL) {
        store->count = 0;
    }
    return store;
}

void linkGraphDestroy(LinkGraph *store) {
    free(store);
}
