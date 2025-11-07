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
    Word(const Word &word);
    Word(Word &&word) noexcept;
    ~Word();
    Word& operator = (const Word &word);
    Word& operator = (Word &&word) noexcept;
    std::strong_ordering operator<=>(const Word& other) const;
    bool operator == (const Word& other) const;
    friend std::ostream& operator<<(std::ostream& out, const Word &word);
    friend std::istream& operator>>(std::istream& in, Word &word);
    bool startsWith(const char* prefix) const;
    void toLower() const;
    [[nodiscard]]std::string getData() const;
    void setData(const std::string &str);
};
class Word_array {
private:
    Word *array{};
    std::size_t length{};
public:
    Word_array() noexcept;
    Word_array(const Word_array &word_array);
    Word_array& operator = (const Word_array &word_array);
    Word_array& operator = (Word_array &&word_array) noexcept;
    Word_array(Word_array &&word_array) noexcept;
    explicit Word_array(const char *word);
    Word_array(const char **word_array, std::size_t size);
    ~Word_array();
    friend std::ostream& operator<<(std::ostream& out, const Word_array &word_array);
    friend std::istream& operator>>(std::istream& in, Word_array &word_array);
    Word_array &operator+=(const Word &word);
    Word_array &operator+=(const Word_array &word_array);
    friend std::size_t search_pos(const Word_array &word_array, Word &word);
    const Word& operator [](std::size_t pos) const;
    [[nodiscard]] Word_array &create_set(const std::string &pref) const;
    void sort();
};
#endif