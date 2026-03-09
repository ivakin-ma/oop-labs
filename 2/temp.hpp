class Word {
private:
    /**
     * @brief Указатель на слово. Нуль терминированная строка.
     */
    char *data{};
    /**
     * @brief Длина слова.
     */
    std::size_t length{};
public:
    /**
     * @brief Пустой конструктор.
     */
    Word() noexcept;
    /**
     * @brief Основной конструктор.
     * @param str Строка формата char *.
     * @throw std::invalid_argument Если nullptr.
     */
    explicit Word(const char *str);
    /**
     * @brief Основной конструктор.
     * @param array Указатель на массив содержащий char.
     * @param size Размер массива элементов.
     * @throw std::invalid_argument Если nullptr.
     */
    Word(const char *array, std::size_t size);
    /**
     * @brief Копирующий конструктор.
     */
    Word(const Word &word);
    /**
     * @brief Перемещающий конструктор.
     */
    Word(Word &&word) noexcept;
    /**
     * @brief Деструктор.
     */
    ~Word();
    /**
     * @brief Оператор копирующего присваивания значения.
     * @param word Копируемый элемент.
     * @return Указатель на копию элемента.
     */
    Word& operator = (const Word &word);
    /**
     * @brief Оператор перемещающего присваивания значения.
     * @param word Перемещаемый элемент.
     * @return Указатель на элемент.
     */
    Word& operator = (Word &&word) noexcept;
    /**
     * @brief Перегрузка операторов сравнения для класса. Отвечает классу strong_ordering.
     * @param other Сравниваемое значение.
     * @return strong_ordering значения.
     */
    std::strong_ordering operator<=>(const Word& other) const;
    /**
     * @brief Перегрузка оператора эквиваленции для класса.
     * @param other Сравниваемое значение.
     * @return Булевое значение: 1 - если экземпляры равны, 0 - если нет.
     */
    bool operator == (const Word& other) const;
    /**
     * @brief Вывод слова в поток.
     * @param[in] out Выходной поток.
     * @return Ссылку на выходной поток.
     *
     * Формат вывода: "Word"
     */
    friend std::ostream& operator<<(std::ostream& out, const Word &word);
    /**
     * @brief Ввод слова из потока.
     * @param[in] in Входной поток.
     * @return Ссылку на входной поток.
     *
     * Формат ввода: "Word"
     */
    friend std::istream& operator>>(std::istream& in, Word &word);\
    /**
    * @brief Проверяет, начинается ли слово с заданной подстроки.
    * @param prefix Заданная подстрока.
    * @return Булевое значение: 1 - если начинается, 0 - если нет.
    */
    bool startsWith(const char* prefix) const;
    /**
    * @brief Приводит слово к нижнему регистру.
    */
    void toLower();
    /**
    * @brief Стандартный геттер.
    * @return Слово в формате std::string.
    */
    [[nodiscard]]std::string getData() const;
    /**
    * @brief Стандартный сеттер.
    * @param str Устанавливаемое слово.
    * @throw std::invalid_argument Если слово имеет пробел.
    */
    void setData(const std::string &str);
};
/**
* @brief Класс массива слов.
*/