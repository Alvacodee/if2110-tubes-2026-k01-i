#include "fitur/cmd_system.h"

#include <stdio.h>

#include "core/block.h"
#include "core/page.h"
#include "core/tag.h"
#include "fitur/tui.h"
#include "io/input.h"
#include "io/storage.h"

bool cmdSystemInit(Journal *journal) {
    inputSetPromptColor(TUI_BOLD TUI_CYAN, TUI_RESET);
    tuiPlayIntro();
    printf("Selamat datang di NangorNotes!\n");

    while (true) {
        Word folder;
        InputStatus status = inputReadText("Masukkan folder konfigurasi:", &folder);
        if (status == INPUT_EOF) {
            return false;
        }
        if (status != INPUT_OK) {
            printf(TUI_RED "%s" TUI_RESET "\n", inputStatusMessage(status));
            continue;
        }

        char error[STORAGE_ERROR_SIZE];
        if (!storageLoad(folder.text, journal, error)) {
            printf(TUI_RED "Pemuatan gagal: %s" TUI_RESET "\n", error);
            continue;
        }

        int pageCount = pageStoreCount(journal->pages);
        int blockCount = blockStoreCount(journal->blocks);
        int tagCount = tagStoreCount(journal->tags);
        if (pageCount == 0 && blockCount == 0 && tagCount == 0) {
            printf(TUI_GREEN "Jurnal kosong berhasil dimuat." TUI_RESET "\n");
        } else {
            printf(TUI_GREEN "Konfigurasi berhasil dimuat." TUI_RESET "\n");
            printf("Jurnal berisi %d halaman, %d blok, dan %d tag.\n", pageCount, blockCount, tagCount);
        }
        printf("Ketik " TUI_CYAN "HELP;" TUI_RESET " untuk daftar perintah atau " TUI_CYAN "MENU;" TUI_RESET
               " untuk navigasi dengan angka.\n");
        return true;
    }
}

CommandResult cmdHelp(Journal *journal) {
    (void)journal;
    commandPrintAll();
    return COMMAND_NO_CHANGE;
}

CommandResult cmdNew(Journal *journal) {
    if (!inputConfirm("Kosongkan jurnal saat ini? (Y/N)")) {
        printf("Pengosongan jurnal dibatalkan.\n");
        return COMMAND_NO_CHANGE;
    }

    if (journalClear(journal) != STATUS_OK) {
        printf(TUI_RED "Memori tidak cukup. Jurnal saat ini tetap digunakan." TUI_RESET "\n");
        return COMMAND_NO_CHANGE;
    }
    printf(TUI_GREEN "Jurnal baru berhasil dibuat." TUI_RESET "\n");
    return COMMAND_NO_CHANGE;
}

CommandResult cmdQuit(Journal *journal) {
    if (journal->dirty && !inputConfirm("Ada perubahan yang belum disimpan. Tetap keluar? (Y/N)")) {
        printf("Kembali ke NangorNotes.\n");
        return COMMAND_NO_CHANGE;
    }
    printf("Sampai jumpa!\n");
    return COMMAND_QUIT;
}
