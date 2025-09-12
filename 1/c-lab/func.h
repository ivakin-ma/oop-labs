#ifndef FUNC_H
#define FUNC_H
#include<time.h>
typedef struct Abonent {
    char *name;
    char *number;
    time_t lastcall;
} Abonent;
char *func(Abonent);
Abonent create(const char *, const char *, time_t);
int check(char **);
#endif