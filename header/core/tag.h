#ifndef CORE_TAG_H
#define CORE_TAG_H

#include <stdbool.h>

#include "core/status.h"

typedef struct TagStore TagStore;

typedef void (*TagVisitor)(int tagId, const char *name, void *context);
typedef void (*TagRelationVisitor)(int pageId, int tagId, void *context);

// Dipakai modul lain, ubah lewat diskusi

TagStore *tagStoreCreate(void);
void tagStoreDestroy(TagStore *store);
int tagStoreCount(const TagStore *store);

// Untuk TAGADD dan LOAD. Nama unik, hanya huruf kecil, angka, '_', dan '-'.
Status tagCreate(TagStore *store, int tagId, const char *name);

// Untuk TAG dan LOAD. Keberadaan halaman dicek pemanggil.
Status tagAttach(TagStore *store, int pageId, int tagId);

// Katalog urut ID menaik
void tagForEach(const TagStore *store, TagVisitor visitor, void *context);

// Tag milik pageId, urut nama
void tagForEachOfPage(const TagStore *store, int pageId, TagVisitor visitor, void *context);

void tagForEachRelation(const TagStore *store, TagRelationVisitor visitor, void *context);
void tagRemovePage(TagStore *store, int pageId);

// Untuk WP5, boleh diubah

Status tagDelete(TagStore *store, int tagId);
Status tagDetach(TagStore *store, int pageId, int tagId);

// NULL kalau tag tidak ada
const char *tagGetName(const TagStore *store, int tagId);

// 0 kalau tag tidak ada
int tagCountPages(const TagStore *store, int tagId);

// Halaman pemakai tagId, urut ID halaman menaik
void tagForEachPageOfTag(const TagStore *store, int tagId, TagRelationVisitor visitor, void *context);

// Katalog urut nama (TAGLIST)
void tagForEachByName(const TagStore *store, TagVisitor visitor, void *context);

// Nama hanya huruf kecil, angka, '_', dan '-', tidak kosong
bool tagIsValidName(const char *name);

#endif
