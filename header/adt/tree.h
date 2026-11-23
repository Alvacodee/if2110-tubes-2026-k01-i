#ifndef ADT_TREE_H
#define ADT_TREE_H

#include <stdbool.h>
#include "core/status.h"

struct treenode;

typedef struct page {
    int  id;
    char *title;
} Page;

typedef struct treenode *TreeAddress;

typedef struct treenode {
    Page        info;
    TreeAddress parent;
    TreeAddress sibling;
    TreeAddress child;
} TreeNode;

typedef struct treenode *Tree;

// Callbacks

/**
 * @brief Callback yang dipanggil untuk setiap node beserta kedalamannya.
 * @param p         `TreeAddress` yang dikunjungi
 * @param depth     kedalaman `p`
 * @param context   data tambahan dari pemanggil
 */
typedef void (*TreeVisitor)(const TreeNode *p, int depth, void *context);

// Constructor

/**
 * @brief Membuat `Page` baru dengan `id` `id` dan `title` `title`.
 * @param id    `id` `Page` baru
 * @param title `title` `Page` baru yang dialokasikan secara dinamis
 * @return      `Page` baru dengan `id` `id` dan `title` `title`
 */
Page pageMake(int id, const char *title);

/**
 * @brief Membuat `TreeAddress` baru dengan `info` `info`.
 * @param info  `info` `TreeAddress` baru
 * @return      `TreeAddress` baru dengan `info` `info`
 */
TreeAddress treeAddressMake(Page info);

/**
 * @brief Membuat `Tree` baru dengan root-nya berisi `Page` dengan `id` 0 dan `title` Workspace.
 * @return `Tree` baru dengan root-nya berisi `Page` dengan `id` 0 dan `title` Workspace
 */
Tree treeMake(void);

// Destructor

/**
 * @brief `I.S.` `p` sembarang.\\
 * @brief `F.S.` `p` dan isinya terhapus.
 * @param p `TreeAddress` yang dihapus
 */
void treeAddressDestroy(TreeAddress p);

/**
 * @brief `I.S.` `t` sembarang.\\
 * @brief `F.S.` `t` dan yang terkait dengan `t` terhapus.
 * @param p `Tree` yang dihapus
 */
void treeDestroy(Tree t);

// Selector

/**
 * @brief Mengembalikan `TreeAddress` dengan `id` `info` `id`.
 * @param t     `Tree`/`TreeAddress` di mana `TreeAddress` yang dicari berada
 * @param id    `id` dari `TreeAddress` yang dicari
 * @return      `TreeAddress` dengan `id` `info` `id`\\
 * @return      `NULL` jika tidak ditemukan
 */
TreeAddress getTreeAddress(const Tree t, int id);

// Mutator

/**
 * @brief Mengubah `title` `page` menjadi `newTitle`.
 * @param page      `Page` yang `title`-nya diubah
 * @param newTitle  `title` baru
 * @return          `Status`
 */
Status setPageTitle(Page *page, const char *newTitle);

// Predikat

/**
 * @brief Mengembalikan `true` jika `subtree` adalah subpohon dari `p`.
 * @param subtree   `TreeAddress` subpohon
 * @param p         `TreeAddress`
 * @return          `true` jika `subtree` subpohon `p`
 */
bool isSubtree(const TreeAddress subtree, const TreeAddress p);

/**
 * @brief Mengembalikan kedalaman maksimum `p`.
 * @param p `TreeAddress` akar pohon
 * @return  Kedalaman maksimum `p`
 */
int treeDepth(const TreeAddress p);

/**
 * @brief Mengembalikan kedalaman `p` dari root.
 * @param p `TreeAddress` yang dicari kedalamannya
 * @return  kedalaman `p` dari root
 */
int depthTree(const TreeAddress p);

/**
 * @brief Mengembalikan path dari root sampai `p`. (free setelah dipakai)
 * @param p     `TreeAddress` yang dicari path-nya
 * @param depth kedalaman `p` dari root
 * @return      path dari root sampai `p`
 */
TreeAddress *getPathFromRoot(const TreeAddress p, int depth);

// ForEach

/**
 * @brief Memanggil `visitor` untuk setiap `TreeAddress` di `t`.
 * @param t         `Tree`
 * @param visitor   `TreeVisitor`
 * @param context   data tambahan dari pemanggil
 */
void treeForEach(const TreeNode *t, TreeVisitor visitor, void *context);

/**
 * @brief Menambahkan `TreeAddress` dengan `info` `info` menjadi anak `TreeAddress` dengan `id` `info` `parentId`.
 * Anak selalu terurut menaik menurut `id`. `STATUS_DUPLICATE` jika `id` sudah ada.
 * @param t         `Tree` di mana `TreeAddress` akan ditambahkan
 * @param parentId  `id` dari parent
 * @param info      `info` dari `TreeAddress` baru
 * @return          `Status`
 */
Status addPage(Tree t, int parentId, Page info);

/**
 * @brief Memindahkan `TreeAddress` dengan `id` `info` `id` menjadi anak `TreeAddress` dengan `id` `info` `newParentId`.
 * Anak selalu terurut menaik menurut `id`.
 * @param t             `Tree` di mana `TreeAddress` berada
 * @param newParentId   `id` dari parent baru
 * @param id            `id` dari `TreeAddress` yang dipindah
 * @return              `Status`
 */
Status movePage(Tree t, int newParentId, int id);

#endif
