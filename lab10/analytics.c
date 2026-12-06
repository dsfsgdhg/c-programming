#include <string.h>
#include "analytics.h"

// Общая сумма денег
double total(struct spendings data[], int c) {
    double sum = 0.0;
    for (int i = 0; i < c; i++) {
        sum += data[i].cash;
    }
    return sum;
}

// Индекс самой большой потраченной суммы
int max_index(struct spendings data[], int c) {
    if (c == 0) {
        return -1;
    }
    int max_idx = 0;
    for (int i = 1; i < c; i++) {
        if (data[i].cash > data[max_idx].cash) {
            max_idx = i;
        }
    }
    return max_idx;
}

// Группировка транзакций по категориям
int categories(struct spendings data[], int c, struct cat_info category[]) {
    int cat_count = 0;

    for (int i = 0; i < c; i++) {
        int found = -1;
        for (int j = 0; j < cat_count; j++) {
            if (strcmp(category[j].category, data[i].category) == 0) {
                found = j;
                break;
            }
        }

        if (found != -1) {
            category[found].money += data[i].cash;
        } else {
            strcpy(category[cat_count].category, data[i].category);
            category[cat_count].money = data[i].cash;
            category[cat_count].limit = 0.0;
            cat_count++;
        }
    }

    return cat_count;
}
