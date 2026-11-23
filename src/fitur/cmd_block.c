#include "fitur/cmd_block.h"

#include <stdio.h>
#include <stdlib.h>

#include "core/block.h"
#include "core/history.h"
#include "core/page.h"
#include "io/input.h"
#include "utils/str.h"

typedef struct {
    int blockId;
    int position;
} FindPositionCtx;

static void findPositionVisitor(const Block *block, int position, void *context) {
    FindPositionCtx *ctx = context;
    if (block->id == ctx->blockId) {
        ctx->position = position;
    }
}

static void printBlockOrderVisitor(const Block *block, int position, void *context) {
    (void)context;
    if (position > 1) {
        printf(", ");
    }
    printf("B%d", block->id);
}

CommandResult cmdBlockAdd(Journal *journal) {
    int pageId;
    InputStatus status = inputReadId("Masukkan ID halaman:", ID_PAGE, &pageId);
    if (status != INPUT_OK) {
        printf("Blok tidak dapat ditambahkan: ID halaman tidak valid.\n");
        return COMMAND_NO_CHANGE;
    }
    if (!pageExists(journal->pages, pageId)) {
        printf("Blok tidak dapat ditambahkan: halaman P%d tidak ditemukan.\n", pageId);
        return COMMAND_NO_CHANGE;
    }

    Word typeWord;
    status = inputReadText("Masukkan tipe blok (TEXT/CHECK):", &typeWord);
    if (status != INPUT_OK) {
        printf("Blok tidak dapat ditambahkan: %s\n", inputStatusMessage(status));
        return COMMAND_NO_CHANGE;
    }

    BlockType type;
    if (strEquals(typeWord.text, "TEXT")) {
        type = BLOCK_TEXT;
    } else if (strEquals(typeWord.text, "CHECK")) {
        type = BLOCK_CHECK;
    } else {
        printf("Blok tidak dapat ditambahkan: tipe blok harus TEXT atau CHECK.\n");
        return COMMAND_NO_CHANGE;
    }

    int position;
    status = inputReadInt("Masukkan posisi:", &position);
    if (status != INPUT_OK) {
        printf("Blok tidak dapat ditambahkan: posisi harus berupa bilangan bulat.\n");
        return COMMAND_NO_CHANGE;
    }

    int maxPos = blockCountInPage(journal->blocks, pageId) + 1;
    if (position < 1 || position > maxPos) {
        printf("Blok tidak dapat ditambahkan: posisi harus di antara 1 sampai %d.\n", maxPos);
        return COMMAND_NO_CHANGE;
    }

    Word textWord;
    status = inputReadText("Masukkan teks:", &textWord);
    if (status != INPUT_OK) {
        printf("Blok tidak dapat ditambahkan: %s\n", inputStatusMessage(status));
        return COMMAND_NO_CHANGE;
    }

    int blockId = journalTakeBlockId(journal);
    Status insertStatus = blockInsert(journal->blocks, blockId, pageId, position, type, textWord.text, false);
    if (insertStatus != STATUS_OK) {
        printf("Blok tidak dapat ditambahkan.\n");
        return COMMAND_NO_CHANGE;
    }

    if (type == BLOCK_CHECK) {
        printf("Blok B%d berhasil ditambahkan dengan status TODO.\n", blockId);
    } else {
        printf("Blok B%d berhasil ditambahkan.\n", blockId);
    }
    return COMMAND_CHANGED;
}

CommandResult cmdBlockEdit(Journal *journal) {
    int blockId;
    InputStatus status = inputReadId("Masukkan ID blok:", ID_BLOCK, &blockId);
    if (status != INPUT_OK) {
        printf("Teks blok tidak dapat diubah: ID blok tidak valid.\n");
        return COMMAND_NO_CHANGE;
    }

    const Block *block = blockFind(journal->blocks, blockId);
    if (block == NULL) {
        printf("Teks blok tidak dapat diubah: blok B%d tidak ditemukan.\n", blockId);
        return COMMAND_NO_CHANGE;
    }

    Word textWord;
    status = inputReadText("Masukkan teks baru:", &textWord);
    if (status != INPUT_OK) {
        printf("Teks blok tidak dapat diubah: %s\n", inputStatusMessage(status));
        return COMMAND_NO_CHANGE;
    }

    char *oldText = strDuplicate(block->text);
    Status editStatus = blockEditText(journal->blocks, blockId, textWord.text);
    if (editStatus != STATUS_OK) {
        free(oldText);
        printf("Teks blok tidak dapat diubah.\n");
        return COMMAND_NO_CHANGE;
    }

    if (oldText != NULL) {
        historyRecordEdit(journal->history, blockId, oldText, textWord.text);
        free(oldText);
    }

    printf("Teks B%d berhasil diubah.\n", blockId);
    return COMMAND_CHANGED_KEEP_HISTORY;
}

CommandResult cmdBlockMove(Journal *journal) {
    int blockId;
    InputStatus status = inputReadId("Masukkan ID blok:", ID_BLOCK, &blockId);
    if (status != INPUT_OK) {
        printf("Blok tidak dapat dipindahkan: ID blok tidak valid.\n");
        return COMMAND_NO_CHANGE;
    }

    const Block *block = blockFind(journal->blocks, blockId);
    if (block == NULL) {
        printf("Blok tidak dapat dipindahkan: blok B%d tidak ditemukan.\n", blockId);
        return COMMAND_NO_CHANGE;
    }
    int pageId = block->pageId;

    int newPosition;
    status = inputReadInt("Masukkan posisi baru:", &newPosition);
    if (status != INPUT_OK) {
        printf("Blok tidak dapat dipindahkan: posisi harus berupa bilangan bulat.\n");
        return COMMAND_NO_CHANGE;
    }

    int maxPos = blockCountInPage(journal->blocks, pageId);
    if (newPosition < 1 || newPosition > maxPos) {
        printf("Blok tidak dapat dipindahkan: posisi harus di antara 1 sampai %d.\n", maxPos);
        return COMMAND_NO_CHANGE;
    }

    FindPositionCtx posCtx = {blockId, 0};
    blockForEachInPage(journal->blocks, pageId, findPositionVisitor, &posCtx);

    Status moveStatus = blockMove(journal->blocks, blockId, newPosition);
    if (moveStatus != STATUS_OK) {
        printf("Blok tidak dapat dipindahkan.\n");
        return COMMAND_NO_CHANGE;
    }

    historyRecordMove(journal->history, blockId, posCtx.position, newPosition);

    printf("B%d berhasil dipindahkan. Urutan blok P%d: ", blockId, pageId);
    blockForEachInPage(journal->blocks, pageId, printBlockOrderVisitor, NULL);
    printf(".\n");
    return COMMAND_CHANGED_KEEP_HISTORY;
}

CommandResult cmdBlockDelete(Journal *journal) {
    int blockId;
    InputStatus status = inputReadId("Masukkan ID blok:", ID_BLOCK, &blockId);
    if (status != INPUT_OK) {
        printf("Blok tidak dapat dihapus: ID blok tidak valid.\n");
        return COMMAND_NO_CHANGE;
    }

    Status delStatus = blockDelete(journal->blocks, blockId);
    if (delStatus == STATUS_NOT_FOUND) {
        printf("Blok tidak dapat dihapus: blok B%d tidak ditemukan.\n", blockId);
        return COMMAND_NO_CHANGE;
    }
    if (delStatus != STATUS_OK) {
        printf("Blok tidak dapat dihapus.\n");
        return COMMAND_NO_CHANGE;
    }

    printf("Blok B%d berhasil dihapus.\n", blockId);
    return COMMAND_CHANGED;
}

CommandResult cmdCheck(Journal *journal) {
    int blockId;
    InputStatus status = inputReadId("Masukkan ID blok:", ID_BLOCK, &blockId);
    if (status != INPUT_OK) {
        printf("Status checklist tidak dapat diubah: ID blok tidak valid.\n");
        return COMMAND_NO_CHANGE;
    }

    const Block *block = blockFind(journal->blocks, blockId);
    if (block == NULL) {
        printf("Status checklist tidak dapat diubah: blok B%d tidak ditemukan.\n", blockId);
        return COMMAND_NO_CHANGE;
    }
    if (block->type == BLOCK_TEXT) {
        printf("Status checklist tidak dapat diubah: blok B%d bertipe TEXT.\n", blockId);
        return COMMAND_NO_CHANGE;
    }

    Word statusWord;
    status = inputReadText("Masukkan status (TODO/DONE):", &statusWord);
    if (status != INPUT_OK) {
        printf("Status checklist tidak dapat diubah: %s\n", inputStatusMessage(status));
        return COMMAND_NO_CHANGE;
    }

    bool checked;
    if (strEquals(statusWord.text, "DONE")) {
        checked = true;
    } else if (strEquals(statusWord.text, "TODO")) {
        checked = false;
    } else {
        printf("Status checklist tidak dapat diubah: status harus TODO atau DONE.\n");
        return COMMAND_NO_CHANGE;
    }

    bool oldChecked = block->checked;
    if (oldChecked == checked) {
        printf("Checklist B%d sudah berstatus %s.\n", blockId, checked ? "DONE" : "TODO");
        return COMMAND_NO_CHANGE;
    }
    Status checkStatus = blockSetChecked(journal->blocks, blockId, checked);
    if (checkStatus != STATUS_OK) {
        printf("Status checklist tidak dapat diubah.\n");
        return COMMAND_NO_CHANGE;
    }

    historyRecordCheck(journal->history, blockId, oldChecked, checked);

    if (checked) {
        printf("Checklist B%d berhasil ditandai selesai.\n", blockId);
    } else {
        printf("Checklist B%d berhasil ditandai belum selesai.\n", blockId);
    }
    return COMMAND_CHANGED_KEEP_HISTORY;
}
