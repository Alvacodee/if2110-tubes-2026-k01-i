#ifndef FITUR_CMD_BLOCK_H
#define FITUR_CMD_BLOCK_H

#include "fitur/command.h"

CommandResult cmdBlockAdd(Journal *journal);
CommandResult cmdBlockEdit(Journal *journal);
CommandResult cmdBlockMove(Journal *journal);
CommandResult cmdBlockDelete(Journal *journal);
CommandResult cmdCheck(Journal *journal);

#endif
