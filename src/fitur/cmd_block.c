// BELUM DIIMPLEMENTASIKAN: skeleton. Wajib diisi PIC WP3 (Hugo).
#include "fitur/cmd_block.h"

#include <stdio.h>

CommandResult cmdBlockAdd(Journal *journal) {
    // TODO: Minta ID halaman, tipe (TEXT/CHECK), posisi (1..n+1), lalu teks. Cek halaman dengan pageExists.
    // Ambil ID dengan journalTakeBlockId setelah validasi lolos. COMMAND_CHANGED bila berhasil.
    (void)journal;
    printf("Perintah BLOCKADD belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}

CommandResult cmdBlockEdit(Journal *journal) {
    // TODO: Hanya teks yang berubah. Catat ke riwayat (B04). COMMAND_CHANGED_KEEP_HISTORY bila berhasil.
    (void)journal;
    printf("Perintah BLOCKEDIT belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}

CommandResult cmdBlockMove(Journal *journal) {
    // TODO: Posisi 1..n pada halaman yang sama. Catat ke riwayat (B04).
    // COMMAND_CHANGED_KEEP_HISTORY bila berhasil.
    (void)journal;
    printf("Perintah BLOCKMOVE belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}

CommandResult cmdBlockDelete(Journal *journal) {
    // TODO: COMMAND_CHANGED bila berhasil.
    (void)journal;
    printf("Perintah BLOCKDELETE belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}

CommandResult cmdCheck(Journal *journal) {
    // TODO: Minta ID blok lalu status (TODO/DONE). Blok TEXT ditolak. Catat ke riwayat (B04).
    // COMMAND_CHANGED_KEEP_HISTORY bila berhasil.
    (void)journal;
    printf("Perintah CHECK belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}
