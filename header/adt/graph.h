#ifndef ADT_GRAPH_H
#define ADT_GRAPH_H
#include <stdbool.h>

// TODO drivers/graph_driver.c

typedef struct GraphEdge {
    int dest;
    struct GraphEdge *next;
} GraphEdge;

typedef struct GraphVertex {
    int id;
    GraphEdge *adjHead;
    struct GraphVertex *next;
} GraphVertex;

typedef struct Graph {
    GraphVertex *firstVertex;
} Graph;

// tipe fungsi callback 
typedef void (*GraphEdgeVisitor)(int from, int to, void *context);
typedef void (*GraphVertexVisitor)(int id, void *context);

// Membuat graph baru
Graph *graphCreate(void);

// Free keseluruhan sebuah graph
void graphDestroy(Graph *graph);

// Menambahkan sebuah edge pada graph
bool graphAddEdge(Graph *graph, int from, int to);

// Menghilangkan sebuah edge pada graph
bool graphRemoveEdge(Graph *graph, int from, int to);

// Cek apakah sebuah edge tertentu pada graph
bool graphHasEdge(const Graph *graph, int from, int to);

// Menghapus sebuah vertex dan juga semua edge dari dan tertuju kepada vertex tersebut
void graphRemoveVertex(Graph *graph, int id);

// Memanggil fungsi `visitor(from, to, context)` untuk setiap edge pada graph dengan ascending ID order
// (dipakai pada SAVE untuk menulis pada links.csv)
void graphForEachEdge(const Graph *graph, GraphEdgeVisitor visitor, void *context);

// Memanggil `visitor(to, context)` untuk setiap "destinasi" dari sebuah vertex tertentu, dengan cara ascending
// (dipakai di LINKS dan nantinya pada BFS dalam LINKPATH)
void graphForEachNeighbor(const Graph *graph, int from, GraphVertexVisitor visitor, void *context);

// Memanggil fungsi `visitor(from, context)` untuk setiap vertex yang menunjuk pada sebuah vertex TERTENTU, dengan cara ascending
// (dipakai pada BACKLINKS)
void graphForEachIncoming(const Graph *graph, int to, GraphVertexVisitor visitor, void *context);

#endif
