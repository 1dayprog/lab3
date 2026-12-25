#include <stdio.h>
#include <stdlib.h>
#include "input.h"
#include <limits.h>

int read_numbers(Queue *q)
{
    char line[1024];
    if (fgets(line, sizeof(line), stdin) == NULL)
        return -1;

    char *p = line;
    char *end;
    int count = 0;

    while (1)
    {
        long num = strtol(p, &end, 10);
        if (end == p)
            break;
        if (num < INT_MIN || num > INT_MAX)
        {
            printf("Ошибка ввода: слишком большое число\n");
            queue_free(q);
            return 0;
        }
        if (queue_push(q, num) == 0)
        {
            queue_free(q);
            return 0;
        }
        count++;
        p = end;
    }
    while (*p == ' ' || *p == '\t' || *p == '\n')
    {
        p++;
    }
    if (*p != '\0')
    {
        printf("Ошибка ввода: введите только числа\n");
        queue_free(q);
        return 0;
    }
    if (count == 0)
    {
        printf("Ошибка ввода: введите хотя бы одно число\n");
        return 0;
    }
    return 1;
}

int ask_repeat()
{
    char ans[8];
    printf("Повторить? (y/n): ");
    if (fgets(ans, sizeof(ans), stdin) == NULL)
        return 0;
    return ans[0] == 'y';
}