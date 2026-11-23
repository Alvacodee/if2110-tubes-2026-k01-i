#include <stdio.h>
#include <stdlib.h>

#include "adt/trie.h"

static int failures = 0;

static void check(const char *name, bool passed) {
    printf("[%s] %s\n", passed ? "OK" : "GAGAL", name);
    if (!passed) {
        failures++;
    }
}

// Struct untuk menangkap output visitor saat pengujian
typedef struct {
    int values[16];
    int count;
} TestContext;

static void resetContext(TestContext *ctx) {
    ctx->count = 0;
}

static void valueVisitor(int value, void *context) {
    TestContext *ctx = (TestContext *)context;
    if (ctx->count < 16) {
        ctx->values[ctx->count] = value;
        ctx->count++;
    }
}

static void search(const Trie *trie, const char *prefix, TestContext *ctx) {
    resetContext(ctx);
    int total = trieForEachWithPrefix(trie, prefix, valueVisitor, ctx);
    printf("  prefix \"%s\" -> %d hasil:", prefix, total);
    for (int i = 0; i < ctx->count; i++) {
        printf(" %d", ctx->values[i]);
    }
    printf("\n");
}

int main(void) {
    Trie *pages = trieCreate();
    check("trieCreate", pages != NULL);
    check("trie awal kosong", trieSize(pages) == 0);

    // Test insert judul halaman sample-data/jurnal
    check("insert P1 Jurnal Anomali", trieInsert(pages, "Jurnal Anomali", 1));
    check("insert P2 Rencana Mebel", trieInsert(pages, "Rencana Mebel", 2));
    check("insert P3 Portal Kampus", trieInsert(pages, "Portal Kampus", 3));
    check("tolak pasangan sama beda kapital", !trieInsert(pages, "portal KAMPUS", 3));
    check("tolak kunci kosong", !trieInsert(pages, "", 4));
    check("size = 3", trieSize(pages) == 3);

    // Spek B03: SEARCH_PAGE Por
    TestContext ctx;
    search(pages, "Por", &ctx);
    check("Por -> P3", ctx.count == 1 && ctx.values[0] == 3);
    search(pages, "pOR", &ctx);
    check("tanpa beda kapitalisasi: pOR -> P3", ctx.count == 1 && ctx.values[0] == 3);
    search(pages, "Kampus", &ctx);
    check("substring yang bukan awalan tidak ditemukan", ctx.count == 0);
    search(pages, "Portal Kampus Timur", &ctx);
    check("prefix lebih panjang dari kunci tidak ditemukan", ctx.count == 0);

    // Test judul sama dan urutan leksikografis
    trieInsert(pages, "Portal", 9);
    trieInsert(pages, "Portal", 5);
    trieInsert(pages, "Pos Ronda", 7);
    search(pages, "po", &ctx);
    check("urut kunci lalu value: portal(5,9), portal kampus(3), pos ronda(7)",
          ctx.count == 4 && ctx.values[0] == 5 && ctx.values[1] == 9 && ctx.values[2] == 3 &&
              ctx.values[3] == 7);
    search(pages, "", &ctx);
    check("prefix kosong -> semua (6)", ctx.count == 6);
    check("visitor NULL tetap menghitung", trieForEachWithPrefix(pages, "p", NULL, NULL) == 4);

    // Test contains
    check("contains (PORTAL KAMPUS, 3)", trieContains(pages, "PORTAL KAMPUS", 3));
    check("contains (Portal, 3) tidak ada", !trieContains(pages, "Portal", 3));

    // Test remove dan pemangkasan node
    check("remove (Portal Kampus, 3)", trieRemove(pages, "Portal Kampus", 3));
    check("remove ulang gagal", !trieRemove(pages, "Portal Kampus", 3));
    check("remove value salah gagal", !trieRemove(pages, "Portal", 3));
    search(pages, "portal k", &ctx);
    check("cabang 'portal k...' sudah tidak ada", ctx.count == 0);
    check("remove (Portal, 5)", trieRemove(pages, "Portal", 5));
    check("judul sama milik P9 masih ada", trieContains(pages, "Portal", 9));
    check("remove (Portal, 9)", trieRemove(pages, "Portal", 9));
    check("remove (Pos Ronda, 7)", trieRemove(pages, "Pos Ronda", 7));
    search(pages, "p", &ctx);
    const TrieNode *first = pages->root->firstChild;
    check("cabang 'p' dipangkas, root tinggal anak 'j' dan 'r'",
          first != NULL && first->ch == 'j' && first->nextSibling != NULL &&
              first->nextSibling->ch == 'r' && first->nextSibling->nextSibling == NULL);
    check("size = 2", trieSize(pages) == 2);

    // Spek B03: SEARCH_TAG an
    Trie *tags = trieCreate();
    trieInsert(tags, "rencana", 2);
    trieInsert(tags, "anomali", 1);
    trieInsert(tags, "ekspedisi", 3);
    trieInsert(tags, "analisis", 4);
    search(tags, "an", &ctx);
    check("an -> analisis(T4), anomali(T1) urut nama",
          ctx.count == 2 && ctx.values[0] == 4 && ctx.values[1] == 1);

    // Test keamanan parameter NULL
    check("operasi pada NULL aman",
          trieSize(NULL) == 0 && !trieInsert(NULL, "a", 1) && !trieRemove(NULL, "a", 1) &&
              !trieContains(NULL, "a", 1) && trieForEachWithPrefix(NULL, "a", valueVisitor, &ctx) == 0);
    trieDestroy(NULL);

    // Cleanup memori saat trie masih berisi
    trieDestroy(tags);
    trieDestroy(pages);
    check("trieDestroy pada trie berisi tanpa segfault", true);

    return failures == 0 ? 0 : 1;
}
