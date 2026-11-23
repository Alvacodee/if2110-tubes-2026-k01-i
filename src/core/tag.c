#include "core/tag.h"

#include <stddef.h>
#include <stdlib.h>

#include "adt/id.h"
#include "adt/multilist.h"
#include "utils/str.h"


struct TagStore {
    Multilist *relations;
};

TagStore *tagStoreCreate(void) {
    TagStore *store = malloc(sizeof(TagStore));
    if (store == NULL) {
        return NULL;
    }
    store->relations = multilistCreate();
    if (store->relations == NULL) {
        free(store);
        return NULL;
    }
    return store;
}

void tagStoreDestroy(TagStore *store) {
    if (store == NULL) {
        return;
    }
    multilistDestroy(store->relations);
    free(store);
}

int tagStoreCount(const TagStore *store) {
    return store == NULL ? 0 : multilistGroupCount(store->relations);
}

bool tagIsValidName(const char *name) {
    if (name == NULL || name[0] == '\0') {
        return false;
    }
    for (size_t i = 0; name[i] != '\0'; i++) {
        char c = name[i];
        if (!strIsLower(c) && !strIsDigit(c) && c != '_' && c != '-') {
            return false;
        }
    }
    return true;
}

Status tagCreate(TagStore *store, int tagId, const char *name) {
    if (store == NULL || tagId <= 0 || !tagIsValidName(name)) {
        return STATUS_INVALID;
    }
    if (multilistHasGroup(store->relations, tagId) ||
        multilistFindGroupByLabel(store->relations, name) != -1) {
        return STATUS_DUPLICATE;
    }
    if (!multilistAddGroup(store->relations, tagId, name)) {
        return STATUS_NO_MEMORY;
    }
    return STATUS_OK;
}

Status tagAttach(TagStore *store, int pageId, int tagId) {
    if (store == NULL || pageId < 0) {
        return STATUS_INVALID;
    }
    if (pageId == ROOT_PAGE_ID) {
        return STATUS_NOT_ALLOWED;
    }
    if (!multilistHasGroup(store->relations, tagId)) {
        return STATUS_NOT_FOUND;
    }
    if (multilistIsConnected(store->relations, pageId, tagId)) {
        return STATUS_DUPLICATE;
    }
    if (!multilistConnect(store->relations, pageId, tagId)) {
        return STATUS_NO_MEMORY;
    }
    return STATUS_OK;
}

void tagForEach(const TagStore *store, TagVisitor visitor, void *context) {
    if (store == NULL) {
        return;
    }
    multilistForEachGroup(store->relations, visitor, context);
}

void tagForEachOfPage(const TagStore *store, int pageId, TagVisitor visitor, void *context) {
    if (store == NULL) {
        return;
    }
    multilistForEachGroupOfMember(store->relations, pageId, visitor, context);
}

void tagForEachRelation(const TagStore *store, TagRelationVisitor visitor, void *context) {
    if (store == NULL) {
        return;
    }
    multilistForEachRelation(store->relations, visitor, context);
}

void tagRemovePage(TagStore *store, int pageId) {
    if (store == NULL) {
        return;
    }
    multilistRemoveMember(store->relations, pageId);
}

Status tagDelete(TagStore *store, int tagId) {
    if (store == NULL) {
        return STATUS_INVALID;
    }
    if (!multilistRemoveGroup(store->relations, tagId)) {
        return STATUS_NOT_FOUND;
    }
    return STATUS_OK;
}

Status tagDetach(TagStore *store, int pageId, int tagId) {
    if (store == NULL) {
        return STATUS_INVALID;
    }
    if (!multilistHasGroup(store->relations, tagId)) {
        return STATUS_NOT_FOUND;
    }
    if (!multilistDisconnect(store->relations, pageId, tagId)) {
        return STATUS_NOT_FOUND;
    }
    return STATUS_OK;
}

const char *tagGetName(const TagStore *store, int tagId) {
    if (store == NULL) {
        return NULL;
    }
    return multilistGetLabel(store->relations, tagId);
}

int tagCountPages(const TagStore *store, int tagId) {
    if (store == NULL) {
        return 0;
    }
    int size = multilistGroupSize(store->relations, tagId);
    return size < 0 ? 0 : size;
}

void tagForEachPageOfTag(const TagStore *store, int tagId, TagRelationVisitor visitor, void *context) {
    if (store == NULL) {
        return;
    }
    multilistForEachMemberOfGroup(store->relations, tagId, visitor, context);
}

void tagForEachByName(const TagStore *store, TagVisitor visitor, void *context) {
    if (store == NULL) {
        return;
    }
    multilistForEachGroupByLabel(store->relations, visitor, context);
}
