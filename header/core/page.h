#ifndef CORE_PAGE_H
#define CORE_PAGE_H

#include <stdbool.h>

#include "adt/tree.h"
#include "core/status.h"

typedef struct PageStore PageStore;

// depth dihitung dari halaman awal penelusuran (0)
typedef void (*PageVisitor)(int pageId, int depth, void *context);

// Dipakai modul lain, ubah lewat diskusi

PageStore *pageStoreCreate(void);
void pageStoreDestroy(PageStore *store);
int pageStoreCount(const PageStore *store);

// P0 tidak dianggap halaman
bool pageExists(const PageStore *store, int pageId);

// "Workspace" untuk P0, NULL kalau halaman tidak ada
const char *pageGetTitle(const PageStore *store, int pageId);

// -1 kalau halaman tidak ada atau P0
int pageGetParent(const PageStore *store, int pageId);

// Untuk PAGEADD dan LOAD. Parent harus P0 atau halaman yang sudah ada, judul tidak kosong.
Status pageAdd(PageStore *store, int pageId, int parentId, const char *title);

// Semua halaman urut ID menaik, tanpa P0. depth selalu 0.
void pageForEach(const PageStore *store, PageVisitor visitor, void *context);

// pageId sendiri (P0 juga) lalu seluruh subhalamannya, anak urut ID menaik
Status pageForEachInSubtree(const PageStore *store, int pageId, PageVisitor visitor, void *context);

// Untuk WP2, boleh diubah

// Akar tree (P0), dipakai cmd_page untuk lokasi dan subhalaman
TreeAddress pageStoreTree(const PageStore *store);

Status pageSetTitle(PageStore *store, int pageId, const char *title);
Status pageMove(PageStore *store, int pageId, int newParentId);
int pageSubtreeDepth(const PageStore *store, int pageId);
Status pageDeleteSubtree(PageStore *store, int pageId);

#endif
