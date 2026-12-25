#include <stdlib.h>
#include "queue.h"

void queue_init(Queue *q)
{
    q->head = NULL;
    q->tail = NULL;
}

int queue_push(Queue *q, int value)
{
    Node *node = malloc(sizeof(Node));
    if (node == NULL)
        return 0;
    node->value = value;
    node->next = NULL;
    if (q->head == NULL)
    {
        q->head = node;
    }
    else
    {
        q->tail->next = node;
    }
    q->tail = node;
    return 1;
}

int queue_pop(Queue *q, int *value)
{
    if (q->head == NULL)
        return 0;

    Node *old = q->head;
    *value = old->value;
    q->head = old->next;

    if (q->head == NULL)
    {
        q->tail = NULL;
    }

    free(old);
    return 1;
}

void queue_free(Queue *q)
{
    int x;
    while (queue_pop(q, &x))
        ;
}

int queue_is_empty(const Queue *q)
{
    if (q->head == NULL)
    {
        return 1;
    }
    return 0;
}