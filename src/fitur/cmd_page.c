// BELUM DIIMPLEMENTASIKAN: skeleton. Wajib diisi PIC WP2 (Dylan).
#include "fitur/cmd_page.h"

#include <stdio.h>

CommandResult cmdPageAdd(Journal *journal) {
    // TODO: Minta ID parent lalu judul. Parent harus P0 atau halaman yang ada, judul tidak kosong.
    // Ambil ID dengan journalTakePageId setelah validasi lolos. COMMAND_CHANGED bila berhasil.
    (void)journal;
    printf("Perintah PAGEADD belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}

CommandResult cmdPageTitle(Journal *journal) {
    // TODO: Minta ID halaman lalu judul baru. P0 tidak boleh diubah. COMMAND_CHANGED bila berhasil.
    (void)journal;
    printf("Perintah PAGETITLE belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}

CommandResult cmdPageView(Journal *journal) {
    // TODO: Tampilkan ID, judul, parent, lokasi (Workspace / ... / judul), tag (core/tag),
    // blok beserta ID dan status checklist (core/block), dan daftar subhalaman.
    (void)journal;
    printf("Perintah PAGEVIEW belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}

CommandResult cmdTree(Journal *journal) {
    // TODO: Tampilkan halaman dan seluruh subhalamannya dengan indentasi per kedalaman. P0 boleh.
    (void)journal;
    printf("Perintah TREE belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}

CommandResult cmdPath(Journal *journal) {
    // TODO: Tampilkan urutan dari P0 Workspace sampai halaman tujuan.
    (void)journal;
    printf("Perintah PATH belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}

CommandResult cmdPageStats(Journal *journal) {
    // TODO: Hitung halaman, blok, checklist, checklist selesai, dan kedalaman pada subtree secara rekursif.
    // Halaman yang dipilih ikut dihitung, P0 tidak.
    (void)journal;
    printf("Perintah PAGESTATS belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}

CommandResult cmdPageMove(Journal *journal) {
    // TODO: Minta ID halaman lalu ID parent baru. Tolak P0, parent yang tidak ada, dan siklus.
    // COMMAND_CHANGED bila berhasil.
    (void)journal;
    printf("Perintah PAGEMOVE belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}

CommandResult cmdPageDelete(Journal *journal) {
    // TODO: Tampilkan jumlah halaman dan blok yang terdampak, minta konfirmasi Y/N.
    // Untuk setiap halaman di subtree panggil blockRemovePage, linkRemovePage, dan tagRemovePage,
    // lalu pageDeleteSubtree. COMMAND_CHANGED bila berhasil.
    (void)journal;
    printf("Perintah PAGEDELETE belum diimplementasikan.\n");
    return COMMAND_NO_CHANGE;
}
