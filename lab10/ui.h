#ifndef UI_H
#define UI_H

#include "finance.h"

void print_menu(void);
void add_spending(struct spendings data[], int *c, int max_size);
void show_all(struct spendings data[], int c);
void show_summary(struct spendings data[], int c, struct cat_info category[], int cat_count);

#endif
