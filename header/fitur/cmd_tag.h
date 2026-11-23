#ifndef FITUR_CMD_TAG_H
#define FITUR_CMD_TAG_H

#include "fitur/command.h"

CommandResult cmdTagAdd(Journal *journal);
CommandResult cmdTagDelete(Journal *journal);
CommandResult cmdTagList(Journal *journal);
CommandResult cmdTag(Journal *journal);
CommandResult cmdUntag(Journal *journal);
CommandResult cmdPageTags(Journal *journal);
CommandResult cmdTagPages(Journal *journal);

#endif
