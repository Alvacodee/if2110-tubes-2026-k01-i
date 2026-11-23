#ifndef ADT_STACK_H
#define ADT_STACK_H

#include <stdbool.h>

typedef struct StackNode *StackAddress;
typedef struct StackNode {
    void *info;
    StackAddress next;
} StackNode;

typedef StackAddress Stack;

#define STACK_INFO(p) (p)->info
#define STACK_NEXT(p) (p)->next

StackAddress stackNodeCreate(void *info);

void stackNodeDeallocate(StackAddress p);

Stack stackCreate(void);

bool stackIsEmpty(Stack s);

int stackLength(Stack s);

void stackPush(Stack *s, void *info);

void *stackPop(Stack *s);

void *stackGetInfo(Stack s);

#endif
