#ifndef ADT_QUEUE_H
#define ADT_QUEUE_H

#include <stdbool.h>

typedef struct QueueNode {
    int value;
    struct QueueNode *next;
} QueueNode;

typedef struct Queue {
    QueueNode *front;
    QueueNode *rear;
    int size;
} Queue;

// Membuat queue baru yang kosong
Queue *queueCreate(void);

// Menghapus seluruh elemen dan membebaskan memori queue
void queueDestroy(Queue *queue);

// Mengembalikan true jika queue NULL atau kosong
bool queueIsEmpty(const Queue *queue);

// Mengembalikan jumlah elemen di dalam queue
int queueSize(const Queue *queue);

// Menambahkan elemen ke belakang queue (false jika malloc gagal)
bool queueEnqueue(Queue *queue, int value);

// Mengambil dan menghapus elemen terdepan queue (false jika kosong)
bool queueDequeue(Queue *queue, int *outValue);

#endif