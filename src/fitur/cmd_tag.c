#include "fitur/cmd_tag.h"

#include <stddef.h>
#include <stdio.h>

#include "adt/id.h"
#include "core/page.h"
#include "core/tag.h"
#include "io/input.h"

typedef struct {
    const PageStore *pages;
    const TagStore *tags;
    int count;
} TagPrintContext;

static void formatPageId(int pageId, char out[ID_TEXT_SIZE]) {
    idFormat(idMake(ID_PAGE, pageId), out);
}

static void formatTagId(int tagId, char out[ID_TEXT_SIZE]) {
    idFormat(idMake(ID_TAG, tagId), out);
}

static void printTagVisitor(int tagId, const char *name, void *context) {
    TagPrintContext *ctx = (TagPrintContext *)context;
    char idText[ID_TEXT_SIZE];
    formatTagId(tagId, idText);
    printf("[%s] %s\n", idText, name);
    ctx->count++;
}

static void printTagWithCountVisitor(int tagId, const char *name, void *context) {
    TagPrintContext *ctx = (TagPrintContext *)context;
    char idText[ID_TEXT_SIZE];
    formatTagId(tagId, idText);
    printf("[%s] %s - %d halaman\n", idText, name, tagCountPages(ctx->tags, tagId));
    ctx->count++;
}

static void printPageOfTagVisitor(int pageId, int tagId, void *context) {
    (void)tagId;
    TagPrintContext *ctx = (TagPrintContext *)context;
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

static bool readExistingPage(const Journal *journal, const char *failPrefix, int *pageId) {
    InputStatus inStatus = inputReadId("Masukkan ID halaman:", ID_PAGE, pageId);
    if (inStatus != INPUT_OK) {
        printf("%s\n", inputStatusMessage(inStatus));
        return false;
    }
    if (*pageId == ROOT_PAGE_ID) {
        printf("%s: P0 (Workspace) tidak dapat diberi tag.\n", failPrefix);
        return false;
    }
    if (!pageExists(journal->pages, *pageId)) {
        char idText[ID_TEXT_SIZE];
        formatPageId(*pageId, idText);
        printf("%s: halaman %s tidak ditemukan.\n", failPrefix, idText);
        return false;
    }
    return true;
}

static bool readExistingTag(const Journal *journal, const char *failPrefix, int *tagId) {
    InputStatus inStatus = inputReadId("Masukkan ID tag:", ID_TAG, tagId);
    if (inStatus != INPUT_OK) {
        printf("%s\n", inputStatusMessage(inStatus));
        return false;
    }
    if (tagGetName(journal->tags, *tagId) == NULL) {
        char idText[ID_TEXT_SIZE];
        formatTagId(*tagId, idText);
        printf("%s: tag %s tidak ditemukan.\n", failPrefix, idText);
        return false;
    }
    return true;
}

static bool isJournalReady(const Journal *journal) {
    return journal != NULL && journal->pages != NULL && journal->tags != NULL;
}

CommandResult cmdTagAdd(Journal *journal) {
    if (!isJournalReady(journal)) {
        return COMMAND_NO_CHANGE;
    }

    Word name;
    InputStatus inStatus = inputReadText("Masukkan nama tag:", &name);
    if (inStatus != INPUT_OK) {
        printf("%s\n", inputStatusMessage(inStatus));
        return COMMAND_NO_CHANGE;
    }

    Status status = tagCreate(journal->tags, journal->nextTagId, name.text);
    if (status == STATUS_OK) {
        char idText[ID_TEXT_SIZE];
        formatTagId(journalTakeTagId(journal), idText);
        printf("Tag %s berhasil dibuat.\n", idText);
        return COMMAND_CHANGED;
    }
    if (status == STATUS_INVALID) {
        printf("Tag gagal dibuat: nama hanya boleh berisi huruf kecil, angka, '_', atau '-'.\n");
    } else if (status == STATUS_DUPLICATE) {
        printf("Tag gagal dibuat: tag %s sudah ada.\n", name.text);
    } else {
        printf("Tag gagal dibuat: memori tidak mencukupi.\n");
    }
    return COMMAND_NO_CHANGE;
}

CommandResult cmdTagDelete(Journal *journal) {
    if (!isJournalReady(journal)) {
        return COMMAND_NO_CHANGE;
    }

    int tagId = -1;
    if (!readExistingTag(journal, "Tag gagal dihapus", &tagId)) {
        return COMMAND_NO_CHANGE;
    }

    char prompt[WORD_CAPACITY];
    snprintf(prompt, sizeof(prompt), "Hapus tag %s dari katalog dan seluruh halaman? (Y/N)",
             tagGetName(journal->tags, tagId));
    if (!inputConfirm(prompt)) {
        printf("Penghapusan tag dibatalkan.\n");
        return COMMAND_NO_CHANGE;
    }

    if (tagDelete(journal->tags, tagId) != STATUS_OK) {
        printf("Tag gagal dihapus.\n");
        return COMMAND_NO_CHANGE;
    }
    printf("Tag berhasil dihapus.\n");
    return COMMAND_CHANGED;
}

CommandResult cmdTagList(Journal *journal) {
    if (!isJournalReady(journal)) {
        return COMMAND_NO_CHANGE;
    }

    TagPrintContext ctx;
    ctx.pages = journal->pages;
    ctx.tags = journal->tags;
    ctx.count = 0;

    tagForEachByName(journal->tags, printTagWithCountVisitor, &ctx);
    if (ctx.count == 0) {
        printf("Katalog tag masih kosong.\n");
    }
    return COMMAND_NO_CHANGE;
}

CommandResult cmdTag(Journal *journal) {
    if (!isJournalReady(journal)) {
        return COMMAND_NO_CHANGE;
    }

    int pageId = -1;
    if (!readExistingPage(journal, "Tag gagal dipasang", &pageId)) {
        return COMMAND_NO_CHANGE;
    }
    int tagId = -1;
    if (!readExistingTag(journal, "Tag gagal dipasang", &tagId)) {
        return COMMAND_NO_CHANGE;
    }

    Status status = tagAttach(journal->tags, pageId, tagId);
    if (status == STATUS_OK) {
        printf("Tag berhasil dipasang.\n");
        return COMMAND_CHANGED;
    }

    char pageText[ID_TEXT_SIZE];
    char tagText[ID_TEXT_SIZE];
    formatPageId(pageId, pageText);
    formatTagId(tagId, tagText);
    if (status == STATUS_DUPLICATE) {
        printf("Tag gagal dipasang: %s sudah terpasang pada %s.\n", tagText, pageText);
    } else if (status == STATUS_NO_MEMORY) {
        printf("Tag gagal dipasang: memori tidak mencukupi.\n");
    } else {
        printf("Tag gagal dipasang: masukan tidak valid.\n");
    }
    return COMMAND_NO_CHANGE;
}

CommandResult cmdUntag(Journal *journal) {
    if (!isJournalReady(journal)) {
        return COMMAND_NO_CHANGE;
    }

    int pageId = -1;
    if (!readExistingPage(journal, "Tag gagal dilepas", &pageId)) {
        return COMMAND_NO_CHANGE;
    }
    int tagId = -1;
    if (!readExistingTag(journal, "Tag gagal dilepas", &tagId)) {
        return COMMAND_NO_CHANGE;
    }

    if (tagDetach(journal->tags, pageId, tagId) == STATUS_OK) {
        printf("Tag berhasil dilepas.\n");
        return COMMAND_CHANGED;
    }

    char pageText[ID_TEXT_SIZE];
    char tagText[ID_TEXT_SIZE];
    formatPageId(pageId, pageText);
    formatTagId(tagId, tagText);
    printf("Tag gagal dilepas: %s tidak terpasang pada %s.\n", tagText, pageText);
    return COMMAND_NO_CHANGE;
}

CommandResult cmdPageTags(Journal *journal) {
    if (!isJournalReady(journal)) {
        return COMMAND_NO_CHANGE;
    }

    int pageId = -1;
    if (!readExistingPage(journal, "Gagal menampilkan tag", &pageId)) {
        return COMMAND_NO_CHANGE;
    }

    TagPrintContext ctx;
    ctx.pages = journal->pages;
    ctx.tags = journal->tags;
    ctx.count = 0;

    tagForEachOfPage(journal->tags, pageId, printTagVisitor, &ctx);
    if (ctx.count == 0) {
        char idText[ID_TEXT_SIZE];
        formatPageId(pageId, idText);
        printf("Halaman %s belum memiliki tag.\n", idText);
    }
    return COMMAND_NO_CHANGE;
}

CommandResult cmdTagPages(Journal *journal) {
    if (!isJournalReady(journal)) {
        return COMMAND_NO_CHANGE;
    }

    int tagId = -1;
    if (!readExistingTag(journal, "Gagal menampilkan halaman", &tagId)) {
        return COMMAND_NO_CHANGE;
    }

    TagPrintContext ctx;
    ctx.pages = journal->pages;
    ctx.tags = journal->tags;
    ctx.count = 0;

    tagForEachPageOfTag(journal->tags, tagId, printPageOfTagVisitor, &ctx);
    if (ctx.count == 0) {
        printf("Tag %s belum dipakai halaman mana pun.\n", tagGetName(journal->tags, tagId));
    }
    return COMMAND_NO_CHANGE;
}
