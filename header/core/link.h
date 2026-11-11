#ifndef CORE_LINK_H
#define CORE_LINK_H

#include "core/status.h"

typedef struct LinkGraph LinkGraph;

typedef void (*LinkVisitor)(int sourceId, int targetId, void *context);
typedef void (*LinkPageVisitor)(int pageId, void *context);

// Dipakai modul lain, ubah lewat diskusi

LinkGraph *linkGraphCreate(void);
void linkGraphDestroy(LinkGraph *graph);

// Untuk LINK dan LOAD. Keberadaan halaman dicek pemanggil.
Status linkAdd(LinkGraph *graph, int sourceId, int targetId);

void linkForEach(const LinkGraph *graph, LinkVisitor visitor, void *context);
void linkRemovePage(LinkGraph *graph, int pageId);

// Untuk WP4, boleh diubah

Status linkRemove(LinkGraph *graph, int sourceId, int targetId);
void linkForEachTarget(const LinkGraph *graph, int sourceId, LinkPageVisitor visitor, void *context);
void linkForEachSource(const LinkGraph *graph, int targetId, LinkPageVisitor visitor, void *context);

// B05: jumlah halaman pada jalur (0 kalau tidak ada jalur). *path hasil malloc, wajib di-free.
int linkShortestPath(const LinkGraph *graph, int sourceId, int targetId, int **path);

#endif
