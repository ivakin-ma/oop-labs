#include "func.h"
#include<string>
#include<cstdlib>
#include <readline/readline.h>

Abonent create(const char *name, const char *number, time_t t) {
    Abonent a;
    a.name = strdup(name);
    a.number = strdup(number);
    a.lastcall = t;
    return a;
}
Abonent create(const char *name, size_t n1, const char *number, size_t n2, time_t t) {
    Abonent a;
    char *nam = new char[n1] {};
    for (int i = 0; i<n1; i++) {
        nam[i] = name[i];
    }
    char *num = new char[n2] {};
    for (int i = 0; i<n2; i++) {
        num[i] = number[i];
    }
    a.name = strdup(nam);
    a.number = strdup(num);
    a.lastcall = t;
    return a;
}
Abonent create(std::string &name, std::string &number, time_t t){
    char *s1 = name.c_str();
    char *s2 = number.c_str();
    Abonent a = create(s1, s2, t);
    return a;
}
static int time_len(time_t t) {
    int k = 0;
    while (t) {
        k++;
        t = t / 10;
    }
    return k;
}
static char *str_gen(time_t t) {
    char *s = (char*)calloc(time_len(t) + 1, sizeof(char));
    int i = time_len(t)-1;
    while (t) {
        s[i] = (char)('0' +  (t%10));
        t/=10;
        i--;
    }
    return s;
}
char *func(Abonent a) {
    size_t con = strlen("record[name]=&record[number]=&record[lastcall]=") + time_len(a.lastcall);
    char *s = (char *)calloc(strlen(a.name)+strlen(a.number)+con+1, sizeof(char));
    size_t i = 0;
    strcpy(s, "record[name]=");
    i+=strlen("record[name]=");
    strcpy(&(s[i]), a.name);
    i+= strlen(a.name);
    strcpy(&(s[i]), "&record[number]=");
    i+=strlen("&record[number]=");
    strcpy(&(s[i]), a.number);
    i+=strlen(a.number);
    strcpy(&(s[i]), "&record[lastcall]=");
    i+=strlen("&record[lastcall]=");
    char *t = str_gen(a.lastcall);
    strcpy(&(s[i]), t);
    free(t);
    return s;
}
int is_number(char **a) {
    int fl = 0;
    do {
        if (fl==1) {
            printf("Введено некорректное значение номера.\n");
            fl =0;
        }
        *a = readline("Введите номер: ");
        if (*a==nullptr) {
            return 1;
        }
        if (isdigit((*a)[0])==0&&(*a)[0]!='+'||strlen(*a)>16) {
            fl = 1;
        }
        for (int i = 1; i<strlen(*a); i++) {
            if (isdigit((*a)[i])==0) {
                fl = 1;
                break;
            }
        }
    }while (fl!=0);
    return 0;
}
