#ifndef IO_STORAGE_H
#define IO_STORAGE_H

#include <stdbool.h>

#include "core/journal.h"

#define STORAGE_ERROR_SIZE 256

// Dipakai modul lain, ubah lewat diskusi

// Mengisi out dengan jurnal baru dari folder. Kalau gagal, out tidak perlu di-destroy
// dan error berisi pesan untuk pengguna.
bool storageLoad(const char *folder, Journal *out, char error[STORAGE_ERROR_SIZE]);

// Untuk WP6, boleh diubah

bool storageSave(const Journal *journal, const char *folder, char error[STORAGE_ERROR_SIZE]);
bool storageLoadEncrypted(const char *folder, const char *key, Journal *out, char error[STORAGE_ERROR_SIZE]);
bool storageSaveEncrypted(const Journal *journal, const char *folder, const char *key,
                          char error[STORAGE_ERROR_SIZE]);

#endif
