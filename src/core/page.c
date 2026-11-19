#include "core/page.h"

#include <stddef.h>
#include <stdlib.h>

#include "adt/id.h"
#include "utils/str.h"

struct PageStore {
    Tree tree;
};

typedef struct {
    PageVisitor visitor;
    void *context;
} VisitorAdapter;

typedef struct {
    int *ids;
    int count;
} IdList;

PageStore *pageStoreCreate(void) {
    PageStore *store = malloc(sizeof(PageStore));
    if (!store) return NULL;

    store->tree = treeMake();
    if (!store->tree) {
        free(store);
        return NULL;
    }
    return store;
}

void pageStoreDestroy(PageStore *store) {
    treeDestroy(store->tree);
    free(store);
}

TreeAddress pageStoreTree(const PageStore *store) {
    return store->tree;
}

static void countPage(const TreeNode *node, int depth, void *raw) {
    (void)depth;
    if (node->info.id != ROOT_PAGE_ID) ((IdList *)raw)->count++;
}

int pageStoreCount(const PageStore *store) {
    IdList list = {NULL, 0};
    treeForEach(store->tree, countPage, &list);
    return list.count;
}

bool pageExists(const PageStore *store, int pageId) {
    if (pageId == ROOT_PAGE_ID) return false;

    return getTreeAddress(store->tree, pageId) != NULL;
}

const char *pageGetTitle(const PageStore *store, int pageId) {
    TreeAddress p = getTreeAddress(store->tree, pageId);
    if (!p) return NULL;

    return p->info.title;
}

int pageGetParent(const PageStore *store, int pageId) {
    if (pageId == ROOT_PAGE_ID) return -1;

    TreeAddress p = getTreeAddress(store->tree, pageId);
    if (!p) return -1;

    return p->parent->info.id;
}

Status pageAdd(PageStore *store, int pageId, int parentId, const char *title) {
    if (pageId <= ROOT_PAGE_ID || !title || strLength(title) == 0) return STATUS_INVALID;

    Page page = pageMake(pageId, title);
    if (!page.title) return STATUS_NO_MEMORY;

    Status status = addPage(store->tree, parentId, page);
    if (status != STATUS_OK) free(page.title);
    return status;
}

static void collectPage(const TreeNode *node, int depth, void *raw) {
    (void)depth;
    IdList *list = raw;
    if (node->info.id != ROOT_PAGE_ID) list->ids[list->count++] = node->info.id;
}

static void sortIds(int *ids, int count) {
    for (int i = 1; i < count; i++) {
        int key = ids[i];
        int j = i - 1;
        while (j >= 0 && ids[j] > key) {
            ids[j + 1] = ids[j];
            j--;
        }
        ids[j + 1] = key;
    }
}

void pageForEach(const PageStore *store, PageVisitor visitor, void *context) {
    if (!store || !visitor) return;

    IdList list = {NULL, pageStoreCount(store)};
    if (list.count == 0) return;

    list.ids = malloc(list.count * sizeof(int));
    if (!list.ids) return;
    list.count = 0;
    treeForEach(store->tree, collectPage, &list);

    sortIds(list.ids, list.count);
    for (int i = 0; i < list.count; i++) visitor(list.ids[i], 0, context);
    free(list.ids);
}

static void adaptNode(const TreeNode *node, int depth, void *raw) {
    VisitorAdapter *adapter = raw;
    adapter->visitor(node->info.id, depth, adapter->context);
}

Status pageForEachInSubtree(const PageStore *store, int pageId, PageVisitor visitor, void *context) {
    if (!store || !visitor) return STATUS_INVALID;

    TreeAddress start = getTreeAddress(store->tree, pageId);
    if (!start) return STATUS_NOT_FOUND;

    VisitorAdapter adapter = {visitor, context};
    treeForEach(start, adaptNode, &adapter);
    return STATUS_OK;
}

Status pageSetTitle(PageStore *store, int pageId, const char *title) {
    if (pageId == ROOT_PAGE_ID) return STATUS_NOT_ALLOWED;
    if (!title || strLength(title) == 0) return STATUS_INVALID;

    TreeAddress p = getTreeAddress(store->tree, pageId);
    if (!p) return STATUS_NOT_FOUND;

    return setPageTitle(&p->info, title);
}

Status pageMove(PageStore *store, int pageId, int newParentId) {
    if (pageId == ROOT_PAGE_ID) return STATUS_NOT_ALLOWED;

    return movePage(store->tree, newParentId, pageId);
}

int pageSubtreeDepth(const PageStore *store, int pageId) {
    TreeAddress p = getTreeAddress(store->tree, pageId);
    if (!p) return -1;

    return treeDepth(p);
}

Status pageDeleteSubtree(PageStore *store, int pageId) {
    if (pageId == ROOT_PAGE_ID) return STATUS_NOT_ALLOWED;

    TreeAddress p = getTreeAddress(store->tree, pageId);
    if (!p) return STATUS_NOT_FOUND;

    if (p->parent->child == p) {
        p->parent->child = p->sibling;
    } else {
        TreeAddress prev = p->parent->child;
        while (prev->sibling != p) prev = prev->sibling;
        prev->sibling = p->sibling;
    }

    treeDestroy(p);
    return STATUS_OK;
}
