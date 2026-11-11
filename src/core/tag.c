// BELUM DIIMPLEMENTASIKAN: skeleton. Wajib diisi PIC WP5 (Fauzi).
#include "core/tag.h"

#include <stddef.h>
#include <stdlib.h>

struct TagStore {
    int count; // TODO: ganti dengan ADT Multilist dari header/adt/multilist.h
};

TagStore *tagStoreCreate(void) {
    TagStore *store = malloc(sizeof(TagStore));
    if (store != NULL) {
        store->count = 0;
    }
    return store;
}

void tagStoreDestroy(TagStore *store) {
    // TODO: bebaskan katalog dan seluruh node relasi
    free(store);
}

int tagStoreCount(const TagStore *store) {
    return store->count;
}

Status tagCreate(TagStore *store, int tagId, const char *name) {
    // TODO: tolak nama tidak valid (STATUS_INVALID), nama atau tagId yang sudah ada (STATUS_DUPLICATE)
    (void)store;
    (void)tagId;
    (void)name;
    return STATUS_INVALID;
}

Status tagAttach(TagStore *store, int pageId, int tagId) {
    // TODO: tag harus ada, pasangan yang sama ditolak (STATUS_DUPLICATE)
    (void)store;
    (void)pageId;
    (void)tagId;
    return STATUS_NOT_FOUND;
}

void tagForEach(const TagStore *store, TagVisitor visitor, void *context) {
    // TODO
    (void)store;
    (void)visitor;
    (void)context;
}

void tagForEachOfPage(const TagStore *store, int pageId, TagVisitor visitor, void *context) {
    // TODO
    (void)store;
    (void)pageId;
    (void)visitor;
    (void)context;
}

void tagForEachRelation(const TagStore *store, TagRelationVisitor visitor, void *context) {
    // TODO
    (void)store;
    (void)visitor;
    (void)context;
}

void tagRemovePage(TagStore *store, int pageId) {
    // TODO: lepas semua tag dari pageId, tag tetap di katalog
    (void)store;
    (void)pageId;
}

Status tagDelete(TagStore *store, int tagId) {
    // TODO: hapus dari katalog sekaligus dari semua halaman
    (void)store;
    (void)tagId;
    return STATUS_NOT_FOUND;
}

Status tagDetach(TagStore *store, int pageId, int tagId) {
    // TODO
    (void)store;
    (void)pageId;
    (void)tagId;
    return STATUS_NOT_FOUND;
}

const char *tagGetName(const TagStore *store, int tagId) {
    // TODO
    (void)store;
    (void)tagId;
    return NULL;
}

int tagCountPages(const TagStore *store, int tagId) {
    // TODO
    (void)store;
    (void)tagId;
    return 0;
}

void tagForEachPageOfTag(const TagStore *store, int tagId, TagRelationVisitor visitor, void *context) {
    // TODO: urut ID halaman menaik
    (void)store;
    (void)tagId;
    (void)visitor;
    (void)context;
}
