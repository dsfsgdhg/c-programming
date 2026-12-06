#include <stdio.h>
#include "finance.h"
#include "file_io.h"
#include "analytics.h"
#include "limits.h"
#include "ui.h"

int main(void) {
    struct spendings data[1000];
    struct cat_info category[50];

    int c = load("budget.txt", data, 1000);
    int cat_count = categories(data, c, category);
    init(category, cat_count);

    int choice = -1;
    while (choice != 0) {
        print_menu();

        if (scanf("%d", &choice) != 1) {
            printf("Ошибка: введите номер пункта меню!\n");
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
            choice = -1;
            continue;
        }

        if (choice == 1) {
            add_spending(data, &c, 1000);
            cat_count = categories(data, c, category);
            init(category, cat_count);
        } else if (choice == 2) {
            cat_count = categories(data, c, category);
            init(category, cat_count);
            show_summary(data, c, category, cat_count);
        } else if (choice == 3) {
            show_all(data, c);
        } else if (choice == 4) {
            char name[32];
            double new_lim = 0.0;
            printf("Введите название категории: ");
            scanf("%31s", name);
            printf("Введите новый лимит: ");
            if (scanf("%lf", &new_lim) == 1 && new_lim > 0) {
                set(category, cat_count, name, new_lim);
            } else {
                printf("Ошибка: введите положительное число!\n");
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF) {
                }
            }
        } else if (choice == 0) {
            save("budget.txt", data, c);
            printf("Данные сохранены в budget.txt. Выход.\n");
        } else {
            printf("Неизвестный пункт меню.\n");
        }
    }

    return 0;
}
