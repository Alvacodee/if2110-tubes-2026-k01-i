// BELUM DIIMPLEMENTASIKAN: skeleton. Wajib diisi PIC WP6 (Samantha).
#include "io/storage.h"

#include <sys/stat.h>

#include "utils/str.h"

bool storageLoad(const char *folder, Journal *out, char error[STORAGE_ERROR_SIZE]) {
    // TODO: baca keenam CSV lewat io/csv. Kalau ada yang tidak valid, destroy jurnal sementara
    // dan isi error, misalnya "parent P9 pada pages.csv tidak ditemukan."
    // - workspace.csv: tepat satu baris, counter lebih besar dari semua ID yang ada
    // - pages.csv: urutan baris bebas, sisipkan berulang sampai semua parent tersedia;
    //   kalau tidak ada kemajuan berarti parent tidak ada atau ada siklus
    // - blocks.csv: kelompokkan per halaman, sisipkan urut posisi, posisi harus 1..n
    // - links.csv, tags.csv, page_tags.csv: halaman dan tag yang dirujuk harus ada
    struct stat info;
    if (stat(folder, &info) != 0 || !S_ISDIR(info.st_mode)) {
        strCopy(error, STORAGE_ERROR_SIZE, "folder tidak ditemukan.");
        return false;
    }
    if (journalInit(out) != STATUS_OK) {
        strCopy(error, STORAGE_ERROR_SIZE, "memori tidak cukup.");
        return false;
    }
    return true;
}

bool storageSave(const Journal *journal, const char *folder, char error[STORAGE_ERROR_SIZE]) {
    // TODO: buat folder bila belum ada (parent directory harus sudah ada), lalu tulis keenam CSV
    (void)journal;
    (void)folder;
    strCopy(error, STORAGE_ERROR_SIZE, "SAVE belum diimplementasikan.");
    return false;
}

bool storageLoadEncrypted(const char *folder, const char *key, Journal *out, char error[STORAGE_ERROR_SIZE]) {
    // TODO: sama seperti storageLoad untuk file *.csv.enc, dengan decoder dari io/cipher
    (void)folder;
    (void)key;
    (void)out;
    strCopy(error, STORAGE_ERROR_SIZE, "LOAD_ENCRYPTED belum diimplementasikan.");
    return false;
}

bool storageSaveEncrypted(const Journal *journal, const char *folder, const char *key,
                          char error[STORAGE_ERROR_SIZE]) {
    // TODO: tulis *.csv.enc di folder terpisah, kunci tidak ikut disimpan
    (void)journal;
    (void)folder;
    (void)key;
    strCopy(error, STORAGE_ERROR_SIZE, "SAVE_ENCRYPTED belum diimplementasikan.");
    return false;
}
