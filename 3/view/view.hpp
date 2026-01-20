#ifndef TAX_SERVICE_VIEW_HPP
#define TAX_SERVICE_VIEW_HPP
#include "../mapper/dto.hpp"
#include "../presenter/presenter.hpp"
#include<iostream>
#include <chrono>
/**
 * @brief Интерфейс слоя представления (View) для работы с налоговой таблицей.
 *
 * Класс определяет набор операций пользовательского интерфейса:
 * - отображение таблицы и отдельной записи;
 * - запрос пользовательских данных для основных действий (добавление, поиск, удаление, корректировка);
 * - запрос категории для поиска налогоплательщика с максимальным налогом;
 * - запрос поиска по ИНН с отображением типов работника;
 * - запрос добавления новых выплат.
 *
 * Реализация интерфейса (например, консольная) не должна содержать бизнес-логику
 * и должна делегировать операции в Presenter/Service.
 */
class TaxView {
public:
    virtual ~TaxView() = default;
    virtual void showTable() const = 0;
    virtual void requestCorrection() const = 0;
    virtual void requestCategoryForMaxTax() const = 0;
    virtual void requestNewRecord() = 0;
    virtual void requestSearchKey() const = 0;
    virtual void requestDeleteKey() = 0;
    virtual void requestFindTypesByInn() const = 0;
    virtual void requestNewPayments() = 0;
};
class ConsoleTaxDialogView final : public TaxView {
public:
    explicit ConsoleTaxDialogView(TaxPresenter &pres) : pres_(pres){}
    /**
     * @brief Показать все записи таблицы.
     *
     * Метод выводит пользователю полное содержимое таблицы налогоплательщиков.
     */
    void showTable() const override {
        if (pres_.print_table().empty()) {
            std::cout << "Таблица пуста." << std::endl;
            return;
        }
        std::cout << "================ ТАБЛИЦА НАЛОГОПЛАТЕЛЬЩИКОВ ================" << std::endl;
        int idx = 1;
        for (const auto& rec : pres_.print_table()) {
            std::cout << "Налогоплательщик №" << idx++ << std::endl;
            std::cout << "ИНН: " << rec.inn_ << std::endl;
            const WorkerDTO& w = rec.worker;
            std::cout << "Тип: "
                      << ((w.type == TaxpayerType::Budget) ? "Бюджетник" : "Контрактник")
                      << std::endl;
            std::cout << "ФИО: " << w.fullName << std::endl;
            std::cout << "Место работы: " << w.workplace << std::endl;
            std::cout << "Должность: " << w.position << std::endl;
            if (w.type == TaxpayerType::Contract) {
                std::cout << "Номер контракта: " << w.contractNum << std::endl;
            }
            std::cout << "Выплаты: ";
            if (w.payments.empty()) {
                std::cout << "нет";
            } else {
                for (std::size_t i = 0; i < w.payments.size(); ++i) {
                    const auto& p = w.payments[i];
                    std::cout << p.amount << " (" << p.note << ")";
                    if (i + 1 < w.payments.size()) {
                        std::cout << ", ";
                    }
                }
            }
            std::cout << std::endl;
        }
    };
    /**
    * @brief Запросить у пользователя данные для корректировки записи и выполнить корректировку.
    *
    * Ожидается, что реализация:
    * 1) запросит ключ записи (ИНН + номер контракта);
    * 2) запросит новые значения полей;
    * 3) передаст данные в Presenter для обновления записи.
    *
    * @throws std::exception В случае ошибок ввода/обработки (реализация может ловить и выводить сообщение).
    */
    static void showRecord(const TaxKeyDTO& rec){
        std::cout << "ИНН: " << rec.inn_ << std::endl;
        const WorkerDTO& w = rec.worker;
        std::cout << "Тип: "
                  << ((w.type == TaxpayerType::Budget) ? "Бюджетник" : "Контрактник")
                  << std::endl;
        std::cout << "ФИО: " << w.fullName << std::endl;
        std::cout << "Место работы: " << w.workplace << std::endl;
        std::cout << "Должность: " << w.position << std::endl;
        if (w.type == TaxpayerType::Contract) {
            std::cout << "Номер контракта: " << w.contractNum << std::endl;
        }
        std::cout << "Выплаты: ";
        if (w.payments.empty()) {
            std::cout << "нет";
        } else {
            for (std::size_t i = 0; i < w.payments.size(); ++i) {
                const auto& p = w.payments[i];
                std::cout << p.amount << " (" << p.note << ")";
                if (i + 1 < w.payments.size()) {
                    std::cout << ", ";
                }
            }
        }
        std::cout << std::endl;
    }
    /**
    * @brief Запросить у пользователя данные для корректировки записи и выполнить корректировку.
    *
    * Ожидается, что реализация:
    * 1) запросит ключ записи (ИНН + номер контракта);
    * 2) запросит новые значения полей;
    * 3) передаст данные в Presenter для обновления записи.
    *
    * @throws std::exception В случае ошибок ввода/обработки (реализация может ловить и выводить сообщение).
    */
    void requestCorrection() const override {
        try {
            SearchDTO key{};
            std::cout << "Введите ИНН: " << std::endl;
            std::cin >> key.inn_;
            std::cout << "Введите номер контракта (0 для бюджетника): " << std::endl;
            std::cin >> key.contractNum;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            TaxKeyDTO current = pres_.findRecordDto(key);
            std::cout << "Текущая запись:" << std::endl;
            showRecord(current);
            TaxKeyDTO updated{};
            updated.inn_ = current.inn_;
            updated.worker.type = current.worker.type;
            updated.worker.contractNum = current.worker.contractNum;
            std::cout << "Введите новое ФИО: " << std::endl;
            std::getline(std::cin, updated.worker.fullName);
            std::cout << "Введите новое место работы: " << std::endl;
            std::getline(std::cin, updated.worker.workplace);
            std::cout << "Введите новую должность: " << std::endl;
            std::getline(std::cin, updated.worker.position);
            updated.worker.payments = current.worker.payments;
            std::cout << "Введите выплаты одной строкой\n"
                         "Формат: сумма|YYYY-MM-DD|тип, сумма|YYYY-MM-DD|тип\n"
                         "Пример: 15000|2024-03-01|премия, 32000|2024-04-15|зарплата\n";
            std::string line;
            std::getline(std::cin, line);
            std::stringstream ss(line);
            std::string paymentStr;
            while (std::getline(ss, paymentStr, ',')) {
                std::stringstream ps(paymentStr);
                std::string amountStr, dateStr, note;
                std::getline(ps, amountStr, '|');
                std::getline(ps, dateStr, '|');
                std::getline(ps, note);
                PaymentDTO p{};
                p.amount = std::stoul(amountStr);
                int y, m, d;
                char dash1, dash2;
                std::stringstream ds(dateStr);
                ds >> y >> dash1 >> m >> dash2 >> d;
                p.date = std::chrono::year{y} /
                         std::chrono::month{static_cast<unsigned>(m)} /
                         std::chrono::day{static_cast<unsigned>(d)};
                p.note = note;
                updated.worker.payments.push_back(std::move(p));
            }
            pres_.correctRecord(updated);
            std::cout << "Запись успешно скорректирована." << std::endl;
        }
        catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << std::endl;
        }
    }
    /**
     * @brief Запросить категорию налогоплательщика для поиска записи с максимальным налогом.
     *
     * Реализация запрашивает у пользователя категорию (например, Budget/Contract),
     * затем вызывает Presenter для получения записи с максимальным налогом в выбранной категории
     * и выводит результат.
     *
     * @throws std::exception В случае отсутствия записей выбранной категории или иных ошибок.
     */
    void requestCategoryForMaxTax() const override {
        try {
            std::cout << "Выберите категорию налогоплательщика:" << std::endl;
            std::cout << "1) Бюджетник" << std::endl;
            std::cout << "2) Контрактник" << std::endl;
            int choice = 0;
            std::cin >> choice;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            TaxpayerType type;
            if (choice == 1) {
                type = TaxpayerType::Budget;
            } else if (choice == 2) {
                type = TaxpayerType::Contract;
            } else {
                throw std::invalid_argument("Неверный выбор категории");
            }
            TaxKeyDTO result = pres_.findMaxByCategoryDto(type);
            std::cout << "Налогоплательщик с максимальным налогом:" << std::endl;
            showRecord(result);
        }
        catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << std::endl;
        }
    }
    /**
     * @brief Запросить у пользователя данные для добавления новой записи и выполнить добавление.
     *
     * Реализация запрашивает необходимые поля новой записи (ИНН, данные работника, выплаты и т.п.),
     * формирует DTO и передаёт его в Presenter.
     *
     * @throws std::exception В случае ошибок валидации/дублирования и т.п.
     */
    void requestNewRecord() override {
        try {
            TaxKeyDTO dto{};
            std::cout << "Введите ИНН: " << std::endl;
            std::cin >> dto.inn_;
            std::cout << "Выберите категорию налогоплательщика:" << std::endl;
            std::cout << "1) Бюджетник" << std::endl;
            std::cout << "2) Контрактник" << std::endl;
            int choice = 0;
            std::cin >> choice;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (choice == 1) {
                dto.worker.type = TaxpayerType::Budget;
                dto.worker.contractNum = 0;
            } else if (choice == 2) {
                dto.worker.type = TaxpayerType::Contract;
                std::cout << "Введите номер контракта: " << std::endl;
                std::cin >> dto.worker.contractNum;
            } else {
                throw std::invalid_argument("Неверный выбор категории");
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Введите ФИО: " << std::endl;
            std::getline(std::cin, dto.worker.fullName);
            std::cout << "Введите место работы: " << std::endl;
            std::getline(std::cin, dto.worker.workplace);
            std::cout << "Введите должность: " << std::endl;
            std::getline(std::cin, dto.worker.position);
            std::cout << "Введите выплаты одной строкой\n"
                         "Формат: сумма|YYYY-MM-DD|тип, сумма|YYYY-MM-DD|тип\n"
                         "Пример: 15000|2024-03-01|премия, 32000|2024-04-15|зарплата\n";
            std::string line;
            std::getline(std::cin, line);
            std::stringstream ss(line);
            std::string paymentStr;
            while (std::getline(ss, paymentStr, ',')) {
                std::stringstream ps(paymentStr);
                std::string amountStr, dateStr, note;
                std::getline(ps, amountStr, '|');
                std::getline(ps, dateStr, '|');
                std::getline(ps, note);
                PaymentDTO p{};
                p.amount = std::stoul(amountStr);
                int y, m, d;
                char dash1, dash2;
                std::stringstream ds(dateStr);
                ds >> y >> dash1 >> m >> dash2 >> d;
                p.date = std::chrono::year{y} /
                         std::chrono::month{static_cast<unsigned>(m)} /
                         std::chrono::day{static_cast<unsigned>(d)};
                p.note = note;
                dto.worker.payments.push_back(std::move(p));
            }
            pres_.addRecord(dto);
            std::cout << "Запись успешно добавлена." << std::endl;
        }
        catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << std::endl;
        }
    }
    /**
     * @brief Запросить у пользователя ключ для удаления записи и выполнить удаление.
     *
     * Ключ удаления обычно включает ИНН и номер контракта (0 для бюджетника).
     *
     * @throws std::exception Если запись не найдена или произошла ошибка.
     */
    void requestDeleteKey() override{
        try {
            SearchDTO dto{};
            std::cout << "Введите ИНН: " << std::endl;
            std::cin >> dto.inn_;
            std::cout << "Введите номер контракта (0 для бюджетника): " << std::endl;
            std::cin >> dto.contractNum;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            pres_.deleteRecord(dto);
            std::cout << "Запись успешно удалена." << std::endl;
        }
        catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << std::endl;
        }
    }
    /**
    * @brief Запросить у пользователя ключ для поиска записи и вывести найденную запись.
    *
    * Ключ поиска обычно включает ИНН и номер контракта (0 для бюджетника).
    *
    * @throws std::exception Если запись не найдена или произошла ошибка.
    */
    void requestSearchKey() const override {
        try {
            SearchDTO dto{};
            std::cout << "Введите ИНН: " << std::endl;
            std::cin >> dto.inn_;
            std::cout << "Введите номер контракта (0 для бюджетника): " << std::endl;
            std::cin >> dto.contractNum;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            TaxKeyDTO result = pres_.findRecordDto(dto);
            std::cout << "Запись найдена:" << std::endl;
            showRecord(result);
        }
        catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << std::endl;
        }
    }
    /**
     * @brief Запросить у пользователя ИНН и вывести тип(ы) работника для этого ИНН.
     *
     * В таблице может существовать до двух записей с одинаковым ИНН и разными типами работника.
     * Реализация должна запросить ИНН, получить результат у Presenter и вывести:
     * - наличие бюджетника;
     * - наличие контрактника и номер контракта (если применимо).
     *
     * @throws std::exception Если по данному ИНН записи отсутствуют или произошла ошибка.
     */
    void requestFindTypesByInn() const override {
        try {
            long inn{};
            std::cout << "Введите ИНН: " << std::endl;
            std::cin >> inn;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            InnWorkerTypesDTO dto = pres_.findWorkerTypesByInn(inn);
            std::cout << "Результат поиска по ИНН: " << inn << std::endl;
            std::cout << "Тип(ы) работника:" << std::endl;
            if (dto.budget) {
                std::cout << " - Бюджетник" << std::endl;
            }
            if (dto.cont) {
                std::cout << " - Контрактник (номер контракта: " << dto.num << ")" << std::endl;
            }
        }
        catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << std::endl;
        }
    }
    /**
     * @brief Запросить у пользователя данные для добавления новых выплат к существующей записи.
     *
     * Реализация запрашивает ключ записи (ИНН + номер контракта) и список новых выплат,
     * затем передаёт данные в Presenter.
     *
     * @throws std::exception Если запись не найдена или произошла ошибка.
     */
    void requestNewPayments() override {
        try {
            TaxKeyDTO t{};
            std::vector<PaymentDTO> pays;
            std::cout << "Введите ИНН: " << std::endl;
            std::cin >> t.inn_;
            std::cout << "Введите номер контракта (0 для бюджетника): " << std::endl;
            std::cin >> t.worker.contractNum;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Введите выплаты одной строкой\n"
                         "Формат: сумма|YYYY-MM-DD|тип, сумма|YYYY-MM-DD|тип\n"
                         "Пример: 15000|2024-03-01|премия, 32000|2024-04-15|зарплата\n";
            std::string line;
            std::getline(std::cin, line);
            std::stringstream ss(line);
            std::string paymentStr;
            while (std::getline(ss, paymentStr, ',')) {
                std::stringstream ps(paymentStr);
                std::string amountStr, dateStr, note;
                std::getline(ps, amountStr, '|');
                std::getline(ps, dateStr, '|');
                std::getline(ps, note);
                PaymentDTO p{};
                p.amount = std::stoul(amountStr);
                int y, m, d;
                char dash1, dash2;
                std::stringstream ds(dateStr);
                ds >> y >> dash1 >> m >> dash2 >> d;
                p.date = std::chrono::year{y}
                / std::chrono::month{static_cast<unsigned>(m)}
                / std::chrono::day{static_cast<unsigned>(d)};
                p.note = note;
                pays.push_back(std::move(p));
            }
            pres_.addPays(t, pays);
            std::cout << "Выплаты успешно добавлены." << std::endl;
        }
        catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << std::endl;
        }
    }
private:
    TaxPresenter &pres_;
};
#endif