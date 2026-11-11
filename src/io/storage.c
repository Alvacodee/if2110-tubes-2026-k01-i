// BELUM DIIMPLEMENTASIKAN: stub agar build jalan. Wajib diganti PIC WP6 (Samantha).
#include "io/storage.h"

#include <sys/stat.h>

#include "utils/str.h"

bool storageLoad(const char *folder, Journal *out, char error[STORAGE_ERROR_SIZE]) {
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
