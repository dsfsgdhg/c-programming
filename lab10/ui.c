#include <stdio.h>
#include "ui.h"
#include "analytics.h"
#include "limits.h"

// Очищает буфер клавиатуры после некорректного ввода
static void clear_input(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

// Печатает слово и добивает пробелами до нужной ширины с учетом кириллицы
static void print_padded(const char *str, int width) {
    int len = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if ((str[i] & 0xC0) != 0x80) {
            len++;
        }
    }
    printf("%s", str);
    for (int i = len; i < width; i++) {
        printf(" ");
    }
}

// Печатает рамку главного меню
void print_menu(void) {
    printf("\n+---------------------------------------+\n");
    printf("|           ЛИЧНЫЕ ФИНАНСЫ              |\n");
    printf("+---------------------------------------+\n");
    printf("| 1. Добавить новую трату               |\n");
    printf("| 2. Показать сводку и шкалу лимитов    |\n");
    printf("| 3. Показать список всех трат          |\n");
    printf("| 4. Изменить лимит категории           |\n");
    printf("| 0. Сохранить и выйти                  |\n");
    printf("+---------------------------------------+\n");
    printf("Выберите действие: ");
}

// Добавляет новую покупку
void add_spending(struct spendings data[], int *c, int max_size) {
    if (*c >= max_size) {
        printf("Достигнут максимум записей!\n");
        return;
    }

    printf("Введите дату (например, 2026-12-06): ");
    scanf("%15s", data[*c].date);

    printf("Введите категорию (одним словом, например, еда): ");
    scanf("%31s", data[*c].category);

    printf("Введите сумму: ");
    if (scanf("%lf", &data[*c].cash) != 1 || data[*c].cash <= 0) {
        printf("Ошибка: сумма должна быть положительным числом!\n");
        clear_input();
        return;
    }

    (*c)++;
    printf("Трата успешно добавлена!\n");
}

// Выводит все записи
void show_all(struct spendings data[], int c) {
    if (c == 0) {
        printf("Список трат пуст.\n");
        return;
    }

    printf("\n%-4s %-12s %-18s %10s\n", "№", "Дата", "Категория", "Сумма");
    printf("------------------------------------------------\n");
    for (int i = 0; i < c; i++) {
        printf("%-4d %-12s ", i + 1, data[i].date);
        print_padded(data[i].category, 18);
        printf("%10.2f\n", data[i].cash);
    }
}

// Выводит таблицу расходов
void show_summary(struct spendings data[], int c, struct cat_info category[], int cat_count) {
    if (c == 0) {
        printf("Нет данных для отчета.\n");
        return;
    }

    printf("\nКатегория         Сумма / Лимит     Шкала                   Процент\n");
    printf("--------------------------------------------------------------------\n");

    for (int i = 0; i < cat_count; i++) {
        print_padded(category[i].category, 18);

        double pct = 0.0;
        if (category[i].limit > 0) {
            pct = (category[i].money / category[i].limit) * 100.0;
        }

        int bars = (int)(pct / 5.0);
        if (bars > 20) {
            bars = 20;
        }

        char scale[21];
        for (int j = 0; j < 20; j++) {
            scale[j] = (j < bars) ? '#' : '.';
        }
        scale[20] = '\0';

        printf("%6.0f / %-7.0f  [%s]  %.0f%%\n",
               category[i].money,
               category[i].limit,
               scale,
               pct);
    }

    printf("--------------------------------------------------------------------\n");
    printf("Итого потрачено: %.2f руб.\n", total(data, c));

    int max_i = max_index(data, c);
    if (max_i != -1) {
        printf("Самая крупная трата: %s (%.2f руб., %s)\n",
               data[max_i].category, data[max_i].cash, data[max_i].date);
    }

    printf("\n");
    check(category, cat_count);
}
