#ifndef CORE_PAGE_H
#define CORE_PAGE_H

#include <stdbool.h>

#include "adt/tree.h"
#include "core/status.h"

typedef struct PageStore PageStore;

// depth dihitung dari halaman awal penelusuran (0)
typedef void (*PageVisitor)(int id, int depth, void *context);

/**
 * @brief Membuat `PageStore` baru dengan `id` `info` `tree` 0 dan `title` `info` `tree` "Workspace".
 * @return `PageStore` baru dengan `id` `info` `tree` 0 dan `title` `info` `tree` "Workspace"
 */
PageStore *pageStoreCreate(void);

/**
 * @brief `I.S.` `store` tidak kosong.\\
 * @brief `F.S.` `store` dan isinya kosong.
 * @param store `PageStore` yang dihapus
 */
void pageStoreDestroy(PageStore *store);

/**
 * @brief Mengembalikan `tree` `store`.
 * @param store `PageStore` di mana `tree` berada
 * @return      `tree` `store`
 */
TreeAddress pageStoreTree(const PageStore *store);

/**
 * @brief Mengembalikan `true` jika `Page` dengan `id` `id` ada dan `id` tidak 0.
 * @param store `PageStore`
 * @param id    `id` yang dicari ada atau tidaknya
 * @return      `true` atau `false`
 */
bool pageExists(const PageStore *store, int id);

/**
 * @brief Mengembalikan `title` dari `TreeAddress` dengan `id` `info` `id`.
 * @param store `PageStore`
 * @param id    `id` dari `info` `TreeAddress`
 * @return      `title` dari `TreeAddress` dengan `id` `info` `id`
 */
const char *pageGetTitle(const PageStore *store, int id);

/**
 * @brief Mengembalikan `parent` dari `TreeAddress` dengan `id` `info` `id`.
 * @param store `PageStore`
 * @param id    `id` dari `info` `TreeAddress` yang `parent`-nya dicari
 * @return      `parent` dari `TreeAddress` dengan `id` `info` `id`
 */
TreeAddress pageGetParent(const PageStore *store, int id);

/**
 * @brief Menambahkan `TreeAddress` dengan `id` `info` `id` dan `title` `info` `title` menjadi `child` `TreeAddress` dengan `id` `info` `parent_id`.
 * @param store     `PageStore`
 * @param id        `id` dari `info` `TreeAddress` yang ditambahkan
 * @param parent_id `id` dari `info` `parent` `TreeAddress` yang ditambahkan
 * @param title     `title` dari `info` `TreeAddress` yang ditambahkan
 * @return          `Status`
 */
Status pageAdd(PageStore *store, int id, int parent_id, const char *title);

void pageForEach(const PageStore *store, PageVisitor visitor, void *context);

Status pageForEachInSubtree(const PageStore *store, int id, PageVisitor visitor, void *context);

/**
 * @brief Mengganti `title` dari `TreeAddress` dengan `id` `info` `id` menjadi `title`.
 * @param store `PageStore`
 * @param id    `id` `info` `TreeAddress` yang `title`-nya diganti
 * @param title `title` `info` `TreeAddress` pengganti `title` lama
 * @return      `Status`
 */
Status pageSetTitle(PageStore *store, int id, const char *title);

/**
 * @brief Memindahkan `TreeAddress` dengan `id` `info` `id` menjadi `child` `TreeAddress` dengan `id` `info` `new_parent_id`.
 * @param store         `PageStore`
 * @param id            `id` `info` `TreeAddress` yang dipindahkan
 * @param new_parent_id `id` `info` `parent` baru `TreeAddress`
 * @return              `Status`
 */
Status pageMove(PageStore *store, int id, int new_parent_id);

/**
 * @brief Mengembalikan kedalaman maksimum `TreeAddress` dengan `id` `info` `id`.
 * @param store `PageStore`
 * @param id    `id` `info` `TreeAddress`
 * @return      kedalaman maksimum `TreeAddress` dengan `id` `info` `id`
 */
int pageSubtreeDepth(const PageStore *store, int id);

/**
 * @brief Menghapus `TreeAddress` dengan `id` `info` `id` dan isinya.
 * @param store `PageStore`
 * @param id    `id` `info` `TreeAddress` yang dihapus
 * @return      `Status`
 */
Status pageDeleteSubtree(PageStore *store, int id);

#endif
