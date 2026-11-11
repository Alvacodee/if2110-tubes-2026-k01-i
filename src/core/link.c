// BELUM DIIMPLEMENTASIKAN: skeleton. Wajib diisi PIC WP4 (Chatima).
#include "core/link.h"

#include <stddef.h>
#include <stdlib.h>

struct LinkGraph {
    int count; // TODO: ganti dengan ADT Graph dari header/adt/graph.h
};

LinkGraph *linkGraphCreate(void) {
    LinkGraph *graph = malloc(sizeof(LinkGraph));
    if (graph != NULL) {
        graph->count = 0;
    }
    return graph;
}

void linkGraphDestroy(LinkGraph *graph) {
    // TODO: bebaskan seluruh simpul dan sisi
    free(graph);
}

Status linkAdd(LinkGraph *graph, int sourceId, int targetId) {
    // TODO: tolak link ke diri sendiri (STATUS_NOT_ALLOWED) dan link yang sudah ada (STATUS_DUPLICATE)
    (void)graph;
    (void)sourceId;
    (void)targetId;
    return STATUS_NOT_FOUND;
}

void linkForEach(const LinkGraph *graph, LinkVisitor visitor, void *context) {
    // TODO
    (void)graph;
    (void)visitor;
    (void)context;
}

void linkRemovePage(LinkGraph *graph, int pageId) {
    // TODO: hapus semua link dari dan ke pageId
    (void)graph;
    (void)pageId;
}

Status linkRemove(LinkGraph *graph, int sourceId, int targetId) {
    // TODO
    (void)graph;
    (void)sourceId;
    (void)targetId;
    return STATUS_NOT_FOUND;
}

void linkForEachTarget(const LinkGraph *graph, int sourceId, LinkPageVisitor visitor, void *context) {
    // TODO: urut ID menaik
    (void)graph;
    (void)sourceId;
    (void)visitor;
    (void)context;
}

void linkForEachSource(const LinkGraph *graph, int targetId, LinkPageVisitor visitor, void *context) {
    // TODO: urut ID menaik
    (void)graph;
    (void)targetId;
    (void)visitor;
    (void)context;
}

int linkShortestPath(const LinkGraph *graph, int sourceId, int targetId, int **path) {
    // TODO: BFS dengan ADT Queue, tetangga dikunjungi urut ID menaik
    (void)graph;
    (void)sourceId;
    (void)targetId;
    *path = NULL;
    return 0;
}
