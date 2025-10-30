#include"head.hpp"
#include<string>
#include<cstring>
#include<iostream>
#include<algorithm>
std::strong_ordering Word::operator<=>(const Word& other) const{
    if (!data||!other.data) throw std::invalid_argument("Data (char *): null pointer.\n");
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
Word::Word() noexcept {
    data = nullptr;
    length = 0;
}
std::istream& operator>>(std::istream& s, Word& word) {
    std::string temp;
    if (s >> temp) {
        try {
            word.setData(temp);
        } catch (const std::invalid_argument& e) {
            s.setstate(std::ios::failbit);
        }
    }
    return s;
}
std::ostream& operator<<(std::ostream& s, const Word& word) {
    if (!word.data) {
        s.setstate(std::ios::failbit);
        return s;
    }
    s << word.data;
    return s;
}
Word::Word(const char *str) {
    if (!str) throw std::invalid_argument("Word(const char*): null pointer.\n");
    length = std::strlen(str);
    try {
        data = new char[length+1]{};
    }
    catch (const std::bad_alloc& e) {
        std::cerr << "Ошибка выделения памяти: " << e.what() << std::endl;
        throw;
    }
    strcpy(data, str);
}
Word::Word(const char *array, std::size_t size) {
    length = size;
    try {
        data = new char[length+1]{};
    }
    catch (const std::bad_alloc& e) {
        std::cerr << "Ошибка выделения памяти: " << e.what() << std::endl;
        throw;
    }
    strcpy(data, array);
}
bool Word::startsWith(const char* prefix) const {
    if (!prefix||!data) throw std::invalid_argument("Data (char *) || prefix: null pointer.\n");
    return std::string_view(data).find(prefix);
}
void Word::toLower(){
    if (!data) throw std::invalid_argument("Data (char *) || prefix: null pointer.\n");
    std::transform(data, data+std::strlen(data), data, [](unsigned char c){return std::tolower(c);});
}
std::string Word::getData() const {
    if (!data) throw std::invalid_argument("Data (char *) || prefix: null pointer.\n");
    return data;
}
void Word::setData(const std::string &str) {
    if (str.find(' ') != std::string::npos) {
        throw std::invalid_argument("Introduced string is not a word.");
    }
    try {
        data = new char[str.size()+1]{};
    }
    catch (const std::bad_alloc& e) {
        std::cerr << "Ошибка выделения памяти: " << e.what() << std::endl;
        throw;
    }
    std::strcpy(data, str.c_str());
}
void Word::printData() const {
    if (!data) throw std::invalid_argument("Data (char *) || prefix: null pointer.\n");
    std::cout << data << "\n" << std::endl;
}