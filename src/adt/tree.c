#include "adt/tree.h"
#include "utils/str.h"

#include <stdlib.h>

Page pageMake(int id, char *title) {
    Page page = {
        .id    = id,
        .title = strDuplicate(title)
    };
    return page;
}

TreeAddress treeAddressMake(Page info) {
    TreeAddress p = (TreeAddress)malloc(sizeof(TreeNode));
    p->child   = NULL;
    p->parent  = NULL;
    p->sibling = NULL;
    p->info    = info;
    return p;
}

Tree treeMake(void) {
    return treeAddressMake(pageMake(0, "Workspace"));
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

Status setPageTitle(Page *page, char *new_title) {
    char *copy = strDuplicate(new_title);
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

    q = getTreeAddress(t->child, id);
    if (q) return q;

    return NULL;
}

TreeAddress *getPathFromRoot(const TreeAddress p, int depth) {
    TreeAddress *res = malloc((depth+1)*sizeof(TreeAddress));
    TreeAddress q = p;
    while (q) {
        res[depth--] = q;
        q = q->parent;
    }
    return res;
}

static void treeForEachRecv(const TreeNode *p, int depth, TreeVisitor visitor, void *context) {
    visitor(p, depth, context);
    for (TreeAddress q = p->child; q; q = q->sibling)
    {
        treeForEachRecv(q, depth + 1, visitor, context);
    }
}

void treeForEach(const TreeNode *t, TreeVisitor visitor, void *context) {
    if (!t || !visitor) return;
    treeForEachRecv(t, 0, visitor, context);
}

Status addPage(Tree t, int parent_id, Page info) {
    TreeAddress parent = getTreeAddress(t, parent_id);
    if (!parent) return STATUS_NOT_FOUND;

    TreeAddress p = getTreeAddress(t, info.id);
    if (p) return STATUS_DUPLICATE;

    p = treeAddressMake(info);
    if (!p) return STATUS_NO_MEMORY;

    p->parent = parent;
    if (!parent->child) {
        parent->child = p;
    } else {
        parent = parent->child;
        while (parent->sibling) parent = parent->sibling;
        parent->sibling = p;
    }
    return STATUS_OK;
}

Status movePage(Tree t, int new_parent_id, int id) {
    TreeAddress parent = getTreeAddress(t, new_parent_id);
    if (!parent) return STATUS_NOT_FOUND;

    TreeAddress p = getTreeAddress(t, id);
    if (!p) return STATUS_NOT_FOUND;

    if (parent == p || isSubtree(parent, p)) return STATUS_CYCLE;

    TreeAddress old_parent = p->parent;
    if (old_parent->child == p) {
        old_parent->child = p->sibling;
    } else {
        TreeAddress child = old_parent->child;
        while (child->sibling != p) child = child->sibling;
        child->sibling = p->sibling;
    }
    p->sibling = NULL;

    p->parent = parent;
    if (!parent->child) {
        parent->child = p;
    } else {
        TreeAddress sibling = parent->child;
        while (sibling->sibling) sibling = sibling->sibling;
        sibling->sibling = p;
    }
    return STATUS_OK;
}