#include"head.hpp"
#include<vector>
Word_array::Word_array() noexcept {
    array = nullptr;
    length = 0;
}
Word_array::Word_array(const Word_array &word_array) {
    length = word_array.length;
    array = new Word[word_array.length];
    std::vector <Word> temp (word_array.array, word_array.array + word_array.length);
    std::copy(temp.begin(), temp.end(), array);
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
        std::copy(word_array.array, word_array.array + word_array.length, temp);
    }
    delete [] array;
    array = temp;
    length = word_array.length;
    return *this;
}
