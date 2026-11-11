#include "fitur/command.h"

#include <stddef.h>
#include <stdio.h>

#include "core/history.h"
#include "fitur/cmd_block.h"
#include "fitur/cmd_dashboard.h"
#include "fitur/cmd_history.h"
#include "fitur/cmd_keyword.h"
#include "fitur/cmd_link.h"
#include "fitur/cmd_page.h"
#include "fitur/cmd_prefix.h"
#include "fitur/cmd_search.h"
#include "fitur/cmd_storage.h"
#include "fitur/cmd_system.h"
#include "fitur/cmd_tag.h"
#include "fitur/tui.h"
#include "io/input.h"
#include "utils/str.h"

typedef struct {
    const char *name;
    const char *description;
    CommandHandler handler;
} Command;

static const Command COMMANDS[] = {
    {"PAGEADD", "membuat halaman", cmdPageAdd},
    {"PAGETITLE", "mengganti judul halaman", cmdPageTitle},
    {"PAGEVIEW", "melihat isi halaman", cmdPageView},
    {"TREE", "melihat hierarki halaman", cmdTree},
    {"PATH", "melihat jalur halaman", cmdPath},
    {"PAGESTATS", "melihat ringkasan halaman", cmdPageStats},
    {"PAGEMOVE", "memindahkan halaman", cmdPageMove},
    {"PAGEDELETE", "menghapus halaman", cmdPageDelete},

    {"BLOCKADD", "menambah blok", cmdBlockAdd},
    {"BLOCKEDIT", "mengubah teks blok", cmdBlockEdit},
    {"BLOCKMOVE", "memindahkan urutan blok", cmdBlockMove},
    {"BLOCKDELETE", "menghapus blok", cmdBlockDelete},
    {"CHECK", "mengubah status checklist", cmdCheck},
    {"UNDO", "membatalkan perubahan blok terakhir", cmdUndo},
    {"REDO", "menerapkan kembali perubahan yang dibatalkan", cmdRedo},

    {"LINK", "menautkan halaman", cmdLink},
    {"UNLINK", "melepas tautan halaman", cmdUnlink},
    {"LINKS", "melihat halaman yang dirujuk", cmdLinks},
    {"BACKLINKS", "melihat halaman yang merujuk", cmdBacklinks},
    {"LINKPATH", "mencari jalur link terpendek", cmdLinkPath},

    {"TAGADD", "membuat tag", cmdTagAdd},
    {"TAGDELETE", "menghapus tag", cmdTagDelete},
    {"TAGLIST", "melihat katalog tag", cmdTagList},
    {"TAG", "memasang tag pada halaman", cmdTag},
    {"UNTAG", "melepas tag dari halaman", cmdUntag},
    {"PAGETAGS", "melihat tag suatu halaman", cmdPageTags},
    {"TAGPAGES", "melihat halaman pemakai tag", cmdTagPages},

    {"SEARCH", "mencari judul halaman", cmdSearch},
    {"PAGES", "melihat daftar halaman", cmdPages},
    {"SEARCH_PAGE", "mencari awal judul halaman", cmdSearchPage},
    {"SEARCH_TAG", "mencari awal nama tag", cmdSearchTag},
    {"KEYWORDS", "melihat kata yang paling sering muncul", cmdKeywords},
    {"DASHBOARD", "melihat ringkasan jurnal", cmdDashboard},

    {"SAVE", "menyimpan jurnal", cmdSave},
    {"LOAD", "memuat jurnal", cmdLoad},
    {"SAVE_ENCRYPTED", "menyimpan jurnal terenkripsi", cmdSaveEncrypted},
    {"LOAD_ENCRYPTED", "memuat jurnal terenkripsi", cmdLoadEncrypted},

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
