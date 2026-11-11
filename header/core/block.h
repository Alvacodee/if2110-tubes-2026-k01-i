#ifndef CORE_BLOCK_H
#define CORE_BLOCK_H

typedef struct BlockStore BlockStore;

BlockStore *blockStoreCreate(void);
void blockStoreDestroy(BlockStore *store);
int blockStoreCount(const BlockStore *store);

#endif
