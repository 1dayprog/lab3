#include <stdio.h>
#include "queue.h"
#include "input.h"
#include "fileio.h"
#include "sort.h"

int main(void) {
    Queue q;
    queue_init(&q);

    printf("Введите числа через пробел: ");
    int res = read_numbers(&q);
    while (res == 0) {
        printf("Попробуйте ещё раз: ");
        res = read_numbers(&q);
    }
    if (res == -1) return 0;

    printf("Исходный ряд: ");
    write_queue(stdout, &q);

    selection_sort(&q);

    printf("Отсортированный: ");
    write_queue(stdout, &q);

    queue_free(&q);
    return 0;
}