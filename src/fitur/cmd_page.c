// BELUM DIIMPLEMENTASIKAN: skeleton. Wajib diisi PIC WP2 (Dylan).
#include "fitur/cmd_page.h"

#include <stdio.h>

#include "adt/id.h"
#include "adt/tree.h"
#include "core/block.h"
#include "core/page.h"
#include "core/tag.h"
#include "io/input.h"
#include "utils/str.h"

CommandResult cmdPageAdd(Journal *journal) {
    int parent_id;
    InputStatus is = inputReadId("Masukkan ID parent:", ID_PAGE, &parent_id);
    char *msg = inputStatusMessage(is);
    if (is) {
        print(msg);
        return COMMAND_QUIT;
    }

    if (!pageExists(journal->pages, parent_id)) {
        printf("Halaman tidak dapat dibuat: parent P%d tidak ditemukan.\n", parent_id);
        return COMMAND_QUIT;
    }

    Word title;
    if (inputReadText("Masukkan judul halaman:", &title)) {
        printf("Masukan invalid.\n");
    }
    if (!title.length) {
        printf("Halaman tidak berhasil dibuat: judul tidak boleh kosong.\n");
        return COMMAND_QUIT;
    }

    if (title.overflow) {
        printf("Halaman tidak berhasil dibuat: judul melebihi batas karakter.\n");
        return COMMAND_QUIT;
    }

    char titlec[title.length];
    strCopy(titlec, title.length, title.text);
    int id = journalTakePageId(journal);
    switch (pageAdd(journal->pages, id, parent_id, titlec)) {
        case STATUS_OK:
            printf("Halaman P%d berhasil dibuat.\n", id);
            return COMMAND_CHANGED;

        case STATUS_NOT_FOUND:
            return COMMAND_QUIT;

        case STATUS_NO_MEMORY:
            printf("Halaman tidak berhasil dibuat: Tidak ada memori.\n");
            return COMMAND_QUIT;
    }
}

CommandResult cmdPageTitle(Journal *journal) {
    int id;
    InputStatus is = inputReadId("Masukkan ID halaman:", ID_PAGE, &id);
    char *msg = inputStatusMessage(is);
    if (is) {
        print(msg);
        return COMMAND_QUIT;
    }

    if (!id) {
        printf("Judul halaman tidak berhasil diubah: halaman P%d tidak boleh diganti.\n", id);
        return COMMAND_QUIT;
    }

    TreeAddress p = getTreeAddress(journal->pages, id);
    if (!p) {
        printf("Judul halaman tidak berhasil diubah: halaman P%d tidak ditemukan.\n", id);
        return COMMAND_QUIT;
    }

    Word title;
    if (inputReadText("Masukkan judul baru:", &title)) {
        printf("Masukan invalid.\n");
    }
    if (!title.length) {
        printf("Judul halaman P%d tidak berhasil diubah: judul tidak boleh kosong.\n", id);
        return COMMAND_QUIT;
    }

    if (title.overflow) {
        printf("Judul tidak berhasil diubah: judul melebihi batas karakter.\n");
        return COMMAND_QUIT;
    }

    char titlec[title.length];
    strCopy(titlec, title.length, title.text);
    switch (pageSetTitle(journal->pages, id, titlec)) {
        case STATUS_OK:
            printf("Judul halaman P%d berhasil diubah menjadi %s.\n", id, title);
            return COMMAND_CHANGED;

        case STATUS_NOT_FOUND:
            return COMMAND_QUIT;

        case STATUS_NOT_ALLOWED:
            return COMMAND_QUIT;

        case STATUS_NO_MEMORY:
            printf("Judul halaman P%d tidak berhasil diubah.\n", id);
            return COMMAND_QUIT;
    }
}

static void blockPrint(Block *b, int pos, void *context) {
    (void)context;
    if (b->type == BLOCK_TEXT) {
        printf("%d. [B%d] TEXT %s\n", pos, b->id, b->text);
    } else {
        printf("%d. [B%d] CHECK [%s] %s\n", pos, b->id, b->checked ? "x" : " ", b->text);
    }
}

static void printSubpage(int id, int depth, void *context) {
    if (!depth) return;
    const PageStore *store = context;
    printf("%*s%s\n", (depth-1)*2, "", pageGetTitle(store, id));
}

CommandResult cmdPageView(Journal *journal) {
    int id;
    InputStatus is = inputReadId("Masukkan ID Halaman:", ID_PAGE, &id);
    char *msg = inputStatusMessage(is);
    if (is) {
        print(msg);
        return COMMAND_QUIT;
    }

    TreeAddress p = getTreeAddress(journal->pages, id);
    if (!p) {
        printf("Halaman P%d tidak ditemukan.\n", id);
        return COMMAND_QUIT;
    }

    printf("[P%d] %s\n", p->info.id, p->info.title);

    printf("Parent: P%d\n", p->parent->info.id);
    
    int depth = depthTree(p);
    TreeAddress *loc = getPathFromRoot(p, depth);
    printf("Lokasi: %s", loc[0]->info.title);
    for (int i = 1; i <= depth; i++) printf(" / %s", loc[i]->info.title);
    printf("\n");

    printf("Tag: ");
    // print tags
    printf("\n");

    printf("Block:\n");
    blockForEachInPage(journal->blocks, id, blockPrint, NULL);

    printf("Subhalaman:%s\n", p->child ? "" : "(kosong)");
    pageForEachInSubtree(journal->pages, id, printSubpage, journal->pages);
    return COMMAND_NO_CHANGE;
}

static void printTree(int id, int depth, void *context) {
    PageStore *store = (PageStore*)context;
    printf("%*s[%d] %s\n", depth*2, "", id, pageGetTitle(store, id));
}

CommandResult cmdTree(Journal *journal) {
    int id;
    InputStatus is = inputReadId("Masukkan ID Halaman:", ID_PAGE, &id);
    char *msg = inputStatusMessage(is);
    if (is) {
        print(msg);
        return COMMAND_QUIT;
    }

    TreeAddress p = getTreeAddress(pageStoreTree(journal->pages), id);
    if (!p) {
        printf("Halaman P%d tidak ditemukan.\n", id);
        return COMMAND_QUIT;
    }

    pageForEachInSubtree(journal->pages, id, printTree, journal->pages);
    return COMMAND_NO_CHANGE;
}

CommandResult cmdPath(Journal *journal) {
    int id;
    InputStatus is = inputReadId("Masukkan ID Halaman:", ID_PAGE, &id);
    char *msg = inputStatusMessage(is);
    if (is) {
        print(msg);
        return COMMAND_QUIT;
    }

    TreeAddress p = getTreeAddress(pageStoreTree(journal->pages), id);
    if (!p) {
        printf("Halaman P%d tidak ditemukan.\n", id);
        return COMMAND_QUIT;
    }

    int depth = depthTree(p);
    TreeAddress *path = getPathFromRoot(p, depth);
    printf("P%d %s", path[0]->info.id, path[0]->info.title);
    for (int i = 1; i <= depth; i++) printf(" / P%d %s", path[i]->info.id, path[i]->info.title);
    printf("\n");
    return COMMAND_NO_CHANGE;
}

struct StatContext {
    int bs;
    int cls;
    int done;
};

static void countBlocks(const Block *block, int position, void *context) {
    (void)position;
    struct StatContext *s = (struct StatContext*)context;
    s->bs++;
    if (block->type) {
        s->cls++;
        if (block->checked) s->done++;
    }
}

static void statsRecv(const BlockStore *store, const TreeAddress p, int *ps, struct StatContext *s) {
    if (!p) return;
    *ps += 1;
    blockForEachInPage(store, p->info.id, countBlocks, s);
    for (TreeAddress q = p->child; q; q = q->sibling) {
        statsRecv(store, q, ps, s);
    }
}

CommandResult cmdPageStats(Journal *journal) {
    int id;
    InputStatus is = inputReadId("Masukkan ID Halaman:", ID_PAGE, &id);
    char *msg = inputStatusMessage(is);
    if (is) {
        print(msg);
        return COMMAND_QUIT;
    }

    TreeAddress p = getTreeAddress(pageStoreTree(journal->pages), id);
    if (!p) {
        printf("Halaman P%d tidak ditemukan.\n", id);
        return COMMAND_QUIT;
    }

    int ps = (id!=0)-1;
    struct StatContext s = {
        .bs   = 0,
        .cls  = 0,
        .done = 0
    };
    statsRecv(journal->blocks, p, &ps, &s);
    printf("Halaman: %d\n", ps);
    printf("Blok: %d\n", s.bs);
    printf("Checklist: %d; selesai: %d\n", s.cls, s.done);
    printf("Kedalaman: %d\n", treeDepth(p));
    return COMMAND_NO_CHANGE;
}

CommandResult cmdPageMove(Journal *journal) {
    // TODO: Minta ID halaman lalu ID parent baru. Tolak P0, parent yang tidak ada, dan siklus.
    // COMMAND_CHANGED bila berhasil.
    int id;
    InputStatus is = inputReadId("Masukkan ID Halaman:", ID_PAGE, &id);
    char *msg = inputStatusMessage(is);
    if (is) {
        print(msg);
        return COMMAND_QUIT;
    }

    if (!id) {
        printf("Halaman P0 tidak boleh dipindahkan.\n");
        return COMMAND_QUIT;
    }

    TreeAddress p = getTreeAddress(pageStoreTree(journal->pages), id);
    if (!p) {
        printf("Halaman tidak berhasil dipindahkan: Halaman P%d tidak ditemukan.\n", id);
        return COMMAND_QUIT;
    }

    int new_parent_id;
    if (new_parent_id == id) {
        printf("ID parent baru tidak boleh sama dengan ID halaman.\n");
        return COMMAND_QUIT;
    }
    InputStatus is1 = inputReadId("Masukkan ID Halaman:", ID_PAGE, &new_parent_id);
    char *msg1 = inputStatusMessage(is1);
    if (is1) {
        print(msg1);
        return COMMAND_QUIT;
    }

    p = getTreeAddress(pageStoreTree(journal->pages), new_parent_id);
    if (!p) {
        printf("Halaman P%d tidak berhasil dipindahkan: halaman parent baru P%d tidak ditemukan.\n", id, new_parent_id);
        return COMMAND_QUIT;
    }

    switch (pageMove(journal->pages, id, new_parent_id)) {
        case STATUS_OK:
            printf("Halaman P%d berhasil dipindahkan.\n", id);
            return COMMAND_CHANGED;

        case STATUS_NOT_FOUND:
            return COMMAND_QUIT;
        
        case STATUS_CYCLE:
            printf("Halaman P%d tidak berhasil dipindahkan: parent baru adalah subhalaman P%d.\n", id, id);
            return COMMAND_QUIT;
    }
}

static void deletePageRecv(Journal *journal, const TreeAddress p) {
    if (!p) return;
    blockRemovePage(journal->blocks, p->info.id);
    tagRemovePage(journal->tags, p->info.id);
    for (TreeAddress q = p->child; q; q = q->sibling) {
        deletePageRecv(journal, q);
    }
}

CommandResult cmdPageDelete(Journal *journal) {
    int id;
    InputStatus is = inputReadId("Masukkan ID Halaman:", ID_PAGE, &id);
    char *msg = inputStatusMessage(is);
    if (is) {
        print(msg);
        return COMMAND_QUIT;
    }

    if (!id) {
        printf("Halaman P0 tidak boleh dihapus.\n");
        return COMMAND_QUIT;
    }

    TreeAddress p = getTreeAddress(pageStoreTree(journal->pages), id);
    if (!p) {
        printf("Halaman P%d tidak ditemukan.\n", id);
        return COMMAND_QUIT;
    }

    int ps = 0;
    struct StatContext s = {
        .bs   = 0,
        .cls  = 0,
        .done = 0
    };
    statsRecv(journal->blocks, p, &ps, &s);
    char prompt[128];
    snprintf(prompt, 128, "Hapus P%d dan subhalamannya: %d halaman dan %d blok? (Y/N)", id, ps, s.bs);
    if (!inputConfirm(prompt)) {
        printf("Halaman P%d dan subhalamannya batal dihapus.\n", id);
        return COMMAND_NO_CHANGE;
    }

    deletePageRecv(journal, p);
    switch (pageDeleteSubtree(journal->pages, id)) {
        case STATUS_OK:
            printf("Halaman P%d dan subhalamannya berhasil dihapus.\n", id);
            return COMMAND_CHANGED;

        case STATUS_NOT_FOUND:
            return COMMAND_QUIT;
        
        case STATUS_NOT_ALLOWED:
            printf("Halaman P0 tidak boleh dihapus.\n");
            return COMMAND_QUIT;
    }
}
