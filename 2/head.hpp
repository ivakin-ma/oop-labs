#ifndef S24501_IVAKIN_MA_HEAD_HPP
#define S24501_IVAKIN_MA_HEAD_HPP
#include<compare>
#include<string>
class Word {
private:
    char *data{};
    std::size_t length{};
public:
    Word() noexcept;
    explicit Word(const char *str);
    Word(const char *array, std::size_t size);
    std::strong_ordering operator<=>(const Word& other) const;
    friend std::istream & operator>>(std::istream &is, Word &word);
    friend std::ostream & operator<<(std::ostream &is, const Word &word);
    bool startsWith(const char* prefix) const;
    void toLower();
    [[nodiscard]]std::string getData() const;
    void setData(const std::string &str);
    void printData() const;
};
class Word_array {
private:
    char *data{};
    std::size_t length{};
public:
    Word_array() noexcept;
    explicit Word_array(Word &word);
    Word_array(const char *Word, std::size_t size);
    std::strong_ordering operator<=>(const Word& other) const;
    bool startsWith(const char* prefix) const;
    void toLower();
    [[nodiscard]]std::string getData() const;
    void setData(const std::string &str);
    void printData() const;
};
#endif