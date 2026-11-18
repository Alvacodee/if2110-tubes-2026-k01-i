#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "adt/tree.h"
#include "core/status.h"

static int failures = 0;

static void check(const char *name, bool passed)
{
    printf("[%s] %s\n", passed ? "OK" : "GAGAL", name);
    if (!passed)
    {
        failures++;
    }
}

// Struct untuk menangkap output visitor saat pengujian
typedef struct
{
    int ids[10];
    int depths[10];
    int count;
} TestContext;

static void resetContext(TestContext *ctx)
{
    ctx->count = 0;
}

static void visitor(const TreeNode *node, int depth, void *context)
{
    TestContext *ctx = (TestContext *)context;
    if (ctx->count < 10)
    {
        ctx->ids[ctx->count] = node->info.id;
        ctx->depths[ctx->count] = depth;
        ctx->count++;
    }
}

int main(void)
{
    // Konstruksi:
    //   Workspace (0)
    //   ├── A (1)
    //   │   ├── A1 (3)
    //   │   │   └── A1a (5)
    //   │   └── A2 (4)
    //   └── B (2)
    Tree t = treeMake();
    check("treeMake", t != NULL);
    check("root id 0 dan title Workspace",
          t->info.id == 0 && strcmp(t->info.title, "Workspace") == 0);
    check("root tidak punya parent, sibling, child",
          t->parent == NULL && t->sibling == NULL && t->child == NULL);

    // Test addPage (anak baru ditambahkan sebagai anak terakhir)
    // Status addPage: STATUS_OK, STATUS_NOT_FOUND (parent), STATUS_DUPLICATE (id)
    check("addPage A (1) di bawah root", addPage(t, 0, pageMake(1, "A")) == STATUS_OK);
    check("addPage B (2) di bawah root", addPage(t, 0, pageMake(2, "B")) == STATUS_OK);
    check("addPage A1 (3) di bawah A", addPage(t, 1, pageMake(3, "A1")) == STATUS_OK);
    check("addPage A2 (4) di bawah A", addPage(t, 1, pageMake(4, "A2")) == STATUS_OK);
    check("addPage A1a (5) di bawah A1", addPage(t, 3, pageMake(5, "A1a")) == STATUS_OK);

    // addPage gagal tidak mengambil alih title, jadi title dibebaskan di sini
    Page orphan = pageMake(99, "Orphan");
    check("addPage ke parent yang tidak ada: NOT_FOUND",
          addPage(t, 42, orphan) == STATUS_NOT_FOUND);
    free(orphan.title);
    check("page yatim tidak masuk tree", getTreeAddress(t, 99) == NULL);

    Page dup = pageMake(1, "Duplikat");
    check("addPage dengan id yang sudah ada: DUPLICATE",
          addPage(t, 0, dup) == STATUS_DUPLICATE);
    free(dup.title);
    Page dup2 = pageMake(5, "Duplikat di parent lain");
    check("addPage id duplikat di parent berbeda: DUPLICATE",
          addPage(t, 2, dup2) == STATUS_DUPLICATE);
    free(dup2.title);
    check("tree tidak berubah setelah addPage gagal",
          getTreeAddress(t, 1) != NULL &&
              strcmp(getTreeAddress(t, 1)->info.title, "A") == 0 &&
              getTreeAddress(t, 2)->child == NULL);

    TreeAddress a = getTreeAddress(t, 1);
    TreeAddress b = getTreeAddress(t, 2);
    TreeAddress a1 = getTreeAddress(t, 3);
    TreeAddress a2 = getTreeAddress(t, 4);
    TreeAddress a1a = getTreeAddress(t, 5);
    check("semua page ditemukan setelah addPage",
          a && b && a1 && a2 && a1a);
    if (!(a && b && a1 && a2 && a1a))
    {
        treeDestroy(t);
        return 1;
    }

    check("pageMake menduplikasi title",
          strcmp(a1a->info.title, "A1a") == 0);
    check("link parent benar",
          a->parent == t && b->parent == t && a1->parent == a &&
              a2->parent == a && a1a->parent == a1);
    check("urutan anak root: A lalu B", t->child == a && a->sibling == b);
    check("urutan anak A: A1 lalu A2", a->child == a1 && a1->sibling == a2);

    // Test getTreeAddress
    check("getTreeAddress id 0 (root)", getTreeAddress(t, 0) == t);
    check("getTreeAddress id 2 (B)", getTreeAddress(t, 2) == b);
    check("getTreeAddress id 4 (A2)", getTreeAddress(t, 4) == a2);
    check("getTreeAddress id 5 (A1a)", getTreeAddress(t, 5) == a1a);
    check("getTreeAddress id 99 tidak ada", getTreeAddress(t, 99) == NULL);
    check("getTreeAddress pada NULL", getTreeAddress(NULL, 1) == NULL);

    // Test treeDepth (kedalaman maksimum, daun = 0)
    check("treeDepth root = 3", treeDepth(t) == 3);
    check("treeDepth A = 2", treeDepth(a) == 2);
    check("treeDepth B (daun) = 0", treeDepth(b) == 0);

    // Test depthTree (kedalaman dari root)
    check("depthTree root = 0", depthTree(t) == 0);
    check("depthTree A = 1", depthTree(a) == 1);
    check("depthTree A1 = 2", depthTree(a1) == 2);
    check("depthTree A1a = 3", depthTree(a1a) == 3);

    // Test isSubtree
    check("A1a subpohon dari root", isSubtree(a1a, t));
    check("A1a subpohon dari A", isSubtree(a1a, a));
    check("A2 subpohon dari A", isSubtree(a2, a));
    check("root bukan subpohon dari A", !isSubtree(t, a));
    check("B bukan subpohon dari A", !isSubtree(b, a));
    check("isSubtree dengan NULL", !isSubtree(NULL, t) && !isSubtree(t, NULL));

    // Test getPathFromRoot
    TreeAddress *path = getPathFromRoot(a1a, depthTree(a1a));
    check("getPathFromRoot tidak NULL", path != NULL);
    if (path)
    {
        check("path root -> A -> A1 -> A1a",
              path[0] == t && path[1] == a && path[2] == a1 && path[3] == a1a);
        free(path);
    }
    path = getPathFromRoot(t, depthTree(t));
    check("path dari root hanya root", path != NULL && path[0] == t);
    free(path);

    // Test setPageTitle
    setPageTitle(&b->info, "Bee");
    check("setPageTitle mengubah title", strcmp(b->info.title, "Bee") == 0);
    setPageTitle(&b->info, "B");
    check("setPageTitle kembali ke B", strcmp(b->info.title, "B") == 0);

    // Test treeForEach (pre-order + depth)
    TestContext ctx;
    resetContext(&ctx);
    treeForEach(t, visitor, &ctx);
    check("treeForEach mengunjungi 6 node", ctx.count == 6);
    check("treeForEach urutan pre-order (0, 1, 3, 5, 4, 2)",
          ctx.count == 6 &&
              ctx.ids[0] == 0 && ctx.ids[1] == 1 && ctx.ids[2] == 3 &&
              ctx.ids[3] == 5 && ctx.ids[4] == 4 && ctx.ids[5] == 2);
    check("treeForEach depth (0, 1, 2, 3, 2, 1)",
          ctx.count == 6 &&
              ctx.depths[0] == 0 && ctx.depths[1] == 1 && ctx.depths[2] == 2 &&
              ctx.depths[3] == 3 && ctx.depths[4] == 2 && ctx.depths[5] == 1);

    // Depth relatif terhadap node awal
    resetContext(&ctx);
    treeForEach(a, visitor, &ctx);
    check("treeForEach dari A: 4 node, depth relatif (0, 1, 2, 1)",
          ctx.count == 4 &&
              ctx.ids[0] == 1 && ctx.depths[0] == 0 &&
              ctx.ids[1] == 3 && ctx.depths[1] == 1 &&
              ctx.ids[2] == 5 && ctx.depths[2] == 2 &&
              ctx.ids[3] == 4 && ctx.depths[3] == 1);

    // Kasus tepi
    resetContext(&ctx);
    treeForEach(NULL, visitor, &ctx);
    treeForEach(t, NULL, &ctx);
    check("treeForEach dengan NULL tidak memanggil visitor", ctx.count == 0);

    // Test movePage: tidak ditemukan (tree harus tidak berubah)
    check("movePage id yang dipindah tidak ada",
          movePage(t, 0, 99) == STATUS_NOT_FOUND);
    check("movePage parent baru tidak ada",
          movePage(t, 99, 1) == STATUS_NOT_FOUND);
    check("tree tidak berubah setelah movePage gagal (not found)",
          a->parent == t && t->child == a && a->sibling == b);

    // Test movePage: siklus (tree harus tidak berubah)
    check("movePage A ke dirinya sendiri",
          movePage(t, 1, 1) == STATUS_CYCLE);
    check("movePage A ke anaknya (A1)",
          movePage(t, 3, 1) == STATUS_CYCLE);
    check("movePage A ke cucunya (A1a)",
          movePage(t, 5, 1) == STATUS_CYCLE);
    check("movePage root ke A",
          movePage(t, 1, 0) == STATUS_CYCLE);
    check("tree tidak berubah setelah movePage gagal (cycle)",
          t->parent == NULL && a->parent == t && a1->parent == a &&
              a1a->parent == a1 && t->child == a && a->child == a1);

    // Test movePage: berhasil, anak pertama beserta subpohonnya (A1 -> B)
    check("movePage A1 (beserta A1a) ke B",
          movePage(t, 2, 3) == STATUS_OK);
    check("A1 pindah ke B",
          a1->parent == b && b->child == a1 && a1->sibling == NULL);
    check("A1 terlepas dari A, A2 menjadi anak pertama A",
          a->child == a2 && a2->sibling == NULL);
    check("subpohon A1 ikut pindah",
          a1->child == a1a && a1a->parent == a1 &&
              getTreeAddress(t, 5) == a1a && depthTree(a1a) == 3);

    // Test movePage: berhasil, satu-satunya anak (A2 -> root)
    check("movePage A2 ke root",
          movePage(t, 0, 4) == STATUS_OK);
    check("A2 menjadi anak terakhir root",
          a2->parent == t && b->sibling == a2 && a2->sibling == NULL);
    check("A tidak punya anak lagi", a->child == NULL);

    // Test movePage: berhasil, saudara di tengah (B -> A)
    check("movePage B ke A",
          movePage(t, 1, 2) == STATUS_OK);
    check("B terlepas dari root, A terhubung langsung ke A2",
          t->child == a && a->sibling == a2 && a2->sibling == NULL);
    check("B menjadi anak A", b->parent == a && a->child == b);

    // Struktur akhir: 0 -> A(1) -> B(2) -> A1(3) -> A1a(5), dan A2(4) di bawah root
    resetContext(&ctx);
    treeForEach(t, visitor, &ctx);
    check("jumlah node tetap 6 setelah semua pemindahan", ctx.count == 6);
    check("urutan pre-order setelah pemindahan (0, 1, 2, 3, 5, 4)",
          ctx.count == 6 &&
              ctx.ids[0] == 0 && ctx.ids[1] == 1 && ctx.ids[2] == 2 &&
              ctx.ids[3] == 3 && ctx.ids[4] == 5 && ctx.ids[5] == 4);
    check("depth setelah pemindahan (0, 1, 2, 3, 4, 1)",
          ctx.count == 6 &&
              ctx.depths[0] == 0 && ctx.depths[1] == 1 && ctx.depths[2] == 2 &&
              ctx.depths[3] == 3 && ctx.depths[4] == 4 && ctx.depths[5] == 1);
    check("treeDepth root = 4 setelah pemindahan", treeDepth(t) == 4);
    check("A1a subpohon dari B setelah pemindahan", isSubtree(a1a, b));

    // Siklus kembali diuji pada struktur baru
    check("movePage B ke keturunannya (A1a) ditolak",
          movePage(t, 5, 2) == STATUS_CYCLE);
    check("struktur tidak berubah setelah penolakan",
          b->parent == a && a1a->parent == a1);

    // Cleanup memori
    treeDestroy(t);
    check("treeDestroy dijalankan tanpa segfault", true);

    treeDestroy(NULL);
    check("treeDestroy(NULL) aman", true);

    return failures == 0 ? 0 : 1;
}