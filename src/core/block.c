#include "core/block.h"

#include "adt/list_berkait.h"
#include "utils/str.h"
#include <stddef.h>
#include <stdlib.h>

struct BlockStore {
    LinkedList list;
};

static void freeBlock(Block *b) {
    free(b->text);
    free(b);
}

static Block *findBlockMutable(const BlockStore *store, int blockId) {
    ListAddress curr = store->list;
    while (!listIsEmpty(curr)) {
        Block *b = INFO(curr);
        if (b->id == blockId) {
            return b;
        }
        curr = NEXT(curr);
    }
    return NULL;
}

static int findBlockIndex(const BlockStore *store, int blockId, Block **outBlock) {
    ListAddress curr = store->list;
    int listIdx = 0;
    while (!listIsEmpty(curr)) {
        Block *b = INFO(curr);
        if (b->id == blockId) {
            if (outBlock != NULL) {
                *outBlock = b;
            }
            return listIdx;
        }
        listIdx += 1;
        curr = NEXT(curr);
    }
    return -1;
}

static void insertBlockInPageAt(BlockStore *store, Block *block, int position, int pageBlockCount) {
    if (position == pageBlockCount + 1) {
        listInsertLast(&store->list, block);
        return;
    }

    ListAddress curr = store->list;
    int listIdx = 0;
    int pagePos = 0;
    while (!listIsEmpty(curr)) {
        Block *b = INFO(curr);
        if (b->pageId == block->pageId) {
            pagePos += 1;
            if (pagePos == position) {
                listInsertAt(&store->list, block, listIdx);
                return;
            }
        }
        listIdx += 1;
        curr = NEXT(curr);
    }

    listInsertLast(&store->list, block);
}

BlockStore *blockStoreCreate(void) {
    BlockStore *store = malloc(sizeof(BlockStore));
    if (store != NULL) {
        store->list = listCreate();
    }
    return store;
}

void blockStoreDestroy(BlockStore *store) {
    while (!listIsEmpty(store->list)) {
        freeBlock(listDeleteFirst(&store->list));
    }

    free(store);
}

int blockStoreCount(const BlockStore *store) {
    return listLength(store->list);
}

Status blockInsert(BlockStore *store, int blockId, int pageId, int position, BlockType type,
                   const char *text, bool checked) {
    if (text == NULL || strLength(text) == 0 || pageId <= 0 || blockId <= 0) {
        return STATUS_INVALID;
    }
    if (type != BLOCK_TEXT && type != BLOCK_CHECK) {
        return STATUS_INVALID;
    }

    if (blockFind(store, blockId) != NULL) {
        return STATUS_DUPLICATE;
    }

    int n = blockCountInPage(store, pageId);
    if (position < 1 || position > n + 1) {
        return STATUS_OUT_OF_RANGE;
    }

    Block *b = malloc(sizeof(Block));
    char *copy = strDuplicate(text);

    if (b == NULL || copy == NULL) {
        free(b);
        free(copy);
        return STATUS_NO_MEMORY;
    }

    b->id = blockId;
    b->type = type;
    b->pageId = pageId;
    b->text = copy;
    b->checked = (type == BLOCK_CHECK) ? checked : false;

    insertBlockInPageAt(store, b, position, n);
    return STATUS_OK;
}

int blockCountInPage(const BlockStore *store, int pageId) {
    ListAddress curr = store->list;
    int count = 0;

    while (!listIsEmpty(curr)) {
        Block *b = INFO(curr);
        if (b->pageId == pageId) {
            count += 1;
        }
        curr = NEXT(curr);
    }

    return count;
}

void blockForEachInPage(const BlockStore *store, int pageId, BlockVisitor visitor, void *context) {
    ListAddress curr = store->list;
    int pos = 0;

    while (!listIsEmpty(curr)) {
        Block *b = INFO(curr);
        if (b->pageId == pageId) {
            pos += 1;
            visitor(b, pos, context);
        }
        curr = NEXT(curr);
    }
}

void blockForEach(const BlockStore *store, BlockVisitor visitor, void *context) {
    ListAddress curr = store->list;
    while (!listIsEmpty(curr)) {
        Block *b = INFO(curr);

        int pos = 0;
        ListAddress scan = store->list;
        while (scan != curr) {
            Block *prev = INFO(scan);
            if (prev->pageId == b->pageId) {
                pos += 1;
            }
            scan = NEXT(scan);
        }
        pos += 1;

        visitor(b, pos, context);
        curr = NEXT(curr);
    }
}

const Block *blockFind(const BlockStore *store, int blockId) {
    return findBlockMutable(store, blockId);
}

void blockRemovePage(BlockStore *store, int pageId) {
    ListAddress curr = store->list;
    int idx = 0;
    while (!listIsEmpty(curr)) {
        Block *b = INFO(curr);
        curr = NEXT(curr);
        if (b->pageId == pageId) {
            freeBlock(listDeleteAt(&store->list, idx));
        } else {
            idx += 1;
        }
    }
}

Status blockEditText(BlockStore *store, int blockId, const char *text) {
    if (text == NULL || strLength(text) == 0) {
        return STATUS_INVALID;
    }

    Block *b = findBlockMutable(store, blockId);
    if (b == NULL) {
        return STATUS_NOT_FOUND;
    }

    char *copy = strDuplicate(text);
    if (copy == NULL) {
        return STATUS_NO_MEMORY;
    }
    free(b->text);
    b->text = copy;
    return STATUS_OK;
}

Status blockMove(BlockStore *store, int blockId, int newPosition) {
    Block *target = NULL;
    int listIdx = findBlockIndex(store, blockId, &target);
    if (listIdx < 0) {
        return STATUS_NOT_FOUND;
    }

    int n = blockCountInPage(store, target->pageId);
    if (newPosition < 1 || newPosition > n) {
        return STATUS_OUT_OF_RANGE;
    }

    Block *moved = listDeleteAt(&store->list, listIdx);
    insertBlockInPageAt(store, moved, newPosition, n - 1);
    return STATUS_OK;
}

Status blockDelete(BlockStore *store, int blockId) {
    int listIdx = findBlockIndex(store, blockId, NULL);
    if (listIdx < 0) {
        return STATUS_NOT_FOUND;
    }

    freeBlock(listDeleteAt(&store->list, listIdx));
    return STATUS_OK;
}

Status blockSetChecked(BlockStore *store, int blockId, bool checked) {
    Block *b = findBlockMutable(store, blockId);
    if (b == NULL) {
        return STATUS_NOT_FOUND;
    }
    if (b->type == BLOCK_TEXT) {
        return STATUS_NOT_ALLOWED;
    }

    b->checked = checked;
    return STATUS_OK;
}
