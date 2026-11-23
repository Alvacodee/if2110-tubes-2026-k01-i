#ifndef ADT_LIST_BERKAIT_H
#define ADT_LIST_BERKAIT_H

#include <stdbool.h>

// TODO WP3 (Hugo): ADT List Berkait untuk core/block, beserta drivers/list_berkait_driver.c
typedef struct ListNode* ListAddress;
typedef struct ListNode
{
    void* info;
    ListAddress next;
} ListNode;

typedef ListAddress LinkedList;

#define INFO(p) (p)->info
#define NEXT(p) (p)->next

// Membuat list kosong null
ListAddress listNodeCreate(void* info);

void listNodeDeallocate(ListAddress p);

LinkedList listCreate(void);

int listLength(LinkedList l);

// list kosong adalah list yang NULL
bool listIsEmpty(LinkedList l);

void listInsertFirst(LinkedList *l, void* info);

void listInsertLast(LinkedList *l, void* info);

void listInsertAt(LinkedList *l, void* info, int pos);

void* listDeleteFirst(LinkedList *l);

void* listDeleteLast(LinkedList *l);

void* listDeleteAt(LinkedList *l, int pos);

#endif
