#include "adt/trie.h"

#include <stddef.h>
#include <stdlib.h>

#include "utils/str.h"

static TrieNode *createNode(char ch) {
    TrieNode *node = malloc(sizeof(TrieNode));
    if (node != NULL) {
        node->ch = ch;
        node->values = NULL;
        node->firstChild = NULL;
        node->nextSibling = NULL;
    }
    return node;
}

static TrieNode *findChild(const TrieNode *node, char ch) {
    TrieNode *curr = node->firstChild;
    while (curr != NULL && curr->ch < ch) {
        curr = curr->nextSibling;
    }
    if (curr != NULL && curr->ch == ch) {
        return curr;
    }
    return NULL;
}

static TrieNode *getOrCreateChild(TrieNode *node, char ch) {
    TrieNode *prev = NULL;
    TrieNode *curr = node->firstChild;
    while (curr != NULL && curr->ch < ch) {
        prev = curr;
        curr = curr->nextSibling;
    }
    if (curr != NULL && curr->ch == ch) {
        return curr;
    }

    TrieNode *newNode = createNode(ch);
    if (newNode == NULL) {
        return NULL;
    }
    newNode->nextSibling = curr;
    if (prev == NULL) {
        node->firstChild = newNode;
    } else {
        prev->nextSibling = newNode;
    }
    return newNode;
}

// Menelusuri key dari root, NULL kalau jalurnya tidak ada
static TrieNode *walk(const Trie *trie, const char *key) {
    TrieNode *node = trie->root;
    for (size_t i = 0; node != NULL && key[i] != '\0'; i++) {
        node = findChild(node, strToLower(key[i]));
    }
    return node;
}

static bool hasValue(const TrieValue *head, int value) {
    while (head != NULL && head->value < value) {
        head = head->next;
    }
    return head != NULL && head->value == value;
}

// Free node beserta seluruh keturunannya (rekursif)
static void freeSubtree(TrieNode *node) {
    if (node == NULL) {
        return;
    }
    TrieNode *child = node->firstChild;
    while (child != NULL) {
        TrieNode *next = child->nextSibling;
        freeSubtree(child);
        child = next;
    }
    TrieValue *val = node->values;
    while (val != NULL) {
        TrieValue *next = val->next;
        free(val);
        val = next;
    }
    free(node);
}

// Menghapus value dari key[depth..] di bawah node (rekursif).
// *removed menjadi true kalau value ditemukan. Mengembalikan true kalau node
// sekarang kosong (tanpa value dan tanpa anak) sehingga boleh dipangkas pemanggil.
static bool removeRec(TrieNode *node, const char *key, size_t depth, int value, bool *removed) {
    if (key[depth] == '\0') {
        TrieValue *prev = NULL;
        TrieValue *curr = node->values;
        while (curr != NULL && curr->value < value) {
            prev = curr;
            curr = curr->next;
        }
        if (curr != NULL && curr->value == value) {
            if (prev == NULL) {
                node->values = curr->next;
            } else {
                prev->next = curr->next;
            }
            free(curr);
            *removed = true;
        }
    } else {
        char ch = strToLower(key[depth]);
        TrieNode *prev = NULL;
        TrieNode *child = node->firstChild;
        while (child != NULL && child->ch < ch) {
            prev = child;
            child = child->nextSibling;
        }
        if (child != NULL && child->ch == ch && removeRec(child, key, depth + 1, value, removed)) {
            if (prev == NULL) {
                node->firstChild = child->nextSibling;
            } else {
                prev->nextSibling = child->nextSibling;
            }
            free(child);
        }
    }
    return node->values == NULL && node->firstChild == NULL;
}

static void visitRec(const TrieNode *node, TrieVisitor visitor, void *context, int *count) {
    const TrieValue *val = node->values;
    while (val != NULL) {
        if (visitor != NULL) {
            visitor(val->value, context);
        }
        (*count)++;
        val = val->next;
    }
    const TrieNode *child = node->firstChild;
    while (child != NULL) {
        visitRec(child, visitor, context, count);
        child = child->nextSibling;
    }
}

Trie *trieCreate(void) {
    Trie *trie = malloc(sizeof(Trie));
    if (trie == NULL) {
        return NULL;
    }
    trie->root = createNode('\0');
    if (trie->root == NULL) {
        free(trie);
        return NULL;
    }
    trie->size = 0;
    return trie;
}

void trieDestroy(Trie *trie) {
    if (trie == NULL) {
        return;
    }
    freeSubtree(trie->root);
    free(trie);
}

int trieSize(const Trie *trie) {
    return trie == NULL ? 0 : trie->size;
}

bool trieInsert(Trie *trie, const char *key, int value) {
    if (trie == NULL || key == NULL || key[0] == '\0' || trieContains(trie, key, value)) {
        return false;
    }

    TrieNode *node = trie->root;
    for (size_t i = 0; key[i] != '\0'; i++) {
        node = getOrCreateChild(node, strToLower(key[i]));
        if (node == NULL) {
            break;
        }
    }

    TrieValue *newValue = NULL;
    if (node != NULL) {
        newValue = malloc(sizeof(TrieValue));
    }
    if (newValue == NULL) {
        bool ignored = false;
        removeRec(trie->root, key, 0, value, &ignored);
        return false;
    }
    newValue->value = value;

    TrieValue *prev = NULL;
    TrieValue *curr = node->values;
    while (curr != NULL && curr->value < value) {
        prev = curr;
        curr = curr->next;
    }
    newValue->next = curr;
    if (prev == NULL) {
        node->values = newValue;
    } else {
        prev->next = newValue;
    }
    trie->size++;
    return true;
}

bool trieRemove(Trie *trie, const char *key, int value) {
    if (trie == NULL || key == NULL || key[0] == '\0') {
        return false;
    }
    bool removed = false;
    removeRec(trie->root, key, 0, value, &removed);
    if (removed) {
        trie->size--;
    }
    return removed;
}

bool trieContains(const Trie *trie, const char *key, int value) {
    if (trie == NULL || key == NULL || key[0] == '\0') {
        return false;
    }
    const TrieNode *node = walk(trie, key);
    return node != NULL && hasValue(node->values, value);
}

int trieForEachWithPrefix(const Trie *trie, const char *prefix, TrieVisitor visitor, void *context) {
    if (trie == NULL || prefix == NULL) {
        return 0;
    }
    const TrieNode *node = walk(trie, prefix);
    if (node == NULL) {
        return 0;
    }
    int count = 0;
    visitRec(node, visitor, context, &count);
    return count;
}
