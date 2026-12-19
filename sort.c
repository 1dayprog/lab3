#include <stdio.h>
#include <stdlib.h>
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

void hoare(int *a, int left, int right) {
    if (left >= right) return;
    int pivot = a[(left + right) / 2];
    int i = left, j = right;
    while (i <= j) {
        while (a[i] < pivot) i++;
        while (a[j] > pivot) j--;
        if (i <= j) {
            int tmp = a[i];
            a[i] = a[j];
            a[j] = tmp;
            i++;
            j--;
        }
    }
    hoare(a, left, j);
    hoare(a, i, right);
}

int quick_sort(Queue *q) {
    int n = 0;
    for (Node *c = q->head; c != NULL; c = c->next) n++;
    if (n < 2) return 1;

    int *a = malloc(n * sizeof(int));
    if (a == NULL) return 0;

    int k = 0;
    for (Node *c = q->head; c != NULL; c = c->next) a[k++] = c->value;

    hoare(a, 0, n - 1);

    k = 0;
    for (Node *c = q->head; c != NULL; c = c->next) c->value = a[k++];

    free(a);
    return 1;
}