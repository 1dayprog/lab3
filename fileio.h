#ifndef FILEIO_H
#define FILEIO_H
#include <stdio.h>
#include "queue.h"

void write_queue(FILE *f, Queue *q);

int print_file(const char *name);

#endif