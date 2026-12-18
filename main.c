#include <stdio.h>
#include "queue.h"
#include "input.h"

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

    int x;
    while (queue_pop(&q, &x)) {
        printf("%d ", x);
    }
    printf("\n");
    return 0;
}