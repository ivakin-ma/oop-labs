#ifndef S24501_IVAKIN_MA_HEAD_HPP
#define S24501_IVAKIN_MA_HEAD_HPP
#include<compare>
class Word {
private:
    char *data{};
    std::size_t length{};
public:
    Word();
    Word(const char *str);
    Word(const char *array, std::size_t size);
    std::strong_ordering operator<=>(const Word& other) const;
    bool startsWith(const char* prefix) const;
    void toLower();
};
#endif