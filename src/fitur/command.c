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
    const char *category;
    const char *name;
    const char *description;
    CommandHandler handler;
} Command;

static CommandResult cmdMenu(Journal *journal);

static const Command COMMANDS[] = {
    {"Halaman", "PAGEADD", "membuat halaman", cmdPageAdd},
    {"Halaman", "PAGETITLE", "mengganti judul halaman", cmdPageTitle},
    {"Halaman", "PAGEVIEW", "melihat isi halaman", cmdPageView},
    {"Halaman", "TREE", "melihat hierarki halaman", cmdTree},
    {"Halaman", "PATH", "melihat jalur halaman", cmdPath},
    {"Halaman", "PAGESTATS", "melihat ringkasan halaman", cmdPageStats},
    {"Halaman", "PAGEMOVE", "memindahkan halaman", cmdPageMove},
    {"Halaman", "PAGEDELETE", "menghapus halaman", cmdPageDelete},

    {"Blok", "BLOCKADD", "menambah blok", cmdBlockAdd},
    {"Blok", "BLOCKEDIT", "mengubah teks blok", cmdBlockEdit},
    {"Blok", "BLOCKMOVE", "memindahkan urutan blok", cmdBlockMove},
    {"Blok", "BLOCKDELETE", "menghapus blok", cmdBlockDelete},
    {"Blok", "CHECK", "mengubah status checklist", cmdCheck},
    {"Blok", "UNDO", "membatalkan perubahan blok terakhir", cmdUndo},
    {"Blok", "REDO", "menerapkan kembali perubahan yang dibatalkan", cmdRedo},

    {"Link", "LINK", "menautkan halaman", cmdLink},
    {"Link", "UNLINK", "melepas tautan halaman", cmdUnlink},
    {"Link", "LINKS", "melihat halaman yang dirujuk", cmdLinks},
    {"Link", "BACKLINKS", "melihat halaman yang merujuk", cmdBacklinks},
    {"Link", "LINKPATH", "mencari jalur link terpendek", cmdLinkPath},

    {"Tag", "TAGADD", "membuat tag", cmdTagAdd},
    {"Tag", "TAGDELETE", "menghapus tag", cmdTagDelete},
    {"Tag", "TAGLIST", "melihat katalog tag", cmdTagList},
    {"Tag", "TAG", "memasang tag pada halaman", cmdTag},
    {"Tag", "UNTAG", "melepas tag dari halaman", cmdUntag},
    {"Tag", "PAGETAGS", "melihat tag suatu halaman", cmdPageTags},
    {"Tag", "TAGPAGES", "melihat halaman pemakai tag", cmdTagPages},

    {"Pencarian dan Analisis", "SEARCH", "mencari judul halaman", cmdSearch},
    {"Pencarian dan Analisis", "PAGES", "melihat daftar halaman", cmdPages},
    {"Pencarian dan Analisis", "SEARCH_PAGE", "mencari awal judul halaman", cmdSearchPage},
    {"Pencarian dan Analisis", "SEARCH_TAG", "mencari awal nama tag", cmdSearchTag},
    {"Pencarian dan Analisis", "KEYWORDS", "melihat kata yang paling sering muncul", cmdKeywords},
    {"Pencarian dan Analisis", "DASHBOARD", "melihat ringkasan jurnal", cmdDashboard},

    {"Penyimpanan", "SAVE", "menyimpan jurnal", cmdSave},
    {"Penyimpanan", "LOAD", "memuat jurnal", cmdLoad},
    {"Penyimpanan", "SAVE_ENCRYPTED", "menyimpan jurnal terenkripsi", cmdSaveEncrypted},
    {"Penyimpanan", "LOAD_ENCRYPTED", "memuat jurnal terenkripsi", cmdLoadEncrypted},

    {"Umum", "HELP", "melihat daftar perintah", cmdHelp},
    {"Umum", "MENU", "membuka menu navigasi perintah", cmdMenu},
    {"Umum", "NEW", "mengosongkan jurnal", cmdNew},
    {"Umum", "QUIT", "keluar dari program", cmdQuit},
};

#define COMMAND_COUNT (sizeof(COMMANDS) / sizeof(COMMANDS[0]))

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
        if (journal->dirty) {
            printf(TUI_YELLOW "*" TUI_RESET);
        }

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

// Kategori unik sesuai urutan kemunculan di tabel
static size_t collectCategories(const char *categories[], size_t capacity) {
    size_t count = 0;
    for (size_t i = 0; i < COMMAND_COUNT; i++) {
        if (count == 0 || !strEquals(categories[count - 1], COMMANDS[i].category)) {
            if (count == capacity) {
                break;
            }
            categories[count++] = COMMANDS[i].category;
        }
    }
    return count;
}

void commandPrintAll(void) {
    const char *categories[COMMAND_COUNT];
    size_t categoryCount = collectCategories(categories, COMMAND_COUNT);

    tuiPrintBox("Daftar Perintah NangorNotes");
    for (size_t c = 0; c < categoryCount; c++) {
        tuiPrintSection(categories[c]);
        for (size_t i = 0; i < COMMAND_COUNT; i++) {
            if (strEquals(COMMANDS[i].category, categories[c])) {
                printf("  " TUI_CYAN "%-15s" TUI_RESET " %s\n", COMMANDS[i].name, COMMANDS[i].description);
            }
        }
    }
    printf("Akhiri setiap masukan dengan ';'. Tanda " TUI_YELLOW "*" TUI_RESET
           " sebelum >>> berarti ada perubahan yang belum disimpan.\n");
}

static bool readMenuChoice(const char *prompt, int max, int *choice) {
    while (true) {
        InputStatus status = inputReadInt(prompt, choice);
        if (status == INPUT_EOF) {
            return false;
        }
        if (status == INPUT_OK && *choice >= 0 && *choice <= max) {
            return true;
        }
        printf(TUI_RED "Pilihan harus angka 0 sampai %d." TUI_RESET "\n", max);
    }
}

static CommandResult cmdMenu(Journal *journal) {
    const char *categories[COMMAND_COUNT];
    size_t categoryCount = collectCategories(categories, COMMAND_COUNT);

    while (true) {
        tuiPrintBox("Menu NangorNotes");
        for (size_t c = 0; c < categoryCount; c++) {
            printf("  " TUI_CYAN "%zu." TUI_RESET " %s\n", c + 1, categories[c]);
        }
        printf("  " TUI_CYAN "0." TUI_RESET " Keluar dari menu\n");

        int category;
        if (!readMenuChoice("Pilih kategori:", (int)categoryCount, &category) || category == 0) {
            return COMMAND_NO_CHANGE;
        }

        const Command *options[COMMAND_COUNT];
        int optionCount = 0;
        tuiPrintSection(categories[category - 1]);
        for (size_t i = 0; i < COMMAND_COUNT; i++) {
            if (strEquals(COMMANDS[i].category, categories[category - 1]) && COMMANDS[i].handler != cmdMenu) {
                options[optionCount++] = &COMMANDS[i];
                printf("  " TUI_CYAN "%d." TUI_RESET " %-15s %s\n", optionCount, COMMANDS[i].name,
                       COMMANDS[i].description);
            }
        }
        printf("  " TUI_CYAN "0." TUI_RESET " Kembali\n");

        int choice;
        if (!readMenuChoice("Pilih perintah:", optionCount, &choice)) {
            return COMMAND_NO_CHANGE;
        }
        if (choice > 0) {
            return options[choice - 1]->handler(journal);
        }
    }
}
