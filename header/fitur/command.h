#ifndef FITUR_COMMAND_H
#define FITUR_COMMAND_H

#include "core/journal.h"

typedef enum {
    COMMAND_NO_CHANGE,
    COMMAND_CHANGED,
    COMMAND_CHANGED_KEEP_HISTORY, // BLOCKEDIT, BLOCKMOVE, CHECK, UNDO, REDO
    COMMAND_QUIT
} CommandResult;

typedef CommandResult (*CommandHandler)(Journal *journal);

void commandRunLoop(Journal *journal);
void commandPrintAll(void);

#endif
