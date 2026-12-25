#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "queue.h"
#include "sort.h"

static void make_file(const char *name, int n)
{
    FILE *f = fopen(name, "w");
    if (f == NULL)
        return;
    for (int i = 0; i < n; i++)
        fprintf(f, "%d ", rand() % 100000);
    fclose(f);
}

static int load_file(const char *name, Queue *q)
{
    FILE *f = fopen(name, "r");
    if (f == NULL)
        return 0;
    int x;
    while (fscanf(f, "%d", &x) == 1)
        queue_push(q, x);
    fclose(f);
    return 1;
}

static double time_sort(const char *name, int quick)
{
    Queue q;
    queue_init(&q);
    if (!load_file(name, &q))
        return -1;

    clock_t start = clock();
    if (quick)
        quick_sort(&q);
    else
        selection_sort(&q);
    clock_t end = clock();

    queue_free(&q);
    return (double)(end - start) / CLOCKS_PER_SEC;
}

int main(void)
{
    int sizes[] = {1000, 2000, 5000, 10000, 20000, 50000};
    int count = sizeof(sizes) / sizeof(sizes[0]);
    srand(time(NULL));

    FILE *out = fopen("results.csv", "w");
    if (out == NULL)
        return 1;
    fprintf(out, "size,selection,hoare\n");

    for (int i = 0; i < count; i++)
    {
        char name[64];
        sprintf(name, "test_%d.txt", sizes[i]);
        make_file(name, sizes[i]);
        double s = time_sort(name, 0);
        double h = time_sort(name, 1);
        printf("%d: выбор %.4f с, Хоара %.4f с\n", sizes[i], s, h);
        fprintf(out, "%d,%f,%f\n", sizes[i], s, h);
    }
    fclose(out);
    return 0;
}