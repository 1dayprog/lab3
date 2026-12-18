#include <stdio.h>
#include "sort.h"

void selection_sort(Queue *q) {
    for (Node *i = q->head; i != NULL; i = i->next) {
        Node *min = i;
        for (Node *j = i->next; j != NULL; j = j->next) {
            if (j->value < min->value) {
                min = j;
            }
        }
        int tmp = i->value;
        i->value = min->value;
        min->value = tmp;
    }
}