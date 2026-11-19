#include "adt/graph.h"
#include <stddef.h>
#include <stdlib.h>

// Mencari vertex pada graph berdasarkan ID
static GraphVertex *findVertex(const Graph *graph, int id) {
    if (graph == NULL) {
        return NULL;
    }
    GraphVertex *curr = graph->firstVertex;
    while (curr != NULL && curr->id < id) {
        curr = curr->next;
    }
    if (curr != NULL && curr->id == id) {
        return curr;
    }
    return NULL;
}

// Mencari sebuah vertex, jika belum ada maka dibuat yang baru
static GraphVertex *getOrCreateVertex(Graph *graph, int id) {
    GraphVertex *prev = NULL;
    GraphVertex *curr = graph->firstVertex;

    while (curr != NULL && curr->id < id) {
        prev = curr;
        curr = curr->next;
    }
    if (curr != NULL && curr->id == id) {
        return curr;
    }

    GraphVertex *newVertex = malloc(sizeof(GraphVertex));
    if (newVertex == NULL) {
        return NULL;
    }
    newVertex->id = id;
    newVertex->adjHead = NULL;
    newVertex->next = curr;

    if (prev == NULL) {
        graph->firstVertex = newVertex;
    } else {
        prev->next = newVertex;
    }
    return newVertex;
}

// Mengecek keberadaan sebuah edge dari SATU vertex saja, bukan dari seluruh graph
static bool hasEdgeInList(const GraphEdge *head, int dest) {
    const GraphEdge *curr = head;
    while (curr != NULL && curr->dest < dest) {
        curr = curr->next;
    }
    return (curr != NULL && curr->dest == dest);
}

// Menghilangkan edge yang dimiliki suatu vertex
static bool removeEdgeFromList(GraphEdge **head, int dest) {
    GraphEdge *prev = NULL;
    GraphEdge *curr = *head;

    while (curr != NULL && curr->dest < dest) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == NULL || curr->dest != dest) {
        return false;
    }

    if (prev == NULL) {
        *head = curr->next;
    } else {
        prev->next = curr->next;
    }
    free(curr);
    return true;
}

// free semua edge yang dimiliki sebuah vertex
static void freeEdgeList(GraphEdge *head) {
    while (head != NULL) {
        GraphEdge *next = head->next;
        free(head);
        head = next;
    }
}

Graph *graphCreate(void) {
    Graph *graph = malloc(sizeof(Graph));
    if (graph != NULL) {
        graph->firstVertex = NULL;
    }
    return graph;
}

void graphDestroy(Graph *graph) {
    if (graph == NULL) {
        return;
    }
    GraphVertex *curr = graph->firstVertex;
    while (curr != NULL) {
        GraphVertex *next = curr->next;
        freeEdgeList(curr->adjHead);
        free(curr);
        curr = next;
    }
    free(graph);
}

bool graphAddEdge(Graph *graph, int from, int to) {
    if (graph == NULL || from == to) {
        return false;
    }

    GraphVertex *srcVertex = getOrCreateVertex(graph, from);
    if (srcVertex == NULL) { // Jika malloc pada getOrCreateVertex gagal
        return false;
    }

    GraphEdge *prev = NULL;
    GraphEdge *curr = srcVertex->adjHead;
    while (curr != NULL && curr->dest < to) {
        prev = curr;
        curr = curr->next;
    }
    if (curr != NULL && curr->dest == to) { // Apakah sudah ada edge yang mau ditambahkan
        return false;
    }

    GraphEdge *newEdge = malloc(sizeof(GraphEdge));
    if (newEdge == NULL) {
        return false;
    }
    newEdge->dest = to;
    newEdge->next = curr;

    if (prev == NULL) {
        srcVertex->adjHead = newEdge;
    } else {
        prev->next = newEdge;
    }
    return true;
}

bool graphRemoveEdge(Graph *graph, int from, int to) {
    GraphVertex *srcVertex = findVertex(graph, from);
    if (srcVertex == NULL) {
        return false;
    }
    return removeEdgeFromList(&srcVertex->adjHead, to);
}

bool graphHasEdge(const Graph *graph, int from, int to) {
    const GraphVertex *srcVertex = findVertex(graph, from);
    if (srcVertex == NULL) {
        return false;
    }
    return hasEdgeInList(srcVertex->adjHead, to);
}

void graphRemoveVertex(Graph *graph, int id) {
    if (graph == NULL) {
        return;
    }

    GraphVertex *prev = NULL;
    GraphVertex *curr = graph->firstVertex;

    while (curr != NULL) {
        GraphVertex *next = curr->next;
        if (curr->id == id) {
            if (prev == NULL) {
                graph->firstVertex = next;
            } else {
                prev->next = next;
            }
            freeEdgeList(curr->adjHead);
            free(curr);
        } else {
            removeEdgeFromList(&curr->adjHead, id); // menghilangkan backlink yang MUNGKIN tertuju pada ID yang ingin kita hapus
            prev = curr;
        }
        curr = next;
    }
}

// Meng-apply fungsi visitor pada tiap edge pada graph
void graphForEachEdge(const Graph *graph, GraphEdgeVisitor visitor, void *context) {
    if (graph == NULL || visitor == NULL) {
        return;
    }
    const GraphVertex *v = graph->firstVertex;
    while (v != NULL) {
        const GraphEdge *e = v->adjHead;
        while (e != NULL) {
            visitor(v->id, e->dest, context);
            e = e->next;
        }
        v = v->next;
    }
}

// Meng-apply fungsi visitor pada tiap vertex destinasi dari vertex "from"
void graphForEachNeighbor(const Graph *graph, int from, GraphVertexVisitor visitor, void *context) {
    if (graph == NULL || visitor == NULL) {
        return;
    }
    const GraphVertex *v = findVertex(graph, from);
    if (v == NULL) {
        return;
    }
    const GraphEdge *e = v->adjHead;
    while (e != NULL) {
        visitor(e->dest, context);
        e = e->next;
    }
}

// Meng-apply fungsi visitor pada tiap vertex yang mengarah ke vertex "to"
void graphForEachIncoming(const Graph *graph, int to, GraphVertexVisitor visitor, void *context) {
    if (graph == NULL || visitor == NULL) {
        return;
    }
    const GraphVertex *v = graph->firstVertex;
    while (v != NULL) {
        if (hasEdgeInList(v->adjHead, to)) {
            visitor(v->id, context);
        }
        v = v->next;
    }
}