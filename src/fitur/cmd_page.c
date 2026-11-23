#include "fitur/cmd_page.h"

#include <stdio.h>
#include <stdlib.h>

#include "adt/id.h"
#include "adt/tree.h"
#include "core/block.h"
#include "core/link.h"
#include "core/page.h"
#include "core/tag.h"
#include "io/input.h"

typedef struct {
    int pages;
    int blocks;
    int checklists;
    int done;
} PageStats;

typedef struct {
    Journal *journal;
    PageStats *stats;
} StatsContext;

static bool readPageId(const char *prompt, int *pageId) {
    InputStatus status = inputReadId(prompt, ID_PAGE, pageId);
    if (status != INPUT_OK) {
        printf("%s\n", inputStatusMessage(status));
        return false;
    }
    return true;
}

static bool readTitle(const char *prompt, Word *title) {
    InputStatus status = inputReadText(prompt, title);
    if (status != INPUT_OK) {
        printf("%s\n", inputStatusMessage(status));
        return false;
    }
    return true;
}

// P0 ikut dianggap ada
static TreeAddress findPage(const Journal *journal, int pageId) {
    return getTreeAddress(pageStoreTree(journal->pages), pageId);
}

CommandResult cmdPageAdd(Journal *journal) {
    int parentId;
    if (!readPageId("Masukkan ID parent:", &parentId)) return COMMAND_NO_CHANGE;

    if (!findPage(journal, parentId)) {
        printf("Halaman tidak dapat dibuat: parent P%d tidak ditemukan.\n", parentId);
        return COMMAND_NO_CHANGE;
    }

    Word title;
    if (!readTitle("Masukkan judul halaman:", &title)) return COMMAND_NO_CHANGE;

    int pageId = journal->nextPageId;
    if (pageAdd(journal->pages, pageId, parentId, title.text) != STATUS_OK) {
        printf("Halaman tidak dapat dibuat: memori tidak cukup.\n");
        return COMMAND_NO_CHANGE;
    }

    journalTakePageId(journal);
    printf("Halaman P%d berhasil dibuat.\n", pageId);
    return COMMAND_CHANGED;
}

CommandResult cmdPageTitle(Journal *journal) {
    int pageId;
    if (!readPageId("Masukkan ID halaman:", &pageId)) return COMMAND_NO_CHANGE;

    if (pageId == ROOT_PAGE_ID) {
        printf("Judul tidak dapat diubah: P0 (Workspace) tidak dapat diubah.\n");
        return COMMAND_NO_CHANGE;
    }
    if (!pageExists(journal->pages, pageId)) {
        printf("Judul tidak dapat diubah: halaman P%d tidak ditemukan.\n", pageId);
        return COMMAND_NO_CHANGE;
    }

    Word title;
    if (!readTitle("Masukkan judul baru:", &title)) return COMMAND_NO_CHANGE;

    if (pageSetTitle(journal->pages, pageId, title.text) != STATUS_OK) {
        printf("Judul tidak dapat diubah: memori tidak cukup.\n");
        return COMMAND_NO_CHANGE;
    }

    printf("Judul halaman P%d berhasil diubah.\n", pageId);
    return COMMAND_CHANGED;
}

static void printTag(int tagId, const char *name, void *context) {
    (void)tagId;
    int *count = context;
    printf("%s%s", *count > 0 ? ", " : "", name);
    (*count)++;
}

static void printBlock(const Block *block, int position, void *context) {
    int *count = context;
    if (block->type == BLOCK_TEXT) {
        printf("%d. [B%d] TEXT %s\n", position, block->id, block->text);
    } else {
        printf("%d. [B%d] CHECK [%c] %s\n", position, block->id, block->checked ? 'x' : ' ', block->text);
    }
    (*count)++;
}

// Lokasi tanpa ID ("Workspace / A / B") atau dengan ID ("P0 Workspace / P1 A / P2 B")
static void printLocation(TreeAddress p, bool withId) {
    int depth = depthTree(p);
    TreeAddress *path = getPathFromRoot(p, depth);
    if (!path) {
        printf("(memori tidak cukup)");
        return;
    }

    for (int i = 0; i <= depth; i++) {
        if (i > 0) printf(" / ");
        if (withId) printf("P%d ", path[i]->info.id);
        printf("%s", path[i]->info.title);
    }
    free(path);
}

CommandResult cmdPageView(Journal *journal) {
    int pageId;
    if (!readPageId("Masukkan ID halaman:", &pageId)) return COMMAND_NO_CHANGE;

    TreeAddress p = findPage(journal, pageId);
    if (!p) {
        printf("Halaman P%d tidak ditemukan.\n", pageId);
        return COMMAND_NO_CHANGE;
    }

    printf("[P%d] %s\n", p->info.id, p->info.title);
    if (p->parent) {
        printf("Parent: P%d\n", p->parent->info.id);
    } else {
        printf("Parent: -\n");
    }

    printf("Lokasi: ");
    printLocation(p, false);
    printf("\n");

    int tagCount = 0;
    printf("Tag: ");
    tagForEachOfPage(journal->tags, pageId, printTag, &tagCount);
    printf("%s\n", tagCount == 0 ? "(kosong)" : "");

    int blockCount = 0;
    printf("Blok:");
    if (blockCountInPage(journal->blocks, pageId) == 0) {
        printf(" (kosong)\n");
    } else {
        printf("\n");
        blockForEachInPage(journal->blocks, pageId, printBlock, &blockCount);
    }

    printf("Subhalaman:");
    if (!p->child) {
        printf(" (kosong)\n");
    } else {
        printf("\n");
        for (TreeAddress q = p->child; q; q = q->sibling) {
            printf("[P%d] %s\n", q->info.id, q->info.title);
        }
    }
    return COMMAND_NO_CHANGE;
}

static void printTreeNode(int pageId, int depth, void *context) {
    const PageStore *store = context;
    printf("%*s[P%d] %s\n", depth * 2, "", pageId, pageGetTitle(store, pageId));
}

CommandResult cmdTree(Journal *journal) {
    int pageId;
    if (!readPageId("Masukkan ID halaman:", &pageId)) return COMMAND_NO_CHANGE;

    if (!findPage(journal, pageId)) {
        printf("Halaman P%d tidak ditemukan.\n", pageId);
        return COMMAND_NO_CHANGE;
    }

    pageForEachInSubtree(journal->pages, pageId, printTreeNode, journal->pages);
    return COMMAND_NO_CHANGE;
}

CommandResult cmdPath(Journal *journal) {
    int pageId;
    if (!readPageId("Masukkan ID halaman:", &pageId)) return COMMAND_NO_CHANGE;

    TreeAddress p = findPage(journal, pageId);
    if (!p) {
        printf("Halaman P%d tidak ditemukan.\n", pageId);
        return COMMAND_NO_CHANGE;
    }

    printLocation(p, true);
    printf("\n");
    return COMMAND_NO_CHANGE;
}

static void countBlock(const Block *block, int position, void *context) {
    (void)position;
    PageStats *stats = context;
    stats->blocks++;
    if (block->type == BLOCK_CHECK) {
        stats->checklists++;
        if (block->checked) stats->done++;
    }
}

static void countPage(int pageId, int depth, void *context) {
    (void)depth;
    StatsContext *ctx = context;
    if (pageId == ROOT_PAGE_ID) return;

    ctx->stats->pages++;
    blockForEachInPage(ctx->journal->blocks, pageId, countBlock, ctx->stats);
}

static PageStats collectStats(Journal *journal, int pageId) {
    PageStats stats = {0, 0, 0, 0};
    StatsContext ctx = {journal, &stats};
    pageForEachInSubtree(journal->pages, pageId, countPage, &ctx);
    return stats;
}

CommandResult cmdPageStats(Journal *journal) {
    int pageId;
    if (!readPageId("Masukkan ID halaman:", &pageId)) return COMMAND_NO_CHANGE;

    if (!findPage(journal, pageId)) {
        printf("Halaman P%d tidak ditemukan.\n", pageId);
        return COMMAND_NO_CHANGE;
    }

    PageStats stats = collectStats(journal, pageId);
    printf("Halaman: %d\n", stats.pages);
    printf("Blok: %d\n", stats.blocks);
    printf("Checklist: %d; selesai: %d\n", stats.checklists, stats.done);
    printf("Kedalaman: %d\n", pageSubtreeDepth(journal->pages, pageId));
    return COMMAND_NO_CHANGE;
}

CommandResult cmdPageMove(Journal *journal) {
    int pageId;
    if (!readPageId("Masukkan ID halaman:", &pageId)) return COMMAND_NO_CHANGE;

    if (pageId == ROOT_PAGE_ID) {
        printf("Pemindahan gagal: P0 (Workspace) tidak dapat dipindahkan.\n");
        return COMMAND_NO_CHANGE;
    }
    if (!pageExists(journal->pages, pageId)) {
        printf("Pemindahan gagal: halaman P%d tidak ditemukan.\n", pageId);
        return COMMAND_NO_CHANGE;
    }

    int newParentId;
    if (!readPageId("Masukkan ID parent baru:", &newParentId)) return COMMAND_NO_CHANGE;

    if (!findPage(journal, newParentId)) {
        printf("Pemindahan gagal: parent P%d tidak ditemukan.\n", newParentId);
        return COMMAND_NO_CHANGE;
    }

    switch (pageMove(journal->pages, pageId, newParentId)) {
        case STATUS_OK:
            printf("P%d berhasil dipindahkan ke P%d.\n", pageId, newParentId);
            return COMMAND_CHANGED;
        case STATUS_CYCLE:
            if (newParentId == pageId) {
                printf("Pemindahan gagal: halaman tidak dapat dipindahkan ke dirinya sendiri.\n");
            } else {
                printf("Pemindahan gagal: P%d berada di dalam subtree P%d.\n", newParentId, pageId);
            }
            return COMMAND_NO_CHANGE;
        default:
            printf("Pemindahan gagal.\n");
            return COMMAND_NO_CHANGE;
    }
}

static void removeRelations(int pageId, int depth, void *context) {
    (void)depth;
    Journal *journal = context;
    blockRemovePage(journal->blocks, pageId);
    linkRemovePage(journal->links, pageId);
    tagRemovePage(journal->tags, pageId);
}

CommandResult cmdPageDelete(Journal *journal) {
    int pageId;
    if (!readPageId("Masukkan ID halaman:", &pageId)) return COMMAND_NO_CHANGE;

    if (pageId == ROOT_PAGE_ID) {
        printf("Penghapusan gagal: P0 (Workspace) tidak dapat dihapus.\n");
        return COMMAND_NO_CHANGE;
    }
    if (!pageExists(journal->pages, pageId)) {
        printf("Penghapusan gagal: halaman P%d tidak ditemukan.\n", pageId);
        return COMMAND_NO_CHANGE;
    }

    PageStats stats = collectStats(journal, pageId);
    char prompt[128];
    snprintf(prompt, sizeof(prompt), "Hapus P%d dan subhalamannya: %d halaman, %d blok? (Y/N)", pageId,
             stats.pages, stats.blocks);
    if (!inputConfirm(prompt)) {
        printf("Penghapusan dibatalkan.\n");
        return COMMAND_NO_CHANGE;
    }

    pageForEachInSubtree(journal->pages, pageId, removeRelations, journal);
    pageDeleteSubtree(journal->pages, pageId);
    printf("%d halaman dan %d blok berhasil dihapus.\n", stats.pages, stats.blocks);
    return COMMAND_CHANGED;
}
