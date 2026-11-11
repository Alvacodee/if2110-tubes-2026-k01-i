// BELUM DIIMPLEMENTASIKAN: skeleton. Wajib diisi PIC WP2 (Dylan).
#include "core/page.h"

#include <stddef.h>
#include <stdlib.h>

struct PageStore {
    int count; // TODO: ganti dengan ADT Tree dari header/adt/tree.h
};

PageStore *pageStoreCreate(void) {
    // TODO: siapkan tree kosong dengan P0 (Workspace) sebagai akar
    PageStore *store = malloc(sizeof(PageStore));
    if (store != NULL) {
        store->count = 0;
    }
    return store;
}

void pageStoreDestroy(PageStore *store) {
    // TODO: bebaskan seluruh node beserta judulnya
    free(store);
}

int pageStoreCount(const PageStore *store) {
    return store->count;
}

bool pageExists(const PageStore *store, int pageId) {
    // TODO
    (void)store;
    (void)pageId;
    return false;
}

const char *pageGetTitle(const PageStore *store, int pageId) {
    // TODO
    (void)store;
    (void)pageId;
    return NULL;
}

int pageGetParent(const PageStore *store, int pageId) {
    // TODO
    (void)store;
    (void)pageId;
    return -1;
}

Status pageAdd(PageStore *store, int pageId, int parentId, const char *title) {
    // TODO: tolak judul kosong, parent yang tidak ada, dan pageId yang sudah dipakai.
    // Simpan salinan judul, sisipkan sebagai anak parent dengan urutan ID menaik.
    (void)store;
    (void)pageId;
    (void)parentId;
    (void)title;
    return STATUS_NOT_FOUND;
}

void pageForEach(const PageStore *store, PageVisitor visitor, void *context) {
    // TODO
    (void)store;
    (void)visitor;
    (void)context;
}

Status pageForEachInSubtree(const PageStore *store, int pageId, PageVisitor visitor, void *context) {
    // TODO: wajib rekursif (F03)
    (void)store;
    (void)pageId;
    (void)visitor;
    (void)context;
    return STATUS_NOT_FOUND;
}

Status pageSetTitle(PageStore *store, int pageId, const char *title) {
    // TODO: P0 tidak boleh diubah, judul tidak boleh kosong
    (void)store;
    (void)pageId;
    (void)title;
    return STATUS_NOT_FOUND;
}

Status pageMove(PageStore *store, int pageId, int newParentId) {
    // TODO: tolak P0, parent yang tidak ada, dan parent di dalam subtree pageId (STATUS_CYCLE)
    (void)store;
    (void)pageId;
    (void)newParentId;
    return STATUS_NOT_FOUND;
}

int pageSubtreeDepth(const PageStore *store, int pageId) {
    // TODO: rekursif, banyak hubungan parent-child terpanjang di bawah pageId
    (void)store;
    (void)pageId;
    return 0;
}

Status pageDeleteSubtree(PageStore *store, int pageId) {
    // TODO: P0 tidak boleh dihapus. Blok, link, dan tag dibersihkan dulu oleh cmd_page.
    (void)store;
    (void)pageId;
    return STATUS_NOT_FOUND;
}
