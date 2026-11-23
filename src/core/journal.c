#include "core/journal.h"

#include <stddef.h>

#include "core/block.h"
#include "core/history.h"
#include "core/link.h"
#include "core/page.h"
#include "core/tag.h"

Status journalInit(Journal *journal) {
    journal->pages = pageStoreCreate();
    journal->blocks = blockStoreCreate();
    journal->links = linkGraphCreate();
    journal->tags = tagStoreCreate();
    journal->history = historyCreate();
    journal->nextPageId = 1;
    journal->nextBlockId = 1;
    journal->nextTagId = 1;
    journal->dirty = false;

    if (journal->pages == NULL || journal->blocks == NULL || journal->links == NULL ||
        journal->tags == NULL || journal->history == NULL) {
        journalDestroy(journal);
        return STATUS_NO_MEMORY;
    }
    return STATUS_OK;
}

void journalDestroy(Journal *journal) {
    if (journal->pages != NULL) {
        pageStoreDestroy(journal->pages);
    }
    if (journal->blocks != NULL) {
        blockStoreDestroy(journal->blocks);
    }
    if (journal->links != NULL) {
        linkGraphDestroy(journal->links);
    }
    if (journal->tags != NULL) {
        tagStoreDestroy(journal->tags);
    }
    if (journal->history != NULL) {
        historyDestroy(journal->history);
    }

    journal->pages = NULL;
    journal->blocks = NULL;
    journal->links = NULL;
    journal->tags = NULL;
    journal->history = NULL;
}

Status journalClear(Journal *journal) {
    Journal fresh;
    Status status = journalInit(&fresh);
    if (status == STATUS_OK) {
        journalReplace(journal, &fresh);
    }
    return status;
}

void journalReplace(Journal *target, Journal *source) {
    journalDestroy(target);
    *target = *source;
    target->dirty = false;

    source->pages = NULL;
    source->blocks = NULL;
    source->links = NULL;
    source->tags = NULL;
    source->history = NULL;
}

int journalTakePageId(Journal *journal) {
    return journal->nextPageId++;
}

int journalTakeBlockId(Journal *journal) {
    return journal->nextBlockId++;
}

int journalTakeTagId(Journal *journal) {
    return journal->nextTagId++;
}
