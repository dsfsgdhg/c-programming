#include <stdio.h>
#include <string.h>
#include "limits.h"

// Задает лимиты для категорий
void init(struct cat_info category[], int count) {
    for (int i = 0; i < count; i++) {
        if (category[i].limit > 0) {
            continue;
        }

        if (strcmp(category[i].category, "еда") == 0) {
            category[i].limit = 5000.0;
        } else if (strcmp(category[i].category, "транспорт") == 0) {
            category[i].limit = 1500.0;
        } else if (strcmp(category[i].category, "развлечения") == 0) {
            category[i].limit = 1000.0;
        } else {
            category[i].limit = 2000.0;
        }
    }
}

// Меняет лимит для категории
void set(struct cat_info category[], int count, const char *name, double new_lim) {
    for (int i = 0; i < count; i++) {
        if (strcmp(category[i].category, name) == 0) {
            category[i].limit = new_lim;
            printf("Новый лимит для '%s': %.2f\n", name, new_lim);
            return;
        }
    }
    printf("Категория '%s' не найдена.\n", name);
}

// Проверяет остаток по лимиту
void check(struct cat_info category[], int count) {
    int warnings = 0;
    for (int i = 0; i < count; i++) {
        double left = category[i].limit - category[i].money;
        if (left < 0) {
            printf("ВНИМАНИЕ! Превышен лимит по категории '%s' на %.2f руб.!\n",
                   category[i].category, -left);
            warnings++;
        }
    }
    if (warnings == 0) {
        printf("Все траты в пределах лимитов.\n");
    }
}
