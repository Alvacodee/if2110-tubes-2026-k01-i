#ifndef FITUR_CMD_HISTORY_H
#define FITUR_CMD_HISTORY_H

#include "fitur/command.h"

CommandResult cmdUndo(Journal *journal);
CommandResult cmdRedo(Journal *journal);

#endif
