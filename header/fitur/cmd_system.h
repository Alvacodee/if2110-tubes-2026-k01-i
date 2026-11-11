#ifndef FITUR_CMD_SYSTEM_H
#define FITUR_CMD_SYSTEM_H

#include <stdbool.h>

#include "fitur/command.h"

// F01: false kalau stdin habis sebelum jurnal berhasil dimuat
bool cmdSystemInit(Journal *journal);

CommandResult cmdHelp(Journal *journal);
CommandResult cmdNew(Journal *journal);
CommandResult cmdQuit(Journal *journal);

#endif
