#ifndef ANALYTICS_H
#define ANALYTICS_H

#include "finance.h"

double total(struct spendings data[], int c);
int max_index(struct spendings data[], int c);
int categories(struct spendings data[], int c, struct cat_info category[]);

#endif
