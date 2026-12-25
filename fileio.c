#include <stdio.h>
#include "fileio.h"

void write_queue(FILE *f, Queue *q)
{
    Queue tmp;
    queue_init(&tmp);
    int x;
    while (queue_pop(q, &x))
    {
        fprintf(f, "%d ", x);
        queue_push(&tmp, x);
    }
    fprintf(f, "\n");
    *q = tmp;
}

int print_file(const char *name)
{
    FILE *f = fopen(name, "r");
    if (f == NULL)
    {
        printf("Не удалось открыть файл %s\n", name);
        return 0;
    }
    char line[1024];
    if (fgets(line, sizeof(line), f) != NULL)
        printf("Исходный ряд: %s", line);
    if (fgets(line, sizeof(line), f) != NULL)
        printf("Отсортированный: %s", line);
    fclose(f);
    return 1;
}