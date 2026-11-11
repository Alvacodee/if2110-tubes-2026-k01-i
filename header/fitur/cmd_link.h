#ifndef FITUR_CMD_LINK_H
#define FITUR_CMD_LINK_H

#include "fitur/command.h"

CommandResult cmdLink(Journal *journal);
CommandResult cmdUnlink(Journal *journal);
CommandResult cmdLinks(Journal *journal);
CommandResult cmdBacklinks(Journal *journal);
CommandResult cmdLinkPath(Journal *journal);

#endif
