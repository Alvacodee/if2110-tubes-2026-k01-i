#ifndef CORE_JOURNAL_H
#define CORE_JOURNAL_H

#include <stdbool.h>

#include "core/status.h"

// Definisikan di modul masing-masing sebagai `struct PageStore { ... };`
// dan sediakan <nama>Create() serta <nama>Destroy(), contoh: pageStoreCreate()
typedef struct PageStore PageStore;
typedef struct BlockStore BlockStore;
typedef struct LinkGraph LinkGraph;
typedef struct TagStore TagStore;
typedef struct History History;

typedef struct {
    PageStore *pages;
    BlockStore *blocks;
    LinkGraph *links;
    TagStore *tags;
    History *history;
    int nextPageId;
    int nextBlockId;
    int nextTagId;
    bool dirty;
} Journal;

Status journalInit(Journal *journal);
void journalDestroy(Journal *journal);

// Untuk NEW
Status journalClear(Journal *journal);

// Untuk LOAD: isi target lama dibebaskan, source tidak boleh dipakai lagi
void journalReplace(Journal *target, Journal *source);

// Panggil setelah validasi lolos supaya ID tidak terbuang
int journalTakePageId(Journal *journal);
int journalTakeBlockId(Journal *journal);
int journalTakeTagId(Journal *journal);

#endif
