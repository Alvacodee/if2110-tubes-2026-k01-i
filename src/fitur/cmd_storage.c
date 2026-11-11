// BELUM DIIMPLEMENTASIKAN: skeleton. Wajib diisi PIC WP6 (Samantha).
#include "fitur/cmd_storage.h"

#include <stdio.h>

CommandResult cmdSave(Journal *journal) {
    // TODO: Panggil storageSave. Bila berhasil set journal->dirty = false. Kembalikan COMMAND_NO_CHANGE.
    (void)journal;
    printf("Perintah SAVE belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}

CommandResult cmdLoad(Journal *journal) {
    // TODO: storageLoad ke Journal sementara, tampilkan ringkasan, minta konfirmasi Y/N.
    // Y: journalReplace; N atau gagal: journalDestroy jurnal sementara. Kembalikan COMMAND_NO_CHANGE.
    (void)journal;
    printf("Perintah LOAD belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}

CommandResult cmdSaveEncrypted(Journal *journal) {
    // TODO: B06: minta folder dan kunci, lalu storageSaveEncrypted.
    (void)journal;
    printf("Perintah SAVE_ENCRYPTED belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}

CommandResult cmdLoadEncrypted(Journal *journal) {
    // TODO: B06: seperti LOAD, dengan storageLoadEncrypted.
    (void)journal;
    printf("Perintah LOAD_ENCRYPTED belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}
