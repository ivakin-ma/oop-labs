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
    try {
        std::string name_cpp = name;
        std::string number_cpp = number;
        a = create(name_cpp, number_cpp, t);
    }
    catch (const std::bad_alloc& e) {
        std::cerr << "Ошибка выделения памяти: " << e.what() << '\n';
        throw;
    }
    return a;
}
Abonent create(const char *name, size_t n1, const char *number, size_t n2, time_t t) {
    char *nam = nullptr;
    char *num = nullptr;
    try {
        nam = new char[n1+1] {};
        num = new char[n2+1] {};
    }catch (const std::bad_alloc& e){
        std::cerr << "Ошибка выделения памяти: " << e.what() << '\n';
        delete [] nam;
        delete [] num;
        throw;
    }std::ranges::copy(name, name + n2, nam);
    nam[n1] = '\0';
    std::ranges::copy(number, number + n2, num);
    num[n2] = '\0';
    Abonent a = create(nam, num, t);
    delete [] num;
    delete [] nam;
    return a;
}
Abonent create(const std::string &name, const std::string &number, time_t t) {
    Abonent a;
    try{
        a.name = name;
        a.number = number;
    }
    catch (const std::bad_alloc& e) {
        std::cerr << "Ошибка выделения памяти: " << e.what() << '\n';
        throw;
    }
    a.lastcall = t;
    return a;
}
char *func_c(const Abonent &a) {
    char *s = nullptr;
    size_t con = strlen("record[name]=&record[number]=&record[lastcall]=") + std::to_string(a.lastcall).size();
    try {
        s = new char[a.name.size()+a.number.size()+con+1];
    }catch (const std::bad_alloc& e) {
        std::cerr << "Ошибка выделения памяти: " << e.what() << '\n';
        delete [] s;
        throw;
    }
    size_t i = 0;
    strcpy(s, "record[name]=");
    i+=strlen("record[name]=");
    strcpy(&(s[i]), a.name.c_str());
    i+= a.name.size();
    strcpy(&(s[i]), "&record[number]=");
    i+=strlen("&record[number]=");
    strcpy(&(s[i]), a.number.c_str());
    i+=a.number.size();
    strcpy(&(s[i]), "&record[lastcall]=");
    i+=strlen("&record[lastcall]=");
    strcpy(&(s[i]), std::to_string(a.lastcall).c_str());
    return s;
}
std::string func_cpp(const Abonent &a) {
    std::string s;
    try {
        s +="record[name]=&";
        s+= a.name;
        s+= "record[number]=&";
        s+= a.number;
        s+= "record[lastcall]=";
        s+= std::to_string(a.lastcall);
    }catch (const std::bad_alloc& e) {
        std::cerr << "Ошибка выделения памяти: " << e.what() << '\n';
        throw;
    }
    return s;
}
void is_nummer(std::string &a){
    bool invalid;
    std::cin.exceptions(std::ios::failbit | std::ios::badbit);
    do {
        invalid = true;
        std::cout << "Введите номер телефона: ";
        try {
            std::cin >> a;
        }
        catch (const std::ios_base::failure &e) {
            if (std::cin.eof()) {
                std::cout << "Завершение программы... \n";
                return;
            }
            std::cout << "Ошибка ввода/вывода: " << e.what() << '\n';
            return;
        }
        if (a.size()>1&&(a[0]=='+'||isdigit(a[0]))&&(std::all_of(a.begin()+1, a.end(), [](unsigned char c){ return std::isdigit(c); }))){
            invalid = false;
        }
        if (invalid == true) {
            std::cout << "Введено некорректное значение номера.\n";
        }
    }while (invalid==true);
}