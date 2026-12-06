#ifndef FINANCE_H
#define FINANCE_H

struct spendings {
    char date[16];
    char category[32];
    double cash;
};

struct cat_info {
    char category[32];
    double money;
    double limit;
};

#endif
