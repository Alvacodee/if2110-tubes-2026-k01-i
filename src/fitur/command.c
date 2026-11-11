#include "fitur/command.h"

#include <stddef.h>
#include <stdio.h>

#include "core/history.h"
#include "fitur/cmd_system.h"
#include "fitur/tui.h"
#include "io/input.h"
#include "utils/str.h"

typedef struct {
    const char *name;
    const char *description;
    CommandHandler handler;
} Command;

static const Command COMMANDS[] = {
    {"HELP", "melihat daftar perintah", cmdHelp},
    {"NEW", "mengosongkan jurnal", cmdNew},
    {"QUIT", "keluar dari program", cmdQuit},
};

static const size_t COMMAND_COUNT = sizeof(COMMANDS) / sizeof(COMMANDS[0]);

static const Command *findCommand(const char *name) {
    for (size_t i = 0; i < COMMAND_COUNT; i++) {
        if (strEquals(COMMANDS[i].name, name)) {
            return &COMMANDS[i];
        }
    }
    return NULL;
}

void commandRunLoop(Journal *journal) {
    bool running = true;
    while (running) {
        Word name;
        InputStatus status = inputReadText(NULL, &name);
        if (status == INPUT_EOF) {
            printf("\n");
            return;
        }
        if (status != INPUT_OK) {
            printf(TUI_RED "%s" TUI_RESET "\n", inputStatusMessage(status));
            continue;
        }

        const Command *command = findCommand(name.text);
        if (command == NULL) {
            printf(TUI_RED "Perintah %s tidak dikenal. Gunakan HELP; untuk melihat daftar perintah."
                   TUI_RESET "\n", name.text);
            continue;
        }

        switch (command->handler(journal)) {
            case COMMAND_NO_CHANGE:
                break;
            case COMMAND_CHANGED:
                journal->dirty = true;
                historyClear(journal->history);
                break;
            case COMMAND_CHANGED_KEEP_HISTORY:
                journal->dirty = true;
                break;
            case COMMAND_QUIT:
                running = false;
                break;
        }
    }
}

void commandPrintAll(void) {
    printf(TUI_BOLD "Daftar perintah:" TUI_RESET "\n");
    for (size_t i = 0; i < COMMAND_COUNT; i++) {
        printf(TUI_CYAN "%s" TUI_RESET " - %s\n", COMMANDS[i].name, COMMANDS[i].description);
    }
}
