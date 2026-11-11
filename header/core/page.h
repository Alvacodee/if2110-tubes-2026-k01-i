#ifndef CORE_PAGE_H
#define CORE_PAGE_H

typedef struct PageStore PageStore;

PageStore *pageStoreCreate(void);
void pageStoreDestroy(PageStore *store);
int pageStoreCount(const PageStore *store);

#endif
