#ifndef FITUR_CMD_STORAGE_H
#define FITUR_CMD_STORAGE_H

#include "fitur/command.h"

CommandResult cmdSave(Journal *journal);
CommandResult cmdLoad(Journal *journal);
CommandResult cmdSaveEncrypted(Journal *journal);
CommandResult cmdLoadEncrypted(Journal *journal);

#endif
