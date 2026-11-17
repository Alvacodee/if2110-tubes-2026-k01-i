#include <stdio.h>
#include <stdlib.h>

#include "adt/graph.h"

static int failures = 0;

static void check(const char *name, bool passed) {
    printf("[%s] %s\n", passed ? "OK" : "GAGAL", name);
    if (!passed) {
        failures++;
    }
}

// Struct untuk menangkap output visitor saat pengujian
typedef struct {
    int edges[10][2];
    int vertices[10];
    int count;
} TestContext;

static void resetContext(TestContext *ctx) {
    ctx->count = 0;
}

static void edgeVisitor(int from, int to, void *context) {
    TestContext *ctx = (TestContext *)context;
    if (ctx->count < 10) {
        ctx->edges[ctx->count][0] = from;
        ctx->edges[ctx->count][1] = to;
        ctx->count++;
    }
}

static void vertexVisitor(int id, void *context) {
    TestContext *ctx = (TestContext *)context;
    if (ctx->count < 10) {
        ctx->vertices[ctx->count] = id;
        ctx->count++;
    }
}

int main(void) {
    Graph *g = graphCreate();
    check("graphCreate", g != NULL);

    // Test Penambahan Edge & Validasi Dasar (Self-link & Duplicate)
    check("tambah edge 10->2", graphAddEdge(g, 10, 2));
    check("tambah edge 5->8", graphAddEdge(g, 5, 8));   
    check("tambah edge 2->10", graphAddEdge(g, 2, 10)); 
    check("tambah edge 2->3", graphAddEdge(g, 2, 3));   
    check("tambah edge 2->5", graphAddEdge(g, 2, 5));   
    check("tambah edge 8->2", graphAddEdge(g, 8, 2));   
    check("tambah edge 1->3", graphAddEdge(g, 1, 3));   
    check("tambah edge 1->2", graphAddEdge(g, 1, 2));   
    
    check("tolak self-link 1->1", !graphAddEdge(g, 1, 1));
    check("tolak duplikat 1->2", !graphAddEdge(g, 1, 2));

    // Test Pengecekan Edge
    check("hasEdge 1->3 valid", graphHasEdge(g, 1, 3));
    check("hasEdge 3->1 tidak ada", !graphHasEdge(g, 3, 1)); // Directed graph

    // Test Visitor graphForEachNeighbor (Links) & Ascending Order
    TestContext ctx;
    resetContext(&ctx);
    graphForEachNeighbor(g, 2, vertexVisitor, &ctx);
    check("forEachNeighbor terurut (2 menuju 3, 5, 10)", 
        ctx.count == 3 && ctx.vertices[0] == 3 && ctx.vertices[1] == 5 && ctx.vertices[2] == 10);

    // Test Visitor graphForEachIncoming (Backlinks) & Ascending Order
    resetContext(&ctx);
    graphForEachIncoming(g, 2, vertexVisitor, &ctx);
    check("forEachIncoming terurut (1, 8, 10 menuju 2)", 
        ctx.count == 3 && ctx.vertices[0] == 1 && ctx.vertices[1] == 8 && ctx.vertices[2] == 10);

    // Test Visitor graphForEachEdge
    resetContext(&ctx);
    graphForEachEdge(g, edgeVisitor, &ctx);
    check("forEachEdge mencakup semua 8 relasi terurut", 
          ctx.count == 8 && 
          ctx.edges[0][0] == 1 && ctx.edges[0][1] == 2 &&
          ctx.edges[1][0] == 1 && ctx.edges[1][1] == 3 &&
          ctx.edges[2][0] == 2 && ctx.edges[2][1] == 3 &&
          ctx.edges[3][0] == 2 && ctx.edges[3][1] == 5 &&
          ctx.edges[4][0] == 2 && ctx.edges[4][1] == 10 &&
          ctx.edges[5][0] == 5 && ctx.edges[5][1] == 8 &&
          ctx.edges[6][0] == 8 && ctx.edges[6][1] == 2 &&
          ctx.edges[7][0] == 10 && ctx.edges[7][1] == 2);

    // Test Penghapusan Edge
    check("hapus edge 1->2", graphRemoveEdge(g, 1, 2));
    check("hasEdge 1->2 sesudah dihapus", !graphHasEdge(g, 1, 2));
    check("hapus edge tidak ada 1->99", !graphRemoveEdge(g, 1, 99));

    // Test Penghapusan Vertex (Cascading Delete pada vertex 2)
    graphRemoveVertex(g, 2);
    check("edge masuk ke 2 dihapus (1->2, 8->2, 10->2)", 
          !graphHasEdge(g, 1, 2) && !graphHasEdge(g, 8, 2) && !graphHasEdge(g, 10, 2));
    check("edge keluar dari 2 dihapus (2->3, 2->5, 2->10)", 
          !graphHasEdge(g, 2, 3) && !graphHasEdge(g, 2, 5) && !graphHasEdge(g, 2, 10));

    // Cleanup memori
    graphDestroy(g);
    check("graphDestroy dijalankan tanpa segfault", true);

    return failures == 0 ? 0 : 1;
}