#ifndef CORE_HISTORY_H
#define CORE_HISTORY_H

#include <stdbool.h>

#include "core/status.h"

typedef struct History History;

typedef enum {
    HISTORY_EDIT_TEXT,
    HISTORY_MOVE,
    HISTORY_CHECK
} HistoryActionType;

typedef struct {
    HistoryActionType type;
    int blockId;
    char *oldText;
    char *newText;
    int oldPosition;
    int newPosition;
    bool oldChecked;
    bool newChecked;
} HistoryAction;

// Dipakai modul lain, ubah lewat diskusi

History *historyCreate(void);
void historyDestroy(History *history);
void historyClear(History *history);

// Untuk WP3, boleh diubah

bool historyCanUndo(const History *history);
bool historyCanRedo(const History *history);

Status historyRecordEdit(History *history, int blockId, const char *oldText, const char *newText);
Status historyRecordMove(History *history, int blockId, int oldPosition, int newPosition);
Status historyRecordCheck(History *history, int blockId, bool oldChecked, bool newChecked);

const HistoryAction *historyUndo(History *history);
const HistoryAction *historyRedo(History *history);

#endif
