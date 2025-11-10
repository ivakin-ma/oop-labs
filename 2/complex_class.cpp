#include"head.hpp"
#include<vector>
#include <algorithm>
#include<iostream>
Word_array::Word_array() noexcept {
    array = nullptr;
    length = 0;
}
Word_array::Word_array(const Word_array &word_array) {
    length = word_array.length;
    array = new Word[word_array.length];
    // ReSharper disable once CppDFANullDereference
    std::vector <Word> temp (word_array.array, word_array.array + word_array.length);
    std::ranges::copy(temp, array);
}
Word_array & Word_array::operator = (Word_array &&word_array) noexcept{
    std::swap(array, word_array.array);
    std::swap(length, word_array.length);
    return *this;
}
Word_array & Word_array::operator = (const Word_array &word_array) {
    if (this == &word_array) {
        return *this;
    }
    Word *temp = nullptr;
    if (word_array.length != 0) {
        temp = new Word[word_array.length];
        std::copy_n(word_array.array, word_array.length, temp);
    }
    delete [] array;
    array = temp;
    length = word_array.length;
    return *this;
}
Word_array::Word_array(Word_array &&word_array) noexcept : array(word_array.array), length(word_array.length) {
    word_array.array = nullptr;
    word_array.length = 0;
}
Word_array::Word_array(const char *word) {
    array = new Word[1];
    array[0] = Word(word);
    length = 1;
}
Word_array::Word_array(const char **word_array, std::size_t size) : length(size), array(new Word[size]){
    std::ranges::transform(word_array, word_array + size, array, [](const char* s) {return Word{s};});
}
Word_array::~Word_array() {
    delete [] array;
}
std::ostream& operator<<(std::ostream& out, const Word_array &word_array) {
    std::ranges::for_each(word_array.array, word_array.array + word_array.length, [&out](const Word &a) {out << a;});
    return out;
}
std::istream& operator>>(std::istream& in, Word_array &word_array) {
    Word temp;
    while (in >> temp) {
        word_array += temp;
    }
    return in;
}
Word_array &Word_array::operator+=(const Word &word) {
    Word *new_array = new Word[length +1];
    std::move(array, array + length, new_array);
    new_array[length] = word;
    delete [] array;
    array = new_array;
    ++length;
    return *this;
}
Word_array & Word_array::operator+=(const Word_array &word_array) {
    std::ranges::for_each(word_array.array, word_array.array + word_array.length, [this](const Word &a) {*this+=a;});
    return *this;
}
std::size_t search_pos(const Word_array &word_array, Word &word) {
    auto it = std::ranges::find(word_array.array, word_array.array + word_array.length, word);
    if (it != word_array.array + word_array.length)
        return std::distance(word_array.array, it);
    else {
        return -1;
    }
}
const Word& Word_array::operator [](std::size_t pos) const {
    return array[pos];
}
Word_array& Word_array::create_set(const std::string &pref) const {
    Word pref_word(pref.c_str());
    pref_word.toLower();
    Word_array ans;
    std::ranges::for_each(array, array + length, [pref_word, &ans](const Word &a) {
        Word temp(a);
        temp.toLower();
        if (temp == pref_word) {
            ans += a;
        }
    });
    return ans;
}
void Word_array::sort() {
    std::sort(array, array + length);
}