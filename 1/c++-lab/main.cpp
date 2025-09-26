#include"func.h"
#include <iostream>
#include <cstdint>
#include <cstring>
int main() {
    std::cout << "Введите имя: ";
    std::string name1;
    if (!(std::cin >> name1)) {
        if (std::cin.eof()) {
            std::cout << "EOF.\n";
            return 1;
        } else {
            std::cout << "Input error.\n";
            return 1;
        }
    }
    char *name2 = new char[name1.size() + 1];
    std::memcpy(name2, name1.c_str(), name1.size() + 1);
    char *name3 = new char[name1.size()];
    std::memcpy(name3, name1.c_str(), name1.size());
    std::string number1;
    if (is_nummer(number1)==1) {
        return 1;
    }
    char *number2 = new char[number1.size() +1];
    std::memcpy(number2, number1.c_str(), number1.size() + 1);
    char *number3 = new char[number1.size()];
    std::memcpy(number3, number1.c_str(), number1.size());
    time_t t;
    std::cout << "Введите время последнего звонка: ";
    if (!(std::cin >> t)) {
        if (std::cin.eof()) {
            std::cout << "EOF.\n";
            return 1;
        } else {
            std::cout << "Input error.\n";
            return 1;
        }
    }
    Abonent a1 = create(name1, number1, t);
    Abonent a2 = create(name3, name1.size(), number3, number1.size(), t);
    Abonent a3 = create(name2, number2, t);
    char *s1 = func_c(a1);
    std::string s2 = func_cpp(a2);
    std::cout << s1 << s2;
    delete [] name2;
    delete [] name3;
    delete [] number2;
    delete [] number3;
    return 1;
}