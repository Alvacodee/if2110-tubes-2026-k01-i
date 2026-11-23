#ifndef ADT_MULTILIST_H
#define ADT_MULTILIST_H

#include <stdbool.h>

// Multilist untuk relasi many-to-many antara Group dan Member.
// Di NangorNotes: Group = tag, Member = halaman.
//
//   firstGroup -> [G1 "anomali"] -> [G2 "rencana"]
//                      |                 |
//   firstMember        v                 v
//   [M1] ---------> (M1,G1)              |
//   [M2] -----------------------------> (M2,G2)
//   [M3] ---------> (M3,G1)
//
// Satu pasangan disimpan sebagai SATU node relasi yang ada di dua list sekaligus:
// - nextInGroup : relasi lain milik group yang sama, urut key member menaik
// - nextInMember: relasi lain milik member yang sama, urut label group (lalu key)
// Group urut key menaik. Member hanya ada selama punya minimal satu relasi.

typedef struct MultilistRelation {
    struct MultilistGroup *group;
    struct MultilistMember *member;
    struct MultilistRelation *nextInGroup;
    struct MultilistRelation *nextInMember;
} MultilistRelation;

typedef struct MultilistGroup {
    int key;
    char *label;
    int memberCount;
    MultilistRelation *firstRelation;
    struct MultilistGroup *next;
} MultilistGroup;

typedef struct MultilistMember {
    int key;
    int groupCount;
    MultilistRelation *firstRelation;
    struct MultilistMember *next;
} MultilistMember;

typedef struct Multilist {
    MultilistGroup *firstGroup;
    MultilistMember *firstMember;
    int groupCount;
    int relationCount;
} Multilist;

typedef void (*MultilistGroupVisitor)(int groupKey, const char *label, void *context);
// Urutan parameter (member, group) supaya sama dengan (pageId, tagId)
typedef void (*MultilistPairVisitor)(int memberKey, int groupKey, void *context);

// Membuat multilist kosong
Multilist *multilistCreate(void);

// Free seluruh group, member, dan relasi
void multilistDestroy(Multilist *ml);

int multilistGroupCount(const Multilist *ml);
int multilistRelationCount(const Multilist *ml);

// Menambah group baru (label disalin). false kalau key sudah ada atau malloc gagal.
// Keunikan label dicek pemanggil lewat multilistFindGroupByLabel.
bool multilistAddGroup(Multilist *ml, int groupKey, const char *label);

// Menghapus group beserta seluruh relasinya. Member lain tidak ikut terhapus.
bool multilistRemoveGroup(Multilist *ml, int groupKey);

bool multilistHasGroup(const Multilist *ml, int groupKey);

// NULL kalau group tidak ada
const char *multilistGetLabel(const Multilist *ml, int groupKey);

// Key group dengan label persis sama, -1 kalau tidak ada
int multilistFindGroupByLabel(const Multilist *ml, const char *label);

// Banyak member pada group, -1 kalau group tidak ada
int multilistGroupSize(const Multilist *ml, int groupKey);

// Menghubungkan member ke group. false kalau group tidak ada, pasangan sudah ada, atau malloc gagal.
bool multilistConnect(Multilist *ml, int memberKey, int groupKey);

// Memutus pasangan. false kalau pasangan tidak ada.
bool multilistDisconnect(Multilist *ml, int memberKey, int groupKey);

bool multilistIsConnected(const Multilist *ml, int memberKey, int groupKey);

// Memutus seluruh relasi milik member. Group tetap ada.
void multilistRemoveMember(Multilist *ml, int memberKey);

// Seluruh group urut key menaik
void multilistForEachGroup(const Multilist *ml, MultilistGroupVisitor visitor, void *context);

// Seluruh group urut label, label sama urut key menaik
void multilistForEachGroupByLabel(const Multilist *ml, MultilistGroupVisitor visitor, void *context);

// Group milik satu member, urut label
void multilistForEachGroupOfMember(const Multilist *ml, int memberKey, MultilistGroupVisitor visitor,
                                   void *context);

// Member milik satu group, urut key member menaik
void multilistForEachMemberOfGroup(const Multilist *ml, int groupKey, MultilistPairVisitor visitor,
                                   void *context);

// Seluruh relasi, urut key member lalu label group (dipakai SAVE page_tags.csv)
void multilistForEachRelation(const Multilist *ml, MultilistPairVisitor visitor, void *context);

#endif
