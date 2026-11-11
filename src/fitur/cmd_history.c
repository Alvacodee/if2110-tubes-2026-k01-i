// BELUM DIIMPLEMENTASIKAN: skeleton. Wajib diisi PIC WP3 (Hugo).
#include "fitur/cmd_history.h"

#include <stdio.h>

CommandResult cmdUndo(Journal *journal) {
    // TODO: B04: ambil aksi dari riwayat undo lalu terapkan kebalikannya ke blok.
    // Riwayat kosong tampilkan pesan. COMMAND_CHANGED_KEEP_HISTORY bila berhasil.
    (void)journal;
    printf("Perintah UNDO belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}

CommandResult cmdRedo(Journal *journal) {
    // TODO: B04: kebalikan UNDO. COMMAND_CHANGED_KEEP_HISTORY bila berhasil.
    (void)journal;
    printf("Perintah REDO belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}
