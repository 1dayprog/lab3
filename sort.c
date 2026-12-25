#include "sort.h"

int selection_sort(Queue *q)
{
    Queue sorted;
    queue_init(&sorted);

    while (!queue_is_empty(q))
    {
        Queue rest;
        queue_init(&rest);

        int min, x;
        queue_pop(q, &min);

        while (queue_pop(q, &x))
        {
            int to_rest;
            if (x < min)
            {
                to_rest = min;
                min = x;
            }
            else
            {
                to_rest = x;
            }
            if (!queue_push(&rest, to_rest))
            {
                queue_free(&rest);
                queue_free(&sorted);
                return 0;
            }
        }

        if (!queue_push(&sorted, min))
        {
            queue_free(&rest);
            queue_free(&sorted);
            return 0;
        }
        *q = rest;
    }
    *q = sorted;
    return 1;
}
static int queue_move(Queue *to, Queue *from)
{
    int x;
    while (queue_pop(from, &x))
    {
        if (!queue_push(to, x))
        {
            queue_free(from);
            return 0;
        }
    }
    return 1;
}

int quick_sort(Queue *q)
{
    int pivot;
    if (!queue_pop(q, &pivot))
        return 1;

    Queue less, equal, greater;
    queue_init(&less);
    queue_init(&equal);
    queue_init(&greater);

    int ok = queue_push(&equal, pivot);
    int x;

    while (ok && queue_pop(q, &x))
    {
        if (x < pivot)
            ok = queue_push(&less, x);
        else if (x == pivot)
            ok = queue_push(&equal, x);
        else
            ok = queue_push(&greater, x);
    }

    if (ok)
        ok = quick_sort(&less);
    if (ok)
        ok = quick_sort(&greater);

    if (ok)
        ok = queue_move(q, &less);
    if (ok)
        ok = queue_move(q, &equal);
    if (ok)
        ok = queue_move(q, &greater);

    if (!ok)
    {
        queue_free(q);
        queue_free(&less);
        queue_free(&equal);
        queue_free(&greater);
    }
    return ok;
}

/*void hoare(int *a, int left, int right) {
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
*/