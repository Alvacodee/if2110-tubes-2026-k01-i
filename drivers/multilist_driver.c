#include <stdio.h>
#include <stdlib.h>

#include "adt/multilist.h"
#include "utils/str.h"

static int failures = 0;

static void check(const char *name, bool passed) {
    printf("[%s] %s\n", passed ? "OK" : "GAGAL", name);
    if (!passed) {
        failures++;
    }
}

// Struct untuk menangkap output visitor saat pengujian
typedef struct {
    int keys[16];
    int pairs[16][2];
    int count;
} TestContext;

static void resetContext(TestContext *ctx) {
    ctx->count = 0;
}

static void groupVisitor(int groupKey, const char *label, void *context) {
    TestContext *ctx = (TestContext *)context;
    printf("    visit G%d \"%s\"\n", groupKey, label);
    if (ctx->count < 16) {
        ctx->keys[ctx->count] = groupKey;
        ctx->count++;
    }
}

static void pairVisitor(int memberKey, int groupKey, void *context) {
    TestContext *ctx = (TestContext *)context;
    printf("    visit (M%d, G%d)\n", memberKey, groupKey);
    if (ctx->count < 16) {
        ctx->pairs[ctx->count][0] = memberKey;
        ctx->pairs[ctx->count][1] = groupKey;
        ctx->count++;
    }
}

int main(void) {
    Multilist *ml = multilistCreate();
    check("multilistCreate", ml != NULL);
    check("multilist awal kosong", multilistGroupCount(ml) == 0 && multilistRelationCount(ml) == 0);

    // Test penambahan group (tag) dari sample-data/jurnal, sengaja tidak urut
    check("tambah G2 rencana", multilistAddGroup(ml, 2, "rencana"));
    check("tambah G1 anomali", multilistAddGroup(ml, 1, "anomali"));
    check("tolak key group duplikat G1", !multilistAddGroup(ml, 1, "lain"));
    check("label disalin, bukan dipinjam", multilistGetLabel(ml, 1) != NULL &&
                                            strEquals(multilistGetLabel(ml, 1), "anomali"));
    check("cari label rencana -> 2", multilistFindGroupByLabel(ml, "rencana") == 2);
    check("cari label tidak ada -> -1", multilistFindGroupByLabel(ml, "kosong") == -1);

    // Test relasi (page_tags.csv)
    check("hubungkan (M1, G1)", multilistConnect(ml, 1, 1));
    check("hubungkan (M3, G1)", multilistConnect(ml, 3, 1));
    check("hubungkan (M2, G2)", multilistConnect(ml, 2, 2));
    check("tolak pasangan duplikat (M1, G1)", !multilistConnect(ml, 1, 1));
    check("tolak group tidak ada (M1, G99)", !multilistConnect(ml, 1, 99));
    check("jumlah relasi = 3", multilistRelationCount(ml) == 3);
    check("isConnected (M3, G1)", multilistIsConnected(ml, 3, 1));
    check("isConnected (M3, G2) tidak ada", !multilistIsConnected(ml, 3, 2));
    check("ukuran G1 = 2", multilistGroupSize(ml, 1) == 2);
    check("ukuran group tidak ada = -1", multilistGroupSize(ml, 99) == -1);

    // Spek F07 kasus 1: tambah ekspedisi lalu pasang ke P2, group milik M2 urut label
    check("tambah G3 ekspedisi", multilistAddGroup(ml, 3, "ekspedisi"));
    check("hubungkan (M2, G3)", multilistConnect(ml, 2, 3));
    TestContext ctx;
    resetContext(&ctx);
    printf("  forEachGroupOfMember M2:\n");
    multilistForEachGroupOfMember(ml, 2, groupVisitor, &ctx);
    check("group milik M2 urut label (ekspedisi G3, rencana G2)",
          ctx.count == 2 && ctx.keys[0] == 3 && ctx.keys[1] == 2);

    // Test urutan member dalam group (sisip acak)
    multilistConnect(ml, 10, 1);
    multilistConnect(ml, 4, 1);
    multilistConnect(ml, 7, 1);
    resetContext(&ctx);
    printf("  forEachMemberOfGroup G1:\n");
    multilistForEachMemberOfGroup(ml, 1, pairVisitor, &ctx);
    check("member G1 urut key (1, 3, 4, 7, 10)",
          ctx.count == 5 && ctx.pairs[0][0] == 1 && ctx.pairs[1][0] == 3 && ctx.pairs[2][0] == 4 &&
              ctx.pairs[3][0] == 7 && ctx.pairs[4][0] == 10);

    // Test iterasi katalog
    resetContext(&ctx);
    printf("  forEachGroup:\n");
    multilistForEachGroup(ml, groupVisitor, &ctx);
    check("katalog urut key (1, 2, 3)",
          ctx.count == 3 && ctx.keys[0] == 1 && ctx.keys[1] == 2 && ctx.keys[2] == 3);
    resetContext(&ctx);
    printf("  forEachGroupByLabel:\n");
    multilistForEachGroupByLabel(ml, groupVisitor, &ctx);
    check("katalog urut label (anomali, ekspedisi, rencana)",
          ctx.count == 3 && ctx.keys[0] == 1 && ctx.keys[1] == 3 && ctx.keys[2] == 2);

    // Spek F07 kasus 2: lepas (M3, G1)
    check("putus (M3, G1)", multilistDisconnect(ml, 3, 1));
    check("putus ulang (M3, G1) gagal", !multilistDisconnect(ml, 3, 1));
    check("putus dari group tidak ada gagal", !multilistDisconnect(ml, 3, 99));
    check("G1 tetap ada setelah putus", multilistHasGroup(ml, 1));

    // Test hapus member (dipakai PAGEDELETE)
    multilistConnect(ml, 4, 2);
    multilistRemoveMember(ml, 4);
    check("relasi M4 bersih dari G1 dan G2",
          !multilistIsConnected(ml, 4, 1) && !multilistIsConnected(ml, 4, 2));
    check("ukuran G2 kembali 1", multilistGroupSize(ml, 2) == 1);
    multilistRemoveMember(ml, 123);
    check("hapus member tanpa relasi aman", multilistGroupCount(ml) == 3);

    // Test forEachRelation (SAVE page_tags.csv)
    resetContext(&ctx);
    printf("  forEachRelation:\n");
    multilistForEachRelation(ml, pairVisitor, &ctx);
    check("relasi urut member: (1,G1) (2,G3) (2,G2) (7,G1) (10,G1)",
          ctx.count == 5 &&
              ctx.pairs[0][0] == 1 && ctx.pairs[0][1] == 1 &&
              ctx.pairs[1][0] == 2 && ctx.pairs[1][1] == 3 &&
              ctx.pairs[2][0] == 2 && ctx.pairs[2][1] == 2 &&
              ctx.pairs[3][0] == 7 && ctx.pairs[3][1] == 1 &&
              ctx.pairs[4][0] == 10 && ctx.pairs[4][1] == 1);

    // Spek F07 kasus 3: hapus group G1 beserta seluruh relasinya
    check("hapus G1", multilistRemoveGroup(ml, 1));
    check("hapus G1 ulang gagal", !multilistRemoveGroup(ml, 1));
    check("relasi G1 ikut hilang", !multilistIsConnected(ml, 1, 1) && !multilistIsConnected(ml, 10, 1));
    check("relasi lain utuh (M2 tetap punya G2 dan G3)",
          multilistIsConnected(ml, 2, 2) && multilistIsConnected(ml, 2, 3));
    check("jumlah group = 2, relasi = 2", multilistGroupCount(ml) == 2 && multilistRelationCount(ml) == 2);
    check("label anomali bebas dipakai lagi", multilistFindGroupByLabel(ml, "anomali") == -1);

    // Test keamanan parameter NULL
    check("operasi pada NULL aman",
          multilistGroupCount(NULL) == 0 && !multilistAddGroup(NULL, 1, "x") &&
              !multilistConnect(NULL, 1, 1) && multilistGetLabel(NULL, 1) == NULL);
    multilistForEachGroup(NULL, groupVisitor, &ctx);
    multilistDestroy(NULL);

    // Cleanup memori saat multilist masih berisi
    multilistDestroy(ml);
    check("multilistDestroy pada multilist berisi tanpa segfault", true);

    return failures == 0 ? 0 : 1;
}
