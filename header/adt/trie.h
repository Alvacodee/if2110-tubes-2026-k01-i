#ifndef ADT_TRIE_H
#define ADT_TRIE_H

#include <stdbool.h>

// Trie (prefix tree) untuk SEARCH_PAGE dan SEARCH_TAG (B03).
// Bangun ulang dari data terbaru setiap kali dipanggil supaya selalu sinkron.
//
// Anak disimpan dengan first-child / next-sibling (urut karakter menaik), jadi
// karakter apa pun (spasi, tanda baca) bisa jadi bagian kunci. Huruf A-Z disimpan
// sebagai a-z sehingga pencarian tidak membedakan kapitalisasi.
// Satu kunci boleh punya banyak value karena judul halaman boleh sama.
//
// Contoh "Portal Kampus"(3), "Portal"(7), "Pos"(9):
//   root - p - o - r - t - a - l{7} - ' ' - k - a - m - p - u - s{3}
//                \ s{9}

typedef struct TrieValue {
    int value;
    struct TrieValue *next;
} TrieValue;

typedef struct TrieNode {
    char ch;
    TrieValue *values; // value yang kuncinya berakhir di node ini, urut menaik
    struct TrieNode *firstChild;
    struct TrieNode *nextSibling;
} TrieNode;

typedef struct Trie {
    TrieNode *root;
    int size; // banyak pasangan (kunci, value)
} Trie;

typedef void (*TrieVisitor)(int value, void *context);

// Membuat trie kosong
Trie *trieCreate(void);

// Free seluruh node
void trieDestroy(Trie *trie);

int trieSize(const Trie *trie);

// false kalau kunci kosong, pasangan sudah ada, atau malloc gagal
bool trieInsert(Trie *trie, const char *key, int value);

// Menghapus pasangan lalu memangkas node yang tidak terpakai. false kalau tidak ada.
bool trieRemove(Trie *trie, const char *key, int value);

bool trieContains(const Trie *trie, const char *key, int value);

// Memanggil visitor untuk setiap value yang kuncinya diawali prefix, urut kunci
// (leksikografis, huruf kecil) lalu value menaik. Prefix kosong berarti semuanya.
// Mengembalikan banyak value yang dikunjungi.
int trieForEachWithPrefix(const Trie *trie, const char *prefix, TrieVisitor visitor, void *context);

#endif
