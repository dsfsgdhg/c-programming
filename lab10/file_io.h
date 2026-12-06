#ifndef FILE_IO_H
#define FILE_IO_H

#include "finance.h"

int load(const char *filename, struct spendings data[], int max_size);
void save(const char *filename, struct spendings data[], int c);

#endif
