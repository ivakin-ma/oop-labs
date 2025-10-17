#include"func.h"
#include <iostream>
#include <cstdint>
#include <cstring>
int main() {
    std::cin.exceptions(std::ios::failbit | std::ios::badbit);
    std::string name1;
    char *name2 = nullptr;
    char *name3 = nullptr;
    std::string number1;
    char *number2 = nullptr;
    char *number3 = nullptr;
    time_t t;
    try {
        std::cout << "Введите имя: ";
        std::cin >> name1;
        name2 = new char[name1.size() + 1];
        name3 = new char[name1.size()];
        is_nummer(number1);
        number2 = new char[number1.size() +1];
        number3 = new char[number1.size()];
        std::cout << "Введите время последнего звонка: ";
        std::cin >> t;
    }catch (const std::exception &e) {
        std::cerr << e.what() << '\n';
        delete [] name2;
        delete [] name3;
        delete [] number2;
        delete [] number3;
        return 1;
    }
    std::memcpy(name2, name1.c_str(), name1.size() + 1);
    std::memcpy(name3, name1.c_str(), name1.size());
    std::memcpy(number2, number1.c_str(), number1.size() + 1);
    std::memcpy(number3, number1.c_str(), number1.size());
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
    delete [] s1;
    return 1;
}