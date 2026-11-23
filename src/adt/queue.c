#include "adt/queue.h"
#include <stddef.h>
#include <stdlib.h>

Queue *queueCreate(void) {
    Queue *queue = malloc(sizeof(Queue));
    if (queue != NULL) {
        queue->front = NULL;
        queue->rear = NULL;
        queue->size = 0;
    }
    return queue;
}

void queueDestroy(Queue *queue) {
    if (queue == NULL) {
        return;
    }
    QueueNode *curr = queue->front;
    while (curr != NULL) {
        QueueNode *next = curr->next;
        free(curr);
        curr = next;
    }
    free(queue);
}

bool queueIsEmpty(const Queue *queue) {
    return queue == NULL || queue->front == NULL;
}

int queueSize(const Queue *queue) {
    if (queue == NULL) {
        return 0;
    }
    return queue->size;
}

bool queueEnqueue(Queue *queue, int value) {
    if (queue == NULL) {
        return false;
    }
    QueueNode *newNode = malloc(sizeof(QueueNode));
    if (newNode == NULL) {
        return false;
    }
    newNode->value = value;
    newNode->next = NULL;

    if (queue->rear == NULL) {
        queue->front = newNode;
        queue->rear = newNode;
    } else {
        queue->rear->next = newNode;
        queue->rear = newNode;
    }
    queue->size++;
    return true;
}

bool queueDequeue(Queue *queue, int *outValue) {
    if (queueIsEmpty(queue)) {
        return false;
    }
    QueueNode *temp = queue->front;
    if (outValue != NULL) {
        *outValue = temp->value;
    }
    queue->front = temp->next;
    if (queue->front == NULL) {
        queue->rear = NULL;
    }
    free(temp);
    queue->size--;
    return true;
}