#include "fitur/cmd_keyword.h"

#include <stddef.h>
#include <stdio.h>

#include "adt/id.h"
#include "core/block.h"
#include "core/keyword.h"
#include "core/page.h"
#include "io/input.h"

typedef struct {
    const PageStore *pages;
    const BlockStore *blocks;
    KeywordCounter *counter;
    bool oom;
} KeywordCollectContext;

typedef struct {
    int printed;
} KeywordPrintContext;

static void formatPageId(int pageId, char out[ID_TEXT_SIZE]) {
    idFormat(idMake(ID_PAGE, pageId), out);
}

static void collectBlockVisitor(const Block *block, int position, void *context) {
    (void)position;
    KeywordCollectContext *ctx = (KeywordCollectContext *)context;
    if (ctx->oom || block == NULL || block->text == NULL) {
        return;
    }
    if (keywordAddText(ctx->counter, block->text) == STATUS_NO_MEMORY) {
        ctx->oom = true;
    }
}

static void collectPageVisitor(int pageId, int depth, void *context) {
    (void)depth;
    KeywordCollectContext *ctx = (KeywordCollectContext *)context;
    if (ctx->oom || pageId == ROOT_PAGE_ID) {
        return;
    }

    const char *title = pageGetTitle(ctx->pages, pageId);
    if (title != NULL && keywordAddText(ctx->counter, title) == STATUS_NO_MEMORY) {
        ctx->oom = true;
        return;
    }

    blockForEachInPage(ctx->blocks, pageId, collectBlockVisitor, ctx);
}

static void printKeywordVisitor(const char *word, int count, void *context) {
    KeywordPrintContext *ctx = (KeywordPrintContext *)context;
    printf("%s\n", word);
    printf("%d kemunculan\n", count);
    ctx->printed++;
}

CommandResult cmdKeywords(Journal *journal) {
    if (journal == NULL || journal->pages == NULL || journal->blocks == NULL) {
        return COMMAND_NO_CHANGE;
    }

    int pageId = -1;
    InputStatus inStatus = inputReadId("Masukkan ID halaman:\n", ID_PAGE, &pageId);
    if (inStatus != INPUT_OK) {
        printf("%s\n", inputStatusMessage(inStatus));
        return COMMAND_NO_CHANGE;
    }
    if (pageId != ROOT_PAGE_ID && !pageExists(journal->pages, pageId)) {
        char idText[ID_TEXT_SIZE];
        formatPageId(pageId, idText);
        printf("Analisis kata kunci gagal: halaman %s tidak ditemukan.\n", idText);
        return COMMAND_NO_CHANGE;
    }

    int limit = 0;
    inStatus = inputReadInt("Jumlah kata:\n", &limit);
    if (inStatus != INPUT_OK) {
        printf("%s\n", inputStatusMessage(inStatus));
        return COMMAND_NO_CHANGE;
    }
    if (limit <= 0) {
        printf("Analisis kata kunci gagal: jumlah kata harus lebih dari 0.\n");
        return COMMAND_NO_CHANGE;
    }

    KeywordCounter *counter = keywordCounterCreate();
    if (counter == NULL) {
        printf("Analisis kata kunci gagal: memori tidak mencukupi.\n");
        return COMMAND_NO_CHANGE;
    }

    KeywordCollectContext collectCtx;
    collectCtx.pages = journal->pages;
    collectCtx.blocks = journal->blocks;
    collectCtx.counter = counter;
    collectCtx.oom = false;

    pageForEachInSubtree(journal->pages, pageId, collectPageVisitor, &collectCtx);
    if (collectCtx.oom) {
        keywordCounterDestroy(counter);
        printf("Analisis kata kunci gagal: memori tidak mencukupi.\n");
        return COMMAND_NO_CHANGE;
    }

    KeywordPrintContext printCtx;
    printCtx.printed = 0;
    keywordForEachTop(counter, limit, printKeywordVisitor, &printCtx);

    if (printCtx.printed == 0) {
        printf("Tidak ada kata ditemukan.\n");
    }

    keywordCounterDestroy(counter);
    return COMMAND_NO_CHANGE;
}