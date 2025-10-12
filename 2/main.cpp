#include"head.hpp"
#include<string>
#include<cstring>
#include<iostream>
std::strong_ordering Word::operator<=>(const Word& other) const {
    std::string_view a = data;
    std::string_view b = other.data;
    if (a<b) {
        return std::strong_ordering::less;
    }if (a>b) {
        return std::strong_ordering::greater;
    }else {
        return std::strong_ordering::equal;
    }
}
Word::Word() {
    data = nullptr;
    length = 0;
}
Word::Word(const char *str) {
    if (!str) throw std::invalid_argument("Word(const char*): null pointer");
    length = strlen(str);
    try {
        data = new char[length+1]{};
    }
    catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        throw;
    }
    strcpy(data, str);
}
Word::Word(const char *array, std::size_t size) {
    length = size;
    data = new char[length+1]{};
    strcpy(data, array);
}
