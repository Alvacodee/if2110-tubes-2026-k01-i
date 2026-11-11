#ifndef CORE_HISTORY_H
#define CORE_HISTORY_H

typedef struct History History;

// Dipakai modul lain, ubah lewat diskusi

History *historyCreate(void);
void historyDestroy(History *history);
void historyClear(History *history);

// Untuk WP3, boleh diubah
// TODO: fungsi untuk mencatat BLOCKEDIT, BLOCKMOVE, dan CHECK, serta mengambil aksi untuk UNDO/REDO.
// Penerapannya ke blok dilakukan di fitur/cmd_history.c karena modul core tidak saling include.

#endif
