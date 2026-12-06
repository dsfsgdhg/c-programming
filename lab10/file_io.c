#include <stdio.h>
#include "file_io.h"

int load(const char *filename, struct spendings data[], int max_size) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf("Файл %s не найден. При выходе будет создан новый.\n", filename);
        return 0;
    }

    char line[128];
    int c = 0;
    int line_num = 0;

    while (fgets(line, sizeof(line), f) != NULL) {
        line_num++;

        if (line[0] == '\n' || line[0] == '\r' || line[0] == '\0') {
            continue;
        }

        if (c >= max_size) {
            printf("Достигнут предел записей (%d).\n", max_size);
            break;
        }

        char extra[16];
        int res = sscanf(line, "%15s %31s %lf %15s",
                         data[c].date,
                         data[c].category,
                         &data[c].cash,
                         extra);

        if (res == 3 && data[c].cash > 0) {
            c++;
        } else {
            printf("Ошибка в строке #%d файла — строка пропущена.\n", line_num);
        }
    }

    if (c == 0) {
        printf("Файл %s пуст или не содержит правильных записей.\n", filename);
    }

    fclose(f);
    return c;
}

void save(const char *filename, struct spendings data[], int c) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("Не удалось открыть файл %s для записи.\n", filename);
        return;
    }

    for (int i = 0; i < c; i++) {
        fprintf(f, "%s %s %.2f\n", data[i].date, data[i].category, data[i].cash);
    }

    fclose(f);
}
