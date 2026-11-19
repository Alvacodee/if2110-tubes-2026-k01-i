#include "adt/multilist.h"

#include <stddef.h>
#include <stdlib.h>

#include "utils/str.h"

static int compareGroup(const MultilistGroup *a, const MultilistGroup *b) {
    int cmp = strCompare(a->label, b->label);
    if (cmp != 0) {
        return cmp;
    }
    return (a->key > b->key) - (a->key < b->key);
}

static MultilistGroup *findGroup(const Multilist *ml, int groupKey) {
    if (ml == NULL) {
        return NULL;
    }
    MultilistGroup *curr = ml->firstGroup;
    while (curr != NULL && curr->key < groupKey) {
        curr = curr->next;
    }
    if (curr != NULL && curr->key == groupKey) {
        return curr;
    }
    return NULL;
}

static MultilistMember *findMember(const Multilist *ml, int memberKey) {
    if (ml == NULL) {
        return NULL;
    }
    MultilistMember *curr = ml->firstMember;
    while (curr != NULL && curr->key < memberKey) {
        curr = curr->next;
    }
    if (curr != NULL && curr->key == memberKey) {
        return curr;
    }
    return NULL;
}

// Mencari member, kalau belum ada dibuat baru (urut key)
static MultilistMember *getOrCreateMember(Multilist *ml, int memberKey) {
    MultilistMember *prev = NULL;
    MultilistMember *curr = ml->firstMember;

    while (curr != NULL && curr->key < memberKey) {
        prev = curr;
        curr = curr->next;
    }
    if (curr != NULL && curr->key == memberKey) {
        return curr;
    }

    MultilistMember *newMember = malloc(sizeof(MultilistMember));
    if (newMember == NULL) {
        return NULL;
    }
    newMember->key = memberKey;
    newMember->groupCount = 0;
    newMember->firstRelation = NULL;
    newMember->next = curr;

    if (prev == NULL) {
        ml->firstMember = newMember;
    } else {
        prev->next = newMember;
    }
    return newMember;
}

static void removeMemberIfEmpty(Multilist *ml, MultilistMember *target) {
    if (target->firstRelation != NULL) {
        return;
    }
    MultilistMember *prev = NULL;
    MultilistMember *curr = ml->firstMember;
    while (curr != NULL && curr != target) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == NULL) {
        return;
    }
    if (prev == NULL) {
        ml->firstMember = curr->next;
    } else {
        prev->next = curr->next;
    }
    free(curr);
}

// Melepas relasi dari list milik group-nya (memori belum di-free)
static void unlinkFromGroup(MultilistRelation *rel) {
    MultilistGroup *group = rel->group;
    MultilistRelation *prev = NULL;
    MultilistRelation *curr = group->firstRelation;
    while (curr != NULL && curr != rel) {
        prev = curr;
        curr = curr->nextInGroup;
    }
    if (curr == NULL) {
        return;
    }
    if (prev == NULL) {
        group->firstRelation = curr->nextInGroup;
    } else {
        prev->nextInGroup = curr->nextInGroup;
    }
    group->memberCount--;
}

// Melepas relasi dari list milik member-nya (memori belum di-free)
static void unlinkFromMember(MultilistRelation *rel) {
    MultilistMember *member = rel->member;
    MultilistRelation *prev = NULL;
    MultilistRelation *curr = member->firstRelation;
    while (curr != NULL && curr != rel) {
        prev = curr;
        curr = curr->nextInMember;
    }
    if (curr == NULL) {
        return;
    }
    if (prev == NULL) {
        member->firstRelation = curr->nextInMember;
    } else {
        prev->nextInMember = curr->nextInMember;
    }
    member->groupCount--;
}

// Mencari relasi (member, group) lewat list milik group
static MultilistRelation *findRelation(const MultilistGroup *group, int memberKey) {
    MultilistRelation *curr = group->firstRelation;
    while (curr != NULL && curr->member->key < memberKey) {
        curr = curr->nextInGroup;
    }
    if (curr != NULL && curr->member->key == memberKey) {
        return curr;
    }
    return NULL;
}

Multilist *multilistCreate(void) {
    Multilist *ml = malloc(sizeof(Multilist));
    if (ml != NULL) {
        ml->firstGroup = NULL;
        ml->firstMember = NULL;
        ml->groupCount = 0;
        ml->relationCount = 0;
    }
    return ml;
}

void multilistDestroy(Multilist *ml) {
    if (ml == NULL) {
        return;
    }

    // Relasi di-free lewat list member supaya tiap node hanya di-free sekali
    MultilistMember *member = ml->firstMember;
    while (member != NULL) {
        MultilistMember *nextMember = member->next;
        MultilistRelation *rel = member->firstRelation;
        while (rel != NULL) {
            MultilistRelation *nextRel = rel->nextInMember;
            free(rel);
            rel = nextRel;
        }
        free(member);
        member = nextMember;
    }

    MultilistGroup *group = ml->firstGroup;
    while (group != NULL) {
        MultilistGroup *nextGroup = group->next;
        free(group->label);
        free(group);
        group = nextGroup;
    }
    free(ml);
}

int multilistGroupCount(const Multilist *ml) {
    return ml == NULL ? 0 : ml->groupCount;
}

int multilistRelationCount(const Multilist *ml) {
    return ml == NULL ? 0 : ml->relationCount;
}

bool multilistAddGroup(Multilist *ml, int groupKey, const char *label) {
    if (ml == NULL || label == NULL) {
        return false;
    }

    MultilistGroup *prev = NULL;
    MultilistGroup *curr = ml->firstGroup;
    while (curr != NULL && curr->key < groupKey) {
        prev = curr;
        curr = curr->next;
    }
    if (curr != NULL && curr->key == groupKey) {
        return false;
    }

    MultilistGroup *newGroup = malloc(sizeof(MultilistGroup));
    if (newGroup == NULL) {
        return false;
    }
    newGroup->label = strDuplicate(label);
    if (newGroup->label == NULL) {
        free(newGroup);
        return false;
    }
    newGroup->key = groupKey;
    newGroup->memberCount = 0;
    newGroup->firstRelation = NULL;
    newGroup->next = curr;

    if (prev == NULL) {
        ml->firstGroup = newGroup;
    } else {
        prev->next = newGroup;
    }
    ml->groupCount++;
    return true;
}

bool multilistRemoveGroup(Multilist *ml, int groupKey) {
    if (ml == NULL) {
        return false;
    }

    MultilistGroup *prev = NULL;
    MultilistGroup *curr = ml->firstGroup;
    while (curr != NULL && curr->key < groupKey) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == NULL || curr->key != groupKey) {
        return false;
    }

    // Putus semua relasi group ini dari list member masing-masing
    MultilistRelation *rel = curr->firstRelation;
    while (rel != NULL) {
        MultilistRelation *nextRel = rel->nextInGroup;
        MultilistMember *member = rel->member;
        unlinkFromMember(rel);
        removeMemberIfEmpty(ml, member);
        free(rel);
        ml->relationCount--;
        rel = nextRel;
    }

    if (prev == NULL) {
        ml->firstGroup = curr->next;
    } else {
        prev->next = curr->next;
    }
    free(curr->label);
    free(curr);
    ml->groupCount--;
    return true;
}

bool multilistHasGroup(const Multilist *ml, int groupKey) {
    return findGroup(ml, groupKey) != NULL;
}

const char *multilistGetLabel(const Multilist *ml, int groupKey) {
    const MultilistGroup *group = findGroup(ml, groupKey);
    return group == NULL ? NULL : group->label;
}

int multilistFindGroupByLabel(const Multilist *ml, const char *label) {
    if (ml == NULL || label == NULL) {
        return -1;
    }
    const MultilistGroup *curr = ml->firstGroup;
    while (curr != NULL) {
        if (strEquals(curr->label, label)) {
            return curr->key;
        }
        curr = curr->next;
    }
    return -1;
}

int multilistGroupSize(const Multilist *ml, int groupKey) {
    const MultilistGroup *group = findGroup(ml, groupKey);
    return group == NULL ? -1 : group->memberCount;
}

bool multilistConnect(Multilist *ml, int memberKey, int groupKey) {
    MultilistGroup *group = findGroup(ml, groupKey);
    if (group == NULL || findRelation(group, memberKey) != NULL) {
        return false;
    }

    MultilistRelation *rel = malloc(sizeof(MultilistRelation));
    if (rel == NULL) {
        return false;
    }
    MultilistMember *member = getOrCreateMember(ml, memberKey);
    if (member == NULL) {
        free(rel);
        return false;
    }
    rel->group = group;
    rel->member = member;

    // Sisip ke list group, urut key member
    MultilistRelation *prev = NULL;
    MultilistRelation *curr = group->firstRelation;
    while (curr != NULL && curr->member->key < memberKey) {
        prev = curr;
        curr = curr->nextInGroup;
    }
    rel->nextInGroup = curr;
    if (prev == NULL) {
        group->firstRelation = rel;
    } else {
        prev->nextInGroup = rel;
    }
    group->memberCount++;
    prev = NULL;
    curr = member->firstRelation;
    while (curr != NULL && compareGroup(curr->group, group) < 0) {
        prev = curr;
        curr = curr->nextInMember;
    }
    rel->nextInMember = curr;
    if (prev == NULL) {
        member->firstRelation = rel;
    } else {
        prev->nextInMember = rel;
    }
    member->groupCount++;

    ml->relationCount++;
    return true;
}

bool multilistDisconnect(Multilist *ml, int memberKey, int groupKey) {
    MultilistGroup *group = findGroup(ml, groupKey);
    if (group == NULL) {
        return false;
    }
    MultilistRelation *rel = findRelation(group, memberKey);
    if (rel == NULL) {
        return false;
    }

    MultilistMember *member = rel->member;
    unlinkFromGroup(rel);
    unlinkFromMember(rel);
    free(rel);
    ml->relationCount--;
    removeMemberIfEmpty(ml, member);
    return true;
}

bool multilistIsConnected(const Multilist *ml, int memberKey, int groupKey) {
    const MultilistGroup *group = findGroup(ml, groupKey);
    return group != NULL && findRelation(group, memberKey) != NULL;
}

void multilistRemoveMember(Multilist *ml, int memberKey) {
    MultilistMember *member = findMember(ml, memberKey);
    if (member == NULL) {
        return;
    }

    MultilistRelation *rel = member->firstRelation;
    while (rel != NULL) {
        MultilistRelation *nextRel = rel->nextInMember;
        unlinkFromGroup(rel);
        free(rel);
        ml->relationCount--;
        rel = nextRel;
    }
    member->firstRelation = NULL;
    member->groupCount = 0;
    removeMemberIfEmpty(ml, member);
}

void multilistForEachGroup(const Multilist *ml, MultilistGroupVisitor visitor, void *context) {
    if (ml == NULL || visitor == NULL) {
        return;
    }
    const MultilistGroup *curr = ml->firstGroup;
    while (curr != NULL) {
        visitor(curr->key, curr->label, context);
        curr = curr->next;
    }
}

void multilistForEachGroupByLabel(const Multilist *ml, MultilistGroupVisitor visitor, void *context) {
    if (ml == NULL || visitor == NULL) {
        return;
    }

    // Selection tanpa alokasi: tiap putaran ambil group terkecil yang lebih besar dari sebelumnya
    const MultilistGroup *last = NULL;
    for (int i = 0; i < ml->groupCount; i++) {
        const MultilistGroup *best = NULL;
        const MultilistGroup *curr = ml->firstGroup;
        while (curr != NULL) {
            bool afterLast = (last == NULL || compareGroup(curr, last) > 0);
            if (afterLast && (best == NULL || compareGroup(curr, best) < 0)) {
                best = curr;
            }
            curr = curr->next;
        }
        if (best == NULL) {
            return;
        }
        visitor(best->key, best->label, context);
        last = best;
    }
}

void multilistForEachGroupOfMember(const Multilist *ml, int memberKey, MultilistGroupVisitor visitor,
                                   void *context) {
    if (visitor == NULL) {
        return;
    }
    const MultilistMember *member = findMember(ml, memberKey);
    if (member == NULL) {
        return;
    }
    const MultilistRelation *rel = member->firstRelation;
    while (rel != NULL) {
        visitor(rel->group->key, rel->group->label, context);
        rel = rel->nextInMember;
    }
}

void multilistForEachMemberOfGroup(const Multilist *ml, int groupKey, MultilistPairVisitor visitor,
                                   void *context) {
    if (visitor == NULL) {
        return;
    }
    const MultilistGroup *group = findGroup(ml, groupKey);
    if (group == NULL) {
        return;
    }
    const MultilistRelation *rel = group->firstRelation;
    while (rel != NULL) {
        visitor(rel->member->key, groupKey, context);
        rel = rel->nextInGroup;
    }
}

void multilistForEachRelation(const Multilist *ml, MultilistPairVisitor visitor, void *context) {
    if (ml == NULL || visitor == NULL) {
        return;
    }
    const MultilistMember *member = ml->firstMember;
    while (member != NULL) {
        const MultilistRelation *rel = member->firstRelation;
        while (rel != NULL) {
            visitor(member->key, rel->group->key, context);
            rel = rel->nextInMember;
        }
        member = member->next;
    }
}
