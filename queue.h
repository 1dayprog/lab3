#ifndef QUEUE_H
#define QUEUE_H

typedef struct Node {
    int value;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
} Queue;

void queue_init(Queue *q);

int  queue_push(Queue *q, int value);

int  queue_pop(Queue *q, int *value);

void queue_free(Queue *q);void queue_init(Queue *q);

#endif