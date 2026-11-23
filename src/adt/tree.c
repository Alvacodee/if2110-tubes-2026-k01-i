#include "adt/tree.h"
#include "utils/str.h"

#include <stdlib.h>

Page pageMake(int id, const char *title) {
    Page page = {
        .id    = id,
        .title = strDuplicate(title)
    };
    return page;
}

TreeAddress treeAddressMake(Page info) {
    TreeAddress p = (TreeAddress)malloc(sizeof(TreeNode));
    if (!p) return NULL;

    p->child   = NULL;
    p->parent  = NULL;
    p->sibling = NULL;
    p->info    = info;
    return p;
}

Tree treeMake(void) {
    Page root = pageMake(0, "Workspace");
    if (!root.title) return NULL;

    Tree t = treeAddressMake(root);
    if (!t) free(root.title);
    return t;
}

void treeAddressDestroy(TreeAddress p) {
    if (!p) return;

    free(p->info.title);
    free(p);
}

void treeDestroy(Tree t) {
    if (!t) return;

    TreeAddress p = t->child;
    while (p) {
        TreeAddress next = p->sibling;
        treeDestroy(p);
        p = next;
    }
    treeAddressDestroy(t);
}

Status setPageTitle(Page *page, const char *newTitle) {
    char *copy = strDuplicate(newTitle);
    if (!copy) return STATUS_NO_MEMORY;

    free(page->title);
    page->title = copy;
    return STATUS_OK;
}

bool isSubtree(const TreeAddress subtree, const TreeAddress p) {
    if (!(p && subtree)) return false;

    TreeAddress q = subtree->parent;
    while (q) {
        if (q == p) return true;

        q = q->parent;
    }
    return false;
}

int treeDepth(const TreeAddress p) {
    if (!p) return 0;

    int max = 0;
    for (TreeAddress q = p->child; q; q = q->sibling) {
        int depth = treeDepth(q) + 1;
        if (depth > max) max = depth;
    }
    return max;
}

int depthTree(const TreeAddress p) {
    int i = 0;
    TreeAddress q = p;
    while (q->parent) {
        q = q->parent;
        i++;
    }
    return i;
}

TreeAddress getTreeAddress(const Tree t, int id) {
    if (!t) return NULL;

    if (t->info.id == id) return t;

    TreeAddress q = getTreeAddress(t->sibling, id);
    if (q) return q;

    return getTreeAddress(t->child, id);
}

TreeAddress *getPathFromRoot(const TreeAddress p, int depth) {
    TreeAddress *res = malloc((depth + 1) * sizeof(TreeAddress));
    if (!res) return NULL;

    TreeAddress q = p;
    while (q) {
        res[depth--] = q;
        q = q->parent;
    }
    return res;
}

static void treeForEachRecv(const TreeNode *p, int depth, TreeVisitor visitor, void *context) {
    visitor(p, depth, context);
    for (TreeAddress q = p->child; q; q = q->sibling) {
        treeForEachRecv(q, depth + 1, visitor, context);
    }
}

void treeForEach(const TreeNode *t, TreeVisitor visitor, void *context) {
    if (!t || !visitor) return;
    treeForEachRecv(t, 0, visitor, context);
}

static void attachChild(TreeAddress parent, TreeAddress p) {
    p->parent = parent;
    if (!parent->child || parent->child->info.id > p->info.id) {
        p->sibling = parent->child;
        parent->child = p;
        return;
    }

    TreeAddress prev = parent->child;
    while (prev->sibling && prev->sibling->info.id < p->info.id) prev = prev->sibling;
    p->sibling = prev->sibling;
    prev->sibling = p;
}

static void detachChild(TreeAddress p) {
    TreeAddress parent = p->parent;
    if (parent->child == p) {
        parent->child = p->sibling;
    } else {
        TreeAddress prev = parent->child;
        while (prev->sibling != p) prev = prev->sibling;
        prev->sibling = p->sibling;
    }
    p->sibling = NULL;
    p->parent = NULL;
}

Status addPage(Tree t, int parentId, Page info) {
    TreeAddress parent = getTreeAddress(t, parentId);
    if (!parent) return STATUS_NOT_FOUND;
    if (getTreeAddress(t, info.id)) return STATUS_DUPLICATE;

    TreeAddress p = treeAddressMake(info);
    if (!p) return STATUS_NO_MEMORY;

    attachChild(parent, p);
    return STATUS_OK;
}

Status movePage(Tree t, int newParentId, int id) {
    TreeAddress parent = getTreeAddress(t, newParentId);
    if (!parent) return STATUS_NOT_FOUND;

    TreeAddress p = getTreeAddress(t, id);
    if (!p) return STATUS_NOT_FOUND;

    if (parent == p || isSubtree(parent, p)) return STATUS_CYCLE;

    detachChild(p);
    attachChild(parent, p);
    return STATUS_OK;
}
