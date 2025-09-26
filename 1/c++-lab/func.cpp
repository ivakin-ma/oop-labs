#include "func.h"
#include<string>
#include<cstdlib>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <algorithm>
#include <cctype>
Abonent create(const char *name, const char *number, time_t t) {
    Abonent a;
    a.name = new char[strlen(name)+1]{};
    strcpy(a.name, name);
    a.number = new char[strlen(number)+1] {};
    strcpy(a.number, number);
    a.lastcall = t;
    return a;
}
Abonent create(const char *name, size_t n1, const char *number, size_t n2, time_t t) {
    Abonent a;
    char *nam = new char[n1+1] {};
    for (int i = 0; i<n1; i++) {
        nam[i] = name[i];
    }
    nam[n1] = '\0';
    char *num = new char[n2] {};
    for (int i = 0; i<n2; i++) {
        num[i] = number[i];
    }
    num[n2] = '\0';
    a.name = new char[strlen(name)+1]{};
    strcpy(a.name, nam);
    a.number = new char[strlen(number)+1] {};
    strcpy(a.number, num);
    a.lastcall = t;
    delete [] num;
    delete [] nam;
    return a;
}
Abonent create(const std::string &name, const std::string &number, time_t t){
    Abonent a = create(name.c_str(), number.c_str(), t);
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
    char *s = new char[time_len(t) + 1];
    int i = time_len(t)-1;
    while (t) {
        s[i] = (char)('0' +  (t%10));
        t/=10;
        i--;
    }
    return s;
}
char *func_c(const Abonent &a) {
    size_t con = strlen("record[name]=&record[number]=&record[lastcall]=") + time_len(a.lastcall);
    char *s = new char[strlen(a.name)+strlen(a.number)+con+1];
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
    delete [] t;
    return s;
}
std::string func_cpp(const Abonent &a) {
    std::string s;
    s +="record[name]=&";
    s+= a.name;
    s+= "record[number]=&";
    s+= a.number;
    s+= "record[lastcall]=";
    char *temp = str_gen(a.lastcall);
    s+= temp;
    delete [] temp;
    return s;
}
int is_nummer(std::string &a){
    bool check = false;
    do {
        if (check == true) {
            printf("Введено некорректное значение номера.\n");
            check = false;
        }
        std::cout << "Введите номер телефона: ";
        if (!(std::cin >> a)) {
            if (std::cin.eof()) {
                std::cout << "EOF.\n";
            } else {
                std::cout << "Input error.\n";
            }
        }
        if (a.size()>1&&(a[0]=='+'||isdigit(a[0]))&&(std::all_of(a.begin()+1, a.end(), [](unsigned char c){ return std::isdigit(c); }))){
            check = true;
        }
    }while (check==true);
    return 0;
}
