#ifndef IO_STORAGE_H
#define IO_STORAGE_H

#include <stdbool.h>

#include "core/journal.h"

#define STORAGE_ERROR_SIZE 256

// Mengisi out dengan jurnal baru dari folder. Kalau gagal, out tidak perlu di-destroy
// dan error berisi pesan untuk pengguna.
bool storageLoad(const char *folder, Journal *out, char error[STORAGE_ERROR_SIZE]);

#endif
