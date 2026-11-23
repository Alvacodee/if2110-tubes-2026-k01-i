#include "adt/list_berkait.h"
#include <stdlib.h>

ListAddress listNodeCreate(void* info){
    ListAddress node = malloc(sizeof(ListNode));
    if (node != NULL){
        INFO(node) = info;
        NEXT(node) = NULL;
    }

    return node;
}

void listNodeDeallocate(ListAddress p){
    free(p);
}

LinkedList listCreate(void){
    return NULL;
}

int listLength(LinkedList l){
    int count = 0;

    while (!listIsEmpty(l))
    {
        count += 1;
        l = NEXT(l);
    }
    
    return count;
}

bool listIsEmpty(LinkedList l){
    return l == NULL;
}

void listInsertFirst(LinkedList *l, void* info){
    ListAddress node = listNodeCreate(info);

    if (node != NULL){
        NEXT(node) = *l;
        *l = node;
    }
}

void listInsertLast(LinkedList *l, void* info){
    if (listIsEmpty(*l)){
        listInsertFirst(l, info);
        return;
    }

    ListAddress node = listNodeCreate(info);
    if (node != NULL){
        ListAddress curr = *l;
        while (NEXT(curr) != NULL)
        {
            curr = NEXT(curr);
        }
        NEXT(curr) = node;
    }  
}

void listInsertAt(LinkedList *l, void* info, int pos){
    if (pos < 0 || pos > listLength(*l)){
        return;
    }
    
    if (listIsEmpty(*l) || pos == 0){
        listInsertFirst(l, info);
        return;
    }

    if (pos == listLength(*l)){
        listInsertLast(l, info);
        return;
    }

    ListAddress node = listNodeCreate(info);
    if (node != NULL){
        int count = 0;
        ListAddress prev = NULL;
        ListAddress curr = *l;
        while (!listIsEmpty(curr) && count < pos)
        {
            count++;
            prev = curr;
            curr = NEXT(curr);
        }

        NEXT(prev) = node;
        NEXT(node) = curr;
        
    }
}

void *listDeleteFirst(LinkedList *l){
    if (listIsEmpty(*l)){
        return NULL;
    }

    ListAddress temp = *l;
    *l = NEXT(*l);

    void *info = INFO(temp);
    listNodeDeallocate(temp);
    return info;
}

void *listDeleteLast(LinkedList *l){
    if (listIsEmpty(*l)){
        return NULL;
    }

    if (NEXT(*l) == NULL){
        return listDeleteFirst(l);
    }

    ListAddress temp = NULL;
    ListAddress curr = *l;
    while (NEXT(curr) != NULL)
    {
        temp = curr;
        curr = NEXT(curr);
    }

    NEXT(temp) = NULL;
    void *info = INFO(curr);
    listNodeDeallocate(curr);
    return info;
    
}

void *listDeleteAt(LinkedList *l, int pos){
    if (listIsEmpty(*l) || pos >= listLength(*l) || pos < 0){
        return NULL;
    }

    if (pos == 0){
        return listDeleteFirst(l);
    }

    if (pos == listLength(*l) - 1){
        return listDeleteLast(l);
    }

    int count = 0;
    ListAddress prev = NULL;
    ListAddress curr = *l;
    while (curr != NULL && count < pos)
    {
        count++;
        prev = curr;
        curr = NEXT(curr);
    }

    NEXT(prev) = NEXT(curr);
    void *info = INFO(curr);
    listNodeDeallocate(curr);
    return info;
}