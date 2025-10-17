#ifndef FUNC_H
#define FUNC_H
#include<ctime>
#include<string>
typedef struct Abonent {
    std::string name;
    std::string number;
    time_t lastcall;
} Abonent;
char *func_c(const Abonent &);
std::string func_cpp(const Abonent &);
Abonent create(const char *, const char *, time_t);
Abonent create(const char *, size_t, const char *, size_t, time_t);
Abonent create(const std::string &, const std::string &, time_t);
void is_nummer(std::string &);
#endif