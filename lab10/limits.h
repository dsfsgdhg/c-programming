#ifndef LIMITS_H
#define LIMITS_H

#include "finance.h"

void init(struct cat_info category[], int count);
void set(struct cat_info category[], int count, const char *name, double new_lim);
void check(struct cat_info category[], int count);

#endif
