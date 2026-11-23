#include "fitur/cmd_history.h"

#include <stdio.h>

#include "core/block.h"
#include "core/history.h"

static void applyHistoryAction(Journal *journal, const HistoryAction *action, bool isUndo) {
    switch (action->type) {
        case HISTORY_EDIT_TEXT: {
            const char *text = isUndo ? action->oldText : action->newText;
            if (blockEditText(journal->blocks, action->blockId, text) == STATUS_OK) {
                printf("Teks B%d dikembalikan.\n", action->blockId);
            }
            break;
        }
        case HISTORY_MOVE: {
            int targetPos = isUndo ? action->oldPosition : action->newPosition;
            if (blockMove(journal->blocks, action->blockId, targetPos) == STATUS_OK) {
                printf("Posisi B%d dikembalikan ke %d.\n", action->blockId, targetPos);
            }
            break;
        }
        case HISTORY_CHECK: {
            bool targetChecked = isUndo ? action->oldChecked : action->newChecked;
            if (blockSetChecked(journal->blocks, action->blockId, targetChecked) == STATUS_OK) {
                printf("Status B%d dikembalikan ke %s.\n", action->blockId, targetChecked ? "DONE" : "TODO");
            }
            break;
        }
    }
}

CommandResult cmdUndo(Journal *journal) {
    const HistoryAction *action = historyUndo(journal->history);
    if (action == NULL) {
        printf("Tidak ada perubahan yang dapat di-undo.\n");
        return COMMAND_NO_CHANGE;
    }

    applyHistoryAction(journal, action, true);
    return COMMAND_CHANGED_KEEP_HISTORY;
}

CommandResult cmdRedo(Journal *journal) {
    const HistoryAction *action = historyRedo(journal->history);
    if (action == NULL) {
        printf("Tidak ada perubahan yang dapat di-redo.\n");
        return COMMAND_NO_CHANGE;
    }

    applyHistoryAction(journal, action, false);
    return COMMAND_CHANGED_KEEP_HISTORY;
}
