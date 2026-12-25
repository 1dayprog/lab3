#include <stdio.h>
#include <string.h>
#include "queue.h"
#include "input.h"
#include "fileio.h"
#include "sort.h"

int main(int argc, char *argv[])
{
    if (argc == 3 && strcmp(argv[1], "--file") == 0)
    {
        print_file(argv[2]);
        return 0;
    }
    do
    {
        Queue q;
        queue_init(&q);

        printf("Введите числа через пробел: ");
        int res = read_numbers(&q);
        while (res == 0)
        {
            printf("Попробуйте ещё раз: ");
            res = read_numbers(&q);
        }
        if (res == -1)
            return 0;

        FILE *f = fopen("data.txt", "w");
        if (f == NULL)
        {
            printf("Не удалось открыть файл\n");
            queue_free(&q);
            return 0;
        }

        printf("Исходный ряд: ");
        write_queue(stdout, &q);
        write_queue(f, &q);

        if (!selection_sort(&q))
        {
            printf("Не хватило памяти\n");
            fclose(f);
            queue_free(&q);
            return 0;
        }

        printf("Отсортированный: ");
        write_queue(stdout, &q);
        write_queue(f, &q);

        fclose(f);
        queue_free(&q);
    } while (ask_repeat());
    return 0;
}