#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include "core/link.h"
#include "adt/graph.h"
#include "adt/id.h"
// Include queue kalau mau implementasi BFS.

struct LinkGraph {
    Graph *graph;
};

//Include struct dan static BFS di sini nanti.

LinkGraph *linkGraphCreate(void) {
    LinkGraph *lg = malloc(sizeof(LinkGraph));
    if (lg == NULL) {
        return NULL;
    }
    lg->graph = graphCreate();
    if (lg->graph == NULL) {
        free(lg);
        return NULL;
    }
    return lg;
}

void linkGraphDestroy(LinkGraph *graph) {
    if (graph == NULL) {
        return;
    }
    graphDestroy(graph->graph);
    free(graph);
}

Status linkAdd(LinkGraph *graph, int sourceId, int targetId) {
    if (graph == NULL || sourceId < 0 || targetId < 0) {
        return STATUS_INVALID;
    }
    if (sourceId == ROOT_PAGE_ID || targetId == ROOT_PAGE_ID || sourceId == targetId) {
        return STATUS_NOT_ALLOWED;
    }
    if (graphHasEdge(graph->graph, sourceId, targetId)) {
        return STATUS_DUPLICATE;
    }
    if (!graphAddEdge(graph->graph, sourceId, targetId)) {
        return STATUS_NO_MEMORY;
    }
    return STATUS_OK;
}

void linkForEach(const LinkGraph *graph, LinkVisitor visitor, void *context) {
    if (graph == NULL) {
        return;
    }
    graphForEachEdge(graph->graph, visitor, context);
}

void linkRemovePage(LinkGraph *graph, int pageId) {
    if (graph == NULL) {
        return;
    }
    graphRemoveVertex(graph->graph, pageId);
}

Status linkRemove(LinkGraph *graph, int sourceId, int targetId) {
    if (graph == NULL) {
        return STATUS_INVALID;
    }
    if (!graphRemoveEdge(graph->graph, sourceId, targetId)) {
        return STATUS_NOT_FOUND;
    }
    return STATUS_OK;
}

void linkForEachTarget(const LinkGraph *graph, int sourceId, LinkPageVisitor visitor, void *context) {
    if (graph == NULL) {
        return;
    }
    graphForEachNeighbor(graph->graph, sourceId, visitor, context);
}

void linkForEachSource(const LinkGraph *graph, int targetId, LinkPageVisitor visitor, void *context) {
    if (graph == NULL) {
        return;
    }
    graphForEachIncoming(graph->graph, targetId, visitor, context);
}

int linkShortestPath(const LinkGraph *graph, int sourceId, int targetId, int **path) {
    // TODO: BFS dengan ADT Queue, tetangga dikunjungi urut ID menaik
    (void)graph;
    (void)sourceId;
    (void)targetId;
    *path = NULL;
    return 0;
}
