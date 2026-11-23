#include "fitur/cmd_prefix.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "adt/id.h"
#include "adt/trie.h"
#include "core/page.h"
#include "core/tag.h"
#include "io/input.h"


typedef struct {
    Trie *trie;
    const PageStore *pages;
    bool failed;
} TrieBuildContext;

typedef struct {
    int *items;
    int count;
    int capacity;
} IdCollector;

static void insertPageVisitor(int pageId, int depth, void *context) {
    (void)depth;
    TrieBuildContext *ctx = (TrieBuildContext *)context;
    const char *title = pageGetTitle(ctx->pages, pageId);
    if (title != NULL && title[0] != '\0' && !trieInsert(ctx->trie, title, pageId)) {
        ctx->failed = true;
    }
}

static void insertTagVisitor(int tagId, const char *name, void *context) {
    TrieBuildContext *ctx = (TrieBuildContext *)context;
    if (!trieInsert(ctx->trie, name, tagId)) {
        ctx->failed = true;
    }
}

static void collectIdVisitor(int value, void *context) {
    IdCollector *collector = (IdCollector *)context;
    if (collector->count < collector->capacity) {
        collector->items[collector->count] = value;
        collector->count++;
    }
}

static void sortAscending(int *items, int count) {
    for (int i = 1; i < count; i++) {
        int key = items[i];
        int j = i - 1;
        while (j >= 0 && items[j] > key) {
            items[j + 1] = items[j];
            j--;
        }
        items[j + 1] = key;
    }
}

static bool readPrefix(const char *prompt, Word *prefix) {
    InputStatus inStatus = inputReadText(prompt, prefix);
    if (inStatus != INPUT_OK) {
        printf("%s\n", inputStatusMessage(inStatus));
        return false;
    }
    return true;
}

CommandResult cmdSearchPage(Journal *journal) {
    if (journal == NULL || journal->pages == NULL) {
        return COMMAND_NO_CHANGE;
    }

    Word prefix;
    if (!readPrefix("Masukkan prefix judul:", &prefix)) {
        return COMMAND_NO_CHANGE;
    }

    TrieBuildContext build;
    build.trie = trieCreate();
    build.pages = journal->pages;
    build.failed = false;
    if (build.trie == NULL) {
        printf("Pencarian gagal: memori tidak mencukupi.\n");
        return COMMAND_NO_CHANGE;
    }
    pageForEach(journal->pages, insertPageVisitor, &build);

    IdCollector found;
    found.count = 0;
    found.capacity = trieSize(build.trie);
    found.items = NULL;
    if (found.capacity > 0) {
        found.items = malloc((size_t)found.capacity * sizeof(int));
    }
    if (build.failed || (found.capacity > 0 && found.items == NULL)) {
        printf("Pencarian gagal: memori tidak mencukupi.\n");
        free(found.items);
        trieDestroy(build.trie);
        return COMMAND_NO_CHANGE;
    }

    trieForEachWithPrefix(build.trie, prefix.text, collectIdVisitor, &found);
    sortAscending(found.items, found.count); 

    for (int i = 0; i < found.count; i++) {
        char idText[ID_TEXT_SIZE];
        idFormat(idMake(ID_PAGE, found.items[i]), idText);
        printf("[%s] %s\n", idText, pageGetTitle(journal->pages, found.items[i]));
    }
    if (found.count == 0) {
        printf("Tidak ada halaman yang judulnya diawali \"%s\".\n", prefix.text);
    }

    free(found.items);
    trieDestroy(build.trie);
    return COMMAND_NO_CHANGE;
}

CommandResult cmdSearchTag(Journal *journal) {
    if (journal == NULL || journal->tags == NULL) {
        return COMMAND_NO_CHANGE;
    }

    Word prefix;
    if (!readPrefix("Masukkan prefix tag:", &prefix)) {
        return COMMAND_NO_CHANGE;
    }

    TrieBuildContext build;
    build.trie = trieCreate();
    build.pages = NULL;
    build.failed = false;
    if (build.trie == NULL) {
        printf("Pencarian gagal: memori tidak mencukupi.\n");
        return COMMAND_NO_CHANGE;
    }
    tagForEach(journal->tags, insertTagVisitor, &build);

    IdCollector found;
    found.count = 0;
    found.capacity = trieSize(build.trie);
    found.items = NULL;
    if (found.capacity > 0) {
        found.items = malloc((size_t)found.capacity * sizeof(int));
    }
    if (build.failed || (found.capacity > 0 && found.items == NULL)) {
        printf("Pencarian gagal: memori tidak mencukupi.\n");
        free(found.items);
        trieDestroy(build.trie);
        return COMMAND_NO_CHANGE;
    }

    // Nama tag unik, jadi urutan trie (leksikografis) sudah urut nama
    trieForEachWithPrefix(build.trie, prefix.text, collectIdVisitor, &found);

    for (int i = 0; i < found.count; i++) {
        char idText[ID_TEXT_SIZE];
        idFormat(idMake(ID_TAG, found.items[i]), idText);
        printf("[%s] %s\n", idText, tagGetName(journal->tags, found.items[i]));
    }
    if (found.count == 0) {
        printf("Tidak ada tag yang namanya diawali \"%s\".\n", prefix.text);
    }

    free(found.items);
    trieDestroy(build.trie);
    return COMMAND_NO_CHANGE;
}
