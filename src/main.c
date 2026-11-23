#include "core/journal.h"
#include "fitur/cmd_system.h"
#include "fitur/command.h"

int main(void) {
    Journal journal;
    if (!cmdSystemInit(&journal)) {
        return 0;
    }

    commandRunLoop(&journal);
    journalDestroy(&journal);
    return 0;
}
