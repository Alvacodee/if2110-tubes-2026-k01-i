#ifndef FITUR_CMD_PAGE_H
#define FITUR_CMD_PAGE_H

#include "fitur/command.h"

CommandResult cmdPageAdd(Journal *journal);

CommandResult cmdPageTitle(Journal *journal);

CommandResult cmdPageView(Journal *journal);

CommandResult cmdTree(Journal *journal);

CommandResult cmdPath(Journal *journal);

CommandResult cmdPageStats(Journal *journal);

CommandResult cmdPageMove(Journal *journal);

CommandResult cmdPageDelete(Journal *journal);

#endif
