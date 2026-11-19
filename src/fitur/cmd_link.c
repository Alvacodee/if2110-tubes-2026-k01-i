#include "fitur/cmd_link.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "adt/id.h"
#include "core/link.h"
#include "core/page.h"
#include "io/input.h"

typedef struct {
    const PageStore *pages;
    int count;
} LinkPrintContext;

static void formatPageId(int pageId, char out[ID_TEXT_SIZE]) {
    idFormat(idMake(ID_PAGE, pageId), out);
}

static void printLinkedPageVisitor(int pageId, void *context) {
    LinkPrintContext *ctx = (LinkPrintContext *)context;
    char idText[ID_TEXT_SIZE];
    formatPageId(pageId, idText);

    const char *title = pageGetTitle(ctx->pages, pageId);
    if (title != NULL) {
        printf("[%s] %s\n", idText, title);
    } else {
        printf("[%s]\n", idText);
    }
    ctx->count++;
}

CommandResult cmdLink(Journal *journal) {
    if (journal == NULL || journal->pages == NULL || journal->links == NULL) {
        return COMMAND_NO_CHANGE;
    }

    int sourceId = -1;
    InputStatus inStatus = inputReadId("Masukkan ID halaman sumber:\n", ID_PAGE, &sourceId);
    if (inStatus != INPUT_OK) {
        printf("%s\n", inputStatusMessage(inStatus));
        return COMMAND_NO_CHANGE;
    }
    if (sourceId == ROOT_PAGE_ID) {
        printf("Link gagal: P0 tidak dapat menjadi bagian dari link.\n");
        return COMMAND_NO_CHANGE;
    }
    if (!pageExists(journal->pages, sourceId)) {
        char idText[ID_TEXT_SIZE];
        formatPageId(sourceId, idText);
        printf("Link gagal: halaman %s tidak ditemukan.\n", idText);
        return COMMAND_NO_CHANGE;
    }

    int targetId = -1;
    inStatus = inputReadId("Masukkan ID halaman tujuan:\n", ID_PAGE, &targetId);
    if (inStatus != INPUT_OK) {
        printf("%s\n", inputStatusMessage(inStatus));
        return COMMAND_NO_CHANGE;
    }
    if (targetId == ROOT_PAGE_ID) {
        printf("Link gagal: P0 tidak dapat menjadi bagian dari link.\n");
        return COMMAND_NO_CHANGE;
    }
    if (!pageExists(journal->pages, targetId)) {
        char idText[ID_TEXT_SIZE];
        formatPageId(targetId, idText);
        printf("Link gagal: halaman %s tidak ditemukan.\n", idText);
        return COMMAND_NO_CHANGE;
    }

    Status status = linkAdd(journal->links, sourceId, targetId);
    if (status == STATUS_OK) {
        printf("Link berhasil ditambahkan.\n");
        return COMMAND_CHANGED;
    }
    if (status == STATUS_DUPLICATE) {
        printf("Link gagal: link tersebut sudah ada.\n");
    } else if (status == STATUS_NOT_ALLOWED) {
        printf("Link gagal: halaman tidak dapat menautkan dirinya sendiri.\n");
    } else if (status == STATUS_NO_MEMORY) {
        printf("Link gagal: memori tidak mencukupi.\n");
    } else {
        printf("Link gagal: masukan tidak valid.\n");
    }
    return COMMAND_NO_CHANGE;
}

CommandResult cmdUnlink(Journal *journal) {
    if (journal == NULL || journal->pages == NULL || journal->links == NULL) {
        return COMMAND_NO_CHANGE;
    }

    int sourceId = -1;
    InputStatus inStatus = inputReadId("Masukkan ID halaman sumber:\n", ID_PAGE, &sourceId);
    if (inStatus != INPUT_OK) {
        printf("%s\n", inputStatusMessage(inStatus));
        return COMMAND_NO_CHANGE;
    }
    if (sourceId == ROOT_PAGE_ID) {
        printf("Unlink gagal: P0 tidak dapat menjadi bagian dari link.\n");
        return COMMAND_NO_CHANGE;
    }
    if (!pageExists(journal->pages, sourceId)) {
        char idText[ID_TEXT_SIZE];
        formatPageId(sourceId, idText);
        printf("Unlink gagal: halaman %s tidak ditemukan.\n", idText);
        return COMMAND_NO_CHANGE;
    }

    int targetId = -1;
    inStatus = inputReadId("Masukkan ID halaman tujuan:\n", ID_PAGE, &targetId);
    if (inStatus != INPUT_OK) {
        printf("%s\n", inputStatusMessage(inStatus));
        return COMMAND_NO_CHANGE;
    }
    if (targetId == ROOT_PAGE_ID) {
        printf("Unlink gagal: P0 tidak dapat menjadi bagian dari link.\n");
        return COMMAND_NO_CHANGE;
    }
    if (!pageExists(journal->pages, targetId)) {
        char idText[ID_TEXT_SIZE];
        formatPageId(targetId, idText);
        printf("Unlink gagal: halaman %s tidak ditemukan.\n", idText);
        return COMMAND_NO_CHANGE;
    }

    Status status = linkRemove(journal->links, sourceId, targetId);
    if (status == STATUS_OK) {
        printf("Link berhasil dihapus.\n");
        return COMMAND_CHANGED;
    }

    char srcText[ID_TEXT_SIZE];
    char dstText[ID_TEXT_SIZE];
    formatPageId(sourceId, srcText);
    formatPageId(targetId, dstText);
    printf("Unlink gagal: link dari %s ke %s tidak ditemukan.\n", srcText, dstText);
    return COMMAND_NO_CHANGE;
}

CommandResult cmdLinks(Journal *journal) {
    if (journal == NULL || journal->pages == NULL || journal->links == NULL) {
        return COMMAND_NO_CHANGE;
    }

    int pageId = -1;
    InputStatus inStatus = inputReadId("Masukkan ID halaman:\n", ID_PAGE, &pageId);
    if (inStatus != INPUT_OK) {
        printf("%s\n", inputStatusMessage(inStatus));
        return COMMAND_NO_CHANGE;
    }
    if (pageId == ROOT_PAGE_ID) {
        printf("Gagal menampilkan link: P0 tidak dapat memiliki link.\n");
        return COMMAND_NO_CHANGE;
    }
    if (!pageExists(journal->pages, pageId)) {
        char idText[ID_TEXT_SIZE];
        formatPageId(pageId, idText);
        printf("Gagal menampilkan link: halaman %s tidak ditemukan.\n", idText);
        return COMMAND_NO_CHANGE;
    }

    LinkPrintContext ctx;
    ctx.pages = journal->pages;
    ctx.count = 0;

    linkForEachTarget(journal->links, pageId, printLinkedPageVisitor, &ctx);
    if (ctx.count == 0) {
        printf("Belum ada halaman yang dirujuk.\n");
    }
    return COMMAND_NO_CHANGE;
}

CommandResult cmdBacklinks(Journal *journal) {
    if (journal == NULL || journal->pages == NULL || journal->links == NULL) {
        return COMMAND_NO_CHANGE;
    }

    int pageId = -1;
    InputStatus inStatus = inputReadId("Masukkan ID halaman:\n", ID_PAGE, &pageId);
    if (inStatus != INPUT_OK) {
        printf("%s\n", inputStatusMessage(inStatus));
        return COMMAND_NO_CHANGE;
    }
    if (pageId == ROOT_PAGE_ID) {
        printf("Gagal menampilkan backlink: P0 tidak dapat memiliki link.\n");
        return COMMAND_NO_CHANGE;
    }
    if (!pageExists(journal->pages, pageId)) {
        char idText[ID_TEXT_SIZE];
        formatPageId(pageId, idText);
        printf("Gagal menampilkan backlink: halaman %s tidak ditemukan.\n", idText);
        return COMMAND_NO_CHANGE;
    }

    LinkPrintContext ctx;
    ctx.pages = journal->pages;
    ctx.count = 0;

    linkForEachSource(journal->links, pageId, printLinkedPageVisitor, &ctx);
    if (ctx.count == 0) {
        printf("Belum ada halaman yang merujuk halaman ini.\n");
    }
    return COMMAND_NO_CHANGE;
}

CommandResult cmdLinkPath(Journal *journal) {
    if (journal == NULL || journal->pages == NULL || journal->links == NULL) {
        return COMMAND_NO_CHANGE;
    }

    int sourceId = -1;
    InputStatus inStatus = inputReadId("Masukkan ID halaman sumber:\n", ID_PAGE, &sourceId);
    if (inStatus != INPUT_OK) {
        printf("%s\n", inputStatusMessage(inStatus));
        return COMMAND_NO_CHANGE;
    }
    if (sourceId == ROOT_PAGE_ID) {
        printf("Linkpath gagal: P0 tidak dapat menjadi bagian dari link.\n");
        return COMMAND_NO_CHANGE;
    }
    if (!pageExists(journal->pages, sourceId)) {
        char idText[ID_TEXT_SIZE];
        formatPageId(sourceId, idText);
        printf("Linkpath gagal: halaman %s tidak ditemukan.\n", idText);
        return COMMAND_NO_CHANGE;
    }

    int targetId = -1;
    inStatus = inputReadId("Masukkan ID halaman tujuan:\n", ID_PAGE, &targetId);
    if (inStatus != INPUT_OK) {
        printf("%s\n", inputStatusMessage(inStatus));
        return COMMAND_NO_CHANGE;
    }
    if (targetId == ROOT_PAGE_ID) {
        printf("Linkpath gagal: P0 tidak dapat menjadi bagian dari link.\n");
        return COMMAND_NO_CHANGE;
    }
    if (!pageExists(journal->pages, targetId)) {
        char idText[ID_TEXT_SIZE];
        formatPageId(targetId, idText);
        printf("Linkpath gagal: halaman %s tidak ditemukan.\n", idText);
        return COMMAND_NO_CHANGE;
    }

    int *path = NULL;
    int pageCount = linkShortestPath(journal->links, sourceId, targetId, &path);
    if (pageCount <= 0 || path == NULL) {
        char srcText[ID_TEXT_SIZE];
        char dstText[ID_TEXT_SIZE];
        formatPageId(sourceId, srcText);
        formatPageId(targetId, dstText);
        printf("Tidak ada jalur link dari %s ke %s.\n", srcText, dstText);
        free(path);
        return COMMAND_NO_CHANGE;
    }

    for (int i = 0; i < pageCount; i++) {
        if (i > 0) {
            printf(" -> ");
        }
        char idText[ID_TEXT_SIZE];
        formatPageId(path[i], idText);
        const char *title = pageGetTitle(journal->pages, path[i]);
        if (title != NULL) {
            printf("%s %s", idText, title);
        } else {
            printf("%s", idText);
        }
    }
    printf("\n");
    printf("Panjang: %d link\n", pageCount - 1);

    free(path);
    return COMMAND_NO_CHANGE;
}