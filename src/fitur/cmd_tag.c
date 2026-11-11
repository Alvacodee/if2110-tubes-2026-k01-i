// BELUM DIIMPLEMENTASIKAN: skeleton. Wajib diisi PIC WP5 (Fauzi).
#include "fitur/cmd_tag.h"

#include <stdio.h>

CommandResult cmdTagAdd(Journal *journal) {
    // TODO: Nama unik, hanya huruf kecil, angka, '_' dan '-'. Ambil ID dengan journalTakeTagId
    // setelah validasi lolos. COMMAND_CHANGED bila berhasil.
    (void)journal;
    printf("Perintah TAGADD belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}

CommandResult cmdTagDelete(Journal *journal) {
    // TODO: Minta konfirmasi Y/N. Halaman pemakainya tidak ikut terhapus. COMMAND_CHANGED bila berhasil.
    (void)journal;
    printf("Perintah TAGDELETE belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}

CommandResult cmdTagList(Journal *journal) {
    // TODO: Tampilkan setiap tag beserta jumlah halaman pemakainya.
    (void)journal;
    printf("Perintah TAGLIST belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}

CommandResult cmdTag(Journal *journal) {
    // TODO: Halaman dan tag harus ada, pasangan ganda ditolak. COMMAND_CHANGED bila berhasil.
    (void)journal;
    printf("Perintah TAG belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}

CommandResult cmdUntag(Journal *journal) {
    // TODO: COMMAND_CHANGED bila berhasil.
    (void)journal;
    printf("Perintah UNTAG belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}

CommandResult cmdPageTags(Journal *journal) {
    // TODO: Urut nama tag.
    (void)journal;
    printf("Perintah PAGETAGS belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}

CommandResult cmdTagPages(Journal *journal) {
    // TODO: Urut ID halaman menaik.
    (void)journal;
    printf("Perintah TAGPAGES belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}
