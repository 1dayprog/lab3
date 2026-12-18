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

int print_file(const char *name) {
    FILE *f = fopen(name, "r");
    if (f == NULL) {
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