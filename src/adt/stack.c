#include "adt/stack.h"

#include <stdlib.h>

StackAddress stackNodeCreate(void *info) {
    StackAddress node = malloc(sizeof(StackNode));
    if (node == NULL) {
        return NULL;
    }

    STACK_INFO(node) = info;
    STACK_NEXT(node) = NULL;
    return node;
}

void stackNodeDeallocate(StackAddress p) {
    free(p);
}

Stack stackCreate(void) {
    return NULL;
}

bool stackIsEmpty(Stack s) {
    return s == NULL;
}

int stackLength(Stack s) {
    int count = 0;
    StackAddress curr = s;
    while (!stackIsEmpty(curr)) {
        count += 1;
        curr = STACK_NEXT(curr);
    }

    return count;
}

void stackPush(Stack *s, void *info) {
    StackAddress node = stackNodeCreate(info);
    if (node == NULL) {
        return;
    }

    STACK_NEXT(node) = *s;
    *s = node;
}

void *stackPop(Stack *s) {
    if (stackIsEmpty(*s)) {
        return NULL;
    }

    StackAddress top = *s;
    void *res = STACK_INFO(top);
    *s = STACK_NEXT(top);
    stackNodeDeallocate(top);
    return res;
}

void *stackGetInfo(Stack s) {
    if (stackIsEmpty(s)) {
        return NULL;
    }

    return STACK_INFO(s);
}
