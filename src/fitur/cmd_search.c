// BELUM DIIMPLEMENTASIKAN: skeleton. Wajib diisi PIC WP6 (Samantha).
#include "fitur/cmd_search.h"

#include <stdio.h>

CommandResult cmdSearch(Journal *journal) {
    // TODO: Substring tanpa beda kapitalisasi (strContainsIgnoreCase), hasil urut ID menaik
    // beserta parent. Tampilkan pesan kalau tidak ditemukan.
    (void)journal;
    printf("Perintah SEARCH belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}

CommandResult cmdPages(Journal *journal) {
    // TODO: Urut ID atau TITLE, ASC atau DESC. TITLE tanpa beda kapitalisasi, judul sama urut ID kecil dulu.
    (void)journal;
    printf("Perintah PAGES belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}
