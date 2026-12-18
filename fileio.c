#include <stdio.h>
#include "fileio.h"


void write_queue(FILE *f, Queue *q) {
    Node *cur = q->head;
    while (cur != NULL) {
        fprintf(f, "%d ", cur->value);
        cur = cur->next;
    }
    fprintf(f, "\n");
}