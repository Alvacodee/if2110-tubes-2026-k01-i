#ifndef CORE_BLOCK_H
#define CORE_BLOCK_H

#include <stdbool.h>

#include "core/status.h"

typedef struct BlockStore BlockStore;

typedef enum {
    BLOCK_TEXT,
    BLOCK_CHECK
} BlockType;

typedef struct {
    int id;
    int pageId;
    BlockType type;
    char *text;
    bool checked;
} Block;

// position dimulai dari 1
typedef void (*BlockVisitor)(const Block *block, int position, void *context);

// Dipakai modul lain, ubah lewat diskusi

BlockStore *blockStoreCreate(void);
void blockStoreDestroy(BlockStore *store);
int blockStoreCount(const BlockStore *store);

// Untuk BLOCKADD dan LOAD. position 1 sampai n+1, teks tidak kosong. Keberadaan halaman dicek pemanggil.
Status blockInsert(BlockStore *store, int blockId, int pageId, int position, BlockType type,
                   const char *text, bool checked);

int blockCountInPage(const BlockStore *store, int pageId);
void blockForEachInPage(const BlockStore *store, int pageId, BlockVisitor visitor, void *context);
void blockForEach(const BlockStore *store, BlockVisitor visitor, void *context);
const Block *blockFind(const BlockStore *store, int blockId);
void blockRemovePage(BlockStore *store, int pageId);

// Untuk WP3, boleh diubah

Status blockEditText(BlockStore *store, int blockId, const char *text);
Status blockMove(BlockStore *store, int blockId, int newPosition);
Status blockDelete(BlockStore *store, int blockId);
Status blockSetChecked(BlockStore *store, int blockId, bool checked);

#endif
