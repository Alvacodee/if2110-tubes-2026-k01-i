#include "core/history.h"

#include <stdlib.h>

#include "adt/stack.h"
#include "utils/str.h"

struct History {
    Stack undoStack;
    Stack redoStack;
};

static void historyActionDestroy(HistoryAction *action) {
    free(action->oldText);
    free(action->newText);
    free(action);
}

static void clearStack(Stack *s) {
    while (!stackIsEmpty(*s)) {
        historyActionDestroy(stackPop(s));
    }
}

static HistoryAction *createAction(HistoryActionType type, int blockId) {
    HistoryAction *action = malloc(sizeof(HistoryAction));
    if (action != NULL) {
        action->type = type;
        action->blockId = blockId;
        action->oldText = NULL;
        action->newText = NULL;
        action->oldPosition = 0;
        action->newPosition = 0;
        action->oldChecked = false;
        action->newChecked = false;
    }
    return action;
}

static void recordAction(History *history, HistoryAction *action) {
    stackPush(&history->undoStack, action);
    clearStack(&history->redoStack);
}

History *historyCreate(void) {
    History *history = malloc(sizeof(History));
    if (history != NULL) {
        history->undoStack = stackCreate();
        history->redoStack = stackCreate();
    }
    return history;
}

void historyDestroy(History *history) {
    historyClear(history);
    free(history);
}

void historyClear(History *history) {
    clearStack(&history->undoStack);
    clearStack(&history->redoStack);
}

bool historyCanUndo(const History *history) {
    return !stackIsEmpty(history->undoStack);
}

bool historyCanRedo(const History *history) {
    return !stackIsEmpty(history->redoStack);
}

Status historyRecordEdit(History *history, int blockId, const char *oldText, const char *newText) {
    HistoryAction *action = createAction(HISTORY_EDIT_TEXT, blockId);
    char *oldCopy = strDuplicate(oldText);
    char *newCopy = strDuplicate(newText);
    if (action == NULL || oldCopy == NULL || newCopy == NULL) {
        free(action);
        free(oldCopy);
        free(newCopy);
        return STATUS_NO_MEMORY;
    }

    action->oldText = oldCopy;
    action->newText = newCopy;
    recordAction(history, action);
    return STATUS_OK;
}

Status historyRecordMove(History *history, int blockId, int oldPosition, int newPosition) {
    HistoryAction *action = createAction(HISTORY_MOVE, blockId);
    if (action == NULL) {
        return STATUS_NO_MEMORY;
    }

    action->oldPosition = oldPosition;
    action->newPosition = newPosition;
    recordAction(history, action);
    return STATUS_OK;
}

Status historyRecordCheck(History *history, int blockId, bool oldChecked, bool newChecked) {
    HistoryAction *action = createAction(HISTORY_CHECK, blockId);
    if (action == NULL) {
        return STATUS_NO_MEMORY;
    }

    action->oldChecked = oldChecked;
    action->newChecked = newChecked;
    recordAction(history, action);
    return STATUS_OK;
}

const HistoryAction *historyUndo(History *history) {
    if (!historyCanUndo(history)) {
        return NULL;
    }

    HistoryAction *action = stackPop(&history->undoStack);
    stackPush(&history->redoStack, action);
    return action;
}

const HistoryAction *historyRedo(History *history) {
    if (!historyCanRedo(history)) {
        return NULL;
    }

    HistoryAction *action = stackPop(&history->redoStack);
    stackPush(&history->undoStack, action);
    return action;
}
