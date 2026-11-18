#include "core/page.h"

#include <stddef.h>
#include <stdlib.h>

#include "adt/tree.h"
#include "utils/str.h"

struct PageStore {
    Tree tree;
};

typedef struct {
    PageVisitor visitor;
    void        *context;
} VisitorAdapter;

typedef struct {
    int *ids;
    int count;
} IdList;

PageStore *pageStoreCreate(void) {
    PageStore *store = malloc(sizeof(PageStore));
    if (store != NULL) {
        store->tree = treeMake();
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

bool pageExists(const PageStore *store, int id) {
    if (!id) return false;

    return getTreeAddress(store->tree, id);
}

const char *pageGetTitle(const PageStore *store, int id) {
    TreeAddress p = getTreeAddress(store->tree, id);
    if (!p) return NULL;

    return p->info.title;
}

TreeAddress pageGetParent(const PageStore *store, int id) {
    if (!id) return -1;

    TreeAddress p = getTreeAddress(store->tree, id);
    if (!p) return -1;

    return p->parent;
}

Status pageAdd(PageStore *store, int id, int parent_id, const char *title) {
    if (!title || !strLength(title)) return STATUS_NOT_ALLOWED;

    Page page = pageMake(id, title);
    Status s = addPage(store->tree, parent_id, page);
    if (s != STATUS_OK) free(page.title);
    return s;
}

static void countPage(const TreeNode *node, int depth, void *raw)
{
    (void)depth;
    if (node->info.id != 0)
        ((IdList *)raw)->count++;
}

static void collectPage(const TreeNode *node, int depth, void *raw)
{
    (void)depth;
    IdList *list = raw;
    if (node->info.id != 0)
        list->ids[list->count++] = node->info.id;
}

static int compareInt(const void *a, const void *b)
{
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

void pageForEach(const PageStore *store, PageVisitor visitor, void *context)
{
    if (!store || !visitor)
        return;

    IdList list = {NULL, 0};
    treeForEach(store->tree, countPage, &list);
    if (list.count == 0)
        return;

    list.ids = malloc(list.count * sizeof(int));
    if (!list.ids)
        return;
    list.count = 0;
    treeForEach(store->tree, collectPage, &list);

    qsort(list.ids, list.count, sizeof(int), compareInt);
    for (int i = 0; i < list.count; i++)
    {
        visitor(list.ids[i], 0, context);
    }
    free(list.ids);
}

static void adaptNode(const TreeNode *node, int depth, void *raw) {
    VisitorAdapter *a = raw;
    a->visitor(node->info.id, depth, a->context);
}

Status pageForEachInSubtree(const PageStore *store, int id, PageVisitor visitor, void *context) {
    if (!store || !visitor) return STATUS_INVALID;

    TreeAddress start = getTreeAddress(store->tree, id); // P0 is found too
    if (!start) return STATUS_NOT_FOUND;

    VisitorAdapter a = {visitor, context};
    treeForEach(start, adaptNode, &a);
    return STATUS_OK;
}

Status pageSetTitle(PageStore *store, int id, const char *title) {
    if (!strLength(title)) return STATUS_NOT_ALLOWED;

    TreeAddress p = getTreeAddress(store->tree, id);
    if (!p) return STATUS_NOT_FOUND;
    
    return setPageTitle(&p->info, title);
}

Status pageMove(PageStore *store, int id, int new_parent_id) {
    return movePage(store->tree, new_parent_id, id);
}

int pageSubtreeDepth(const PageStore *store, int id) {
    TreeAddress p = getTreeAddress(store->tree, id);
    if (!p) return -1;

    return treeDepth(p);
}

Status pageDeleteSubtree(PageStore *store, int id) {
    if (id == 0) return STATUS_NOT_ALLOWED;

    TreeAddress p = getTreeAddress(store->tree, id);
    if (!p) return STATUS_NOT_FOUND;

    if (p->parent->child != p) {
        TreeAddress sibling = p->parent->child;
        while (sibling->sibling != p) sibling = sibling->sibling;
        sibling->sibling = p->sibling;
    } else {
        TreeAddress parent = p->parent;
        parent->child = p->sibling;
    }

    treeDestroy(p);
    return STATUS_OK;
}
