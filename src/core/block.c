// BELUM DIIMPLEMENTASIKAN: skeleton. Wajib diisi PIC WP3 (Hugo).
#include "core/block.h"

#include <stddef.h>
#include <stdlib.h>

struct BlockStore {
    int count; // TODO: ganti dengan ADT List Berkait dari header/adt/list_berkait.h
};

BlockStore *blockStoreCreate(void) {
    BlockStore *store = malloc(sizeof(BlockStore));
    if (store != NULL) {
        store->count = 0;
    }
    return store;
}

void blockStoreDestroy(BlockStore *store) {
    // TODO: bebaskan seluruh blok beserta teksnya
    free(store);
}

int blockStoreCount(const BlockStore *store) {
    return store->count;
}

Status blockInsert(BlockStore *store, int blockId, int pageId, int position, BlockType type,
                   const char *text, bool checked) {
    // TODO: tolak posisi di luar 1..n+1, teks kosong, dan blockId yang sudah dipakai.
    // Simpan salinan teks; blok TEXT selalu checked false.
    (void)store;
    (void)blockId;
    (void)pageId;
    (void)position;
    (void)type;
    (void)text;
    (void)checked;
    return STATUS_INVALID;
}

int blockCountInPage(const BlockStore *store, int pageId) {
    // TODO
    (void)store;
    (void)pageId;
    return 0;
}

void blockForEachInPage(const BlockStore *store, int pageId, BlockVisitor visitor, void *context) {
    // TODO: urut posisi
    (void)store;
    (void)pageId;
    (void)visitor;
    (void)context;
}

void blockForEach(const BlockStore *store, BlockVisitor visitor, void *context) {
    // TODO
    (void)store;
    (void)visitor;
    (void)context;
}

const Block *blockFind(const BlockStore *store, int blockId) {
    // TODO
    (void)store;
    (void)blockId;
    return NULL;
}

void blockRemovePage(BlockStore *store, int pageId) {
    // TODO: hapus semua blok milik pageId
    (void)store;
    (void)pageId;
}

Status blockEditText(BlockStore *store, int blockId, const char *text) {
    // TODO: hanya teks yang berubah, bukan tipe atau status
    (void)store;
    (void)blockId;
    (void)text;
    return STATUS_NOT_FOUND;
}

Status blockMove(BlockStore *store, int blockId, int newPosition) {
    // TODO: posisi 1..n pada halaman yang sama, posisi lain kembali berurutan
    (void)store;
    (void)blockId;
    (void)newPosition;
    return STATUS_NOT_FOUND;
}

Status blockDelete(BlockStore *store, int blockId) {
    // TODO
    (void)store;
    (void)blockId;
    return STATUS_NOT_FOUND;
}

Status blockSetChecked(BlockStore *store, int blockId, bool checked) {
    // TODO: blok TEXT ditolak dengan STATUS_NOT_ALLOWED
    (void)store;
    (void)blockId;
    (void)checked;
    return STATUS_NOT_FOUND;
}
