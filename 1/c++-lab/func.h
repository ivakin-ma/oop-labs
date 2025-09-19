#ifndef FUNC_H
#define FUNC_H
#include<ctime>
#include<string>
typedef struct Abonent {
    char *name;
    char *number;
    time_t lastcall;
} Abonent;
char *func(Abonent);
Abonent create(const char *, const char *, time_t);
Abonent create(const char *, size_t, const char *, size_t, time_t);
Abonent create(std::string &, std::string &, time_t);
int is_nummer(std);
#endif