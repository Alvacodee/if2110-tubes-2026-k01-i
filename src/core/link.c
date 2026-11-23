#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include "core/link.h"
#include "adt/graph.h"
#include "adt/id.h"
#include "adt/queue.h"

struct LinkGraph {
    Graph *graph;
};

// Node internal untuk menyimpan riwayat kunjungan dan parent tiap halaman saat BFS
typedef struct BfsNode {
    int id;
    int parent;
    struct BfsNode *next;
} BfsNode;

// Konteks yang diteruskan ke visitor tetangga saat BFS berjalan
typedef struct {
    Queue *queue;
    BfsNode *visited;
    int currId;
    int targetId;
    bool found;
    bool oom;
} BfsContext;

static bool bfsIsVisited(const BfsNode *head, int id) {
    const BfsNode *curr = head;
    while (curr != NULL) {
        if (curr->id == id) {
            return true;
        }
        curr = curr->next;
    }
    return false;
}

static int bfsGetParent(const BfsNode *head, int id) {
    const BfsNode *curr = head;
    while (curr != NULL) {
        if (curr->id == id) {
            return curr->parent;
        }
        curr = curr->next;
    }
    return -1;
}

static bool bfsMarkVisited(BfsNode **head, int id, int parent) {
    BfsNode *node = malloc(sizeof(BfsNode));
    if (node == NULL) {
        return false;
    }
    node->id = id;
    node->parent = parent;
    node->next = *head;
    *head = node;
    return true;
}

static void bfsFreeVisited(BfsNode *head) {
    BfsNode *curr = head;
    while (curr != NULL) {
        BfsNode *next = curr->next;
        free(curr);
        curr = next;
    }
}

static void bfsNeighborVisitor(int neighborId, void *context) {
    BfsContext *ctx = (BfsContext *)context;
    if (ctx->found || ctx->oom) {
        return;
    }
    if (bfsIsVisited(ctx->visited, neighborId)) {
        return;
    }
    if (!bfsMarkVisited(&ctx->visited, neighborId, ctx->currId)) {
        ctx->oom = true;
        return;
    }
    if (neighborId == ctx->targetId) {
        ctx->found = true;
        return;
    }
    if (!queueEnqueue(ctx->queue, neighborId)) {
        ctx->oom = true;
    }
}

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
    if (path != NULL) {
        *path = NULL;
    }
    if (graph == NULL || path == NULL || sourceId <= ROOT_PAGE_ID || targetId <= ROOT_PAGE_ID) {
        return 0;
    }

    // Kasus trivial: halaman sumber dan tujuan sama
    if (sourceId == targetId) {
        int *single = malloc(sizeof(int));
        if (single == NULL) {
            return 0;
        }
        single[0] = sourceId;
        *path = single;
        return 1;
    }

    Queue *q = queueCreate();
    if (q == NULL) {
        return 0;
    }

    BfsContext ctx;
    ctx.queue = q;
    ctx.visited = NULL;
    ctx.currId = sourceId;
    ctx.targetId = targetId;
    ctx.found = false;
    ctx.oom = false;

    if (!bfsMarkVisited(&ctx.visited, sourceId, -1) || !queueEnqueue(q, sourceId)) {
        bfsFreeVisited(ctx.visited);
        queueDestroy(q);
        return 0;
    }

    int currId = -1;
    while (!ctx.found && !ctx.oom && queueDequeue(q, &currId)) {
        ctx.currId = currId;
        graphForEachNeighbor(graph->graph, currId, bfsNeighborVisitor, &ctx);
    }

    if (!ctx.found || ctx.oom) {
        bfsFreeVisited(ctx.visited);
        queueDestroy(q);
        return 0;
    }

    // Hitung jumlah halaman pada jalur dengan menelusuri parent ke belakang
    int length = 0;
    int trace = targetId;
    while (trace != -1) {
        length++;
        trace = bfsGetParent(ctx.visited, trace);
    }

    int *result = malloc((size_t)length * sizeof(int));
    if (result == NULL) {
        bfsFreeVisited(ctx.visited);
        queueDestroy(q);
        return 0;
    }

    // Susun urutan ID dari sourceId -> targetId
    trace = targetId;
    for (int i = length - 1; i >= 0; i--) {
        result[i] = trace;
        trace = bfsGetParent(ctx.visited, trace);
    }

    bfsFreeVisited(ctx.visited);
    queueDestroy(q);
    *path = result;
    return length;
}
