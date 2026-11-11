// BELUM DIIMPLEMENTASIKAN: skeleton. Wajib diisi PIC WP4 (Chatima).
#include "fitur/cmd_link.h"

#include <stdio.h>

CommandResult cmdLink(Journal *journal) {
    // TODO: Minta ID sumber lalu tujuan, keduanya harus halaman yang ada (bukan P0).
    // Tolak link ke diri sendiri dan link ganda. COMMAND_CHANGED bila berhasil.
    (void)journal;
    printf("Perintah LINK belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}

CommandResult cmdUnlink(Journal *journal) {
    // TODO: COMMAND_CHANGED bila berhasil.
    (void)journal;
    printf("Perintah UNLINK belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}

CommandResult cmdLinks(Journal *journal) {
    // TODO: Urut ID menaik. Tampilkan pesan kalau belum ada.
    (void)journal;
    printf("Perintah LINKS belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}

CommandResult cmdBacklinks(Journal *journal) {
    // TODO: Urut ID menaik. Tampilkan pesan kalau belum ada.
    (void)journal;
    printf("Perintah BACKLINKS belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}

CommandResult cmdLinkPath(Journal *journal) {
    // TODO: B05: BFS mengikuti arah link, tampilkan jalur dan panjangnya, atau pesan kalau tidak ada.
    (void)journal;
    printf("Perintah LINKPATH belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}
