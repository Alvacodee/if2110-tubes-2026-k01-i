#ifndef CORE_TAG_H
#define CORE_TAG_H

typedef struct TagStore TagStore;

TagStore *tagStoreCreate(void);
void tagStoreDestroy(TagStore *store);
int tagStoreCount(const TagStore *store);

#endif
