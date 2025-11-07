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
Word::Word(const char *str) {
    if (!str) throw std::invalid_argument("Word(const char*): null pointer.\n");
    length = std::strlen(str);
    data = new char[length+1];
    strcpy(data, str);
}
Word::Word(const char *array, std::size_t size) {
    length = size;
    data = new char[length+1]{};
    strcpy(data, array);
}
Word::Word(const Word &word) : length(word.length), data(nullptr){
    if (word.data) {
        data = new char[length+1];
        std::strcpy(data, word.data);
    }
}
Word::Word(Word &&word) noexcept : data(word.data), length(word.length){
    word.data = nullptr;
    word.length = 0;
}
Word::~Word() {
    delete[] data;
}
Word & Word::operator = (const Word &word) {
    if (this == &word) {
        return *this;
    }
    char *temp = nullptr;
    if (word.length != 0) {
        temp = new char [word.length + 1];
        std::copy_n(word.data, word.length, temp);
    }
    delete [] data;
    data = temp;
    length = word.length;
    return *this;
}
Word &Word::operator=(Word &&word) noexcept{
    std::swap(data, word.data);
    std::swap(length, word.length);
    return *this;
}
bool Word::startsWith(const char* prefix) const {
    if (!prefix||!data) throw std::invalid_argument("Data (char *) || prefix: null pointer.\n");
    return std::string_view(data).find(prefix);
}
void Word::toLower() const{
    if (!data) throw std::invalid_argument("Data (char *) || prefix: null pointer.\n");
    std::transform(data, data+std::strlen(data), data, [](unsigned char c){return std::tolower(c);});   // c = data[]
}
std::string Word::getData() const {
    if (!data) throw std::invalid_argument("Data (char *) || prefix: null pointer.\n");
    return data;
}
void Word::setData(const std::string &str) {
    if (str.find(' ')==1) {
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
    length = strlen(data);
}
std::ostream& operator<<(std::ostream& out, const Word &word) {
    out << word.data << std::endl;
    return out;
}
std::istream& operator>>(std::istream& in, Word &word) {
    std::string temp;
    if (in >> temp) {
        char *tmp = new char [temp.size()+1];
        std::strcpy(tmp, temp.c_str());
        delete [] word.data;
        word.data = tmp;
        word.length = temp.size();
    }
    return in;
}
bool Word::operator == (const Word& other) const {
    if (!data || !other.data) return false;
    return std::strcmp(data, other.data) == 0;
}