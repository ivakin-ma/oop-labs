#ifndef TAX_SERVICE_PRESENTER_HPP
#define TAX_SERVICE_PRESENTER_HPP
#include "../service/service.hpp"
#include "../mapper/mapper.hpp"
#include "../repository/repository.hpp"
/**
 * @brief Интерфейс слоя Presenter (презентера) для работы с налоговыми данными.
 *
 * Класс TaxPresenter связывает слой представления (View) и сервисный слой (Service).
 * Он принимает данные в виде DTO, вызывает соответствующие операции сервиса
 * и возвращает результаты в форме DTO, не выполняя прямой работы с вводом/выводом.
 *
 * Presenter инкапсулирует прикладную логику взаимодействия между View и Service.
 */
class TaxPresenter {
public:
    virtual ~TaxPresenter() = default;
    virtual void addRecord(const TaxKeyDTO& dto) = 0;
    virtual void correctRecord(const TaxKeyDTO& dto) = 0;
    [[nodiscard]] virtual unsigned long calculateTax(const TaxKeyDTO& dto) const = 0;
    [[nodiscard]] virtual TaxKeyDTO findRecordDto(const SearchDTO& dto) const = 0;
    virtual void deleteRecord(const SearchDTO& dto) = 0;
    [[nodiscard]] virtual TaxKeyDTO findMaxByCategoryDto(TaxpayerType type) const = 0;
    [[nodiscard]] virtual std::vector<TaxKeyDTO> print_table() const = 0;
    [[nodiscard]] virtual InnWorkerTypesDTO findWorkerTypesByInn(long inn) const = 0;
    virtual void addPays(TaxKeyDTO t, std::vector<PaymentDTO> v) = 0;
};
class TaxPresenterImpl final : public TaxPresenter {
public:
    TaxPresenterImpl(TaxService& service, InMemoryTaxTableRepository& repo)
        : service_(service), repo_(repo) {}
    /**
     * @brief Добавить новую запись налогоплательщика.
     *
     * Принимает данные новой записи в виде DTO и передаёт их
     * в сервисный слой для регистрации.
     *
     * @param dto DTO с данными новой записи.
     *
     * @throws std::exception В случае ошибок валидации или добавления записи.
     */
    void addRecord(const TaxKeyDTO& dto) override {
        TaxKey key = mapper::to_taxkey(dto);
        service_.registerNewRecord(std::move(key));
    }
    /**
     * @brief Скорректировать существующую запись налогоплательщика.
     *
     * Принимает DTO с обновлёнными данными записи и передаёт их
     * в сервисный слой для корректировки.
     *
     * @param dto DTO с обновлёнными данными записи.
     *
     * @throws std::exception Если запись не найдена или произошла ошибка корректировки.
     */
    void correctRecord(const TaxKeyDTO& dto) override {
        TaxKey key = mapper::to_taxkey(dto);
        service_.correctRecord(std::move(key));
    }
    /**
     * @brief Рассчитать налог для указанной записи.
     *
     * Метод инициирует расчёт налога для записи,
     * заданной переданным DTO.
     *
     * @param dto DTO, определяющий запись налогоплательщика.
     * @return Рассчитанная сумма налога.
     *
     * @throws std::exception Если запись не найдена или произошла ошибка расчёта.
     */
    [[nodiscard]] unsigned long calculateTax(const TaxKeyDTO& dto) const override {
        TaxKey key = mapper::to_taxkey(dto);
        return service_.calcTaxByKey(key);
    }
    /**
     * @brief Найти запись по ключу поиска.
     *
     * Выполняет поиск записи по ИНН и номеру контракта
     * и возвращает найденную запись в виде DTO.
     *
     * @param dto DTO с параметрами поиска.
     * @return DTO найденной записи.
     *
     * @throws std::exception Если запись не найдена.
     */
    [[nodiscard]] TaxKeyDTO findRecordDto(const SearchDTO& dto) const override {
        TaxKey* rec = repo_.search_el(dto.inn_, dto.contractNum);
        if (!rec) {
            throw std::logic_error("Запись не найдена.");
        }
        return mapper::to_taxkey_dto(*rec);
    }
    /**
     * @brief Удалить запись по ключу поиска.
     *
     * Выполняет удаление записи, определяемой параметрами поиска.
     *
     * @param dto DTO с параметрами поиска (ИНН и номер контракта).
     *
     * @throws std::exception Если запись не найдена или произошла ошибка удаления.
     */
    void deleteRecord(const SearchDTO& dto) override {
        TaxKey* rec = repo_.search_el(dto.inn_, dto.contractNum);
        if (!rec) {
            throw std::logic_error("Запись не найдена.");
        }
        repo_.remove_el(dto.inn_, dto.contractNum);
    }
    /**
     * @brief Найти запись с максимальным налогом в заданной категории.
     *
     * Метод инициирует поиск налогоплательщика с наибольшей суммой налога
     * среди записей указанной категории.
     *
     * @param type Тип налогоплательщика.
     * @return DTO записи с максимальным налогом.
     *
     * @throws std::exception Если записи данной категории отсутствуют.
     */
    [[nodiscard]] TaxKeyDTO findMaxByCategoryDto(TaxpayerType type) const override {
        const TaxKey* rec = service_.findMaxTaxpayer(type);
        if (!rec) {
            throw std::logic_error("Нет налогоплательщиков данной категории.");
        }
        return mapper::to_taxkey_dto(*rec);
    }
    /**
     * @brief Получить все записи таблицы.
     *
     * Возвращает все записи налогоплательщиков в виде вектора DTO.
     *
     * @return Вектор DTO всех записей таблицы.
     */
    [[nodiscard]] std::vector<TaxKeyDTO> print_table() const override {
        std::vector<TaxKeyDTO> result;
        result.reserve(repo_.getAll().size());
        for (auto & it : repo_.getAll()) {
            result.push_back(mapper::to_taxkey_dto(it));
        }
        return result;
    }
    /**
     * @brief Найти тип(ы) работника по ИНН.
     *
     * Выполняет поиск записей с заданным ИНН и возвращает информацию
     * о наличии бюджетника и/или контрактника.
     *
     * @param inn ИНН налогоплательщика.
     * @return DTO с информацией о типах работника для данного ИНН.
     *
     * @throws std::exception Если записи с данным ИНН не найдены.
     */
    [[nodiscard]] InnWorkerTypesDTO findWorkerTypesByInn(long inn) const override{
        InnWorkerTypesDTO out{};
        for (auto & rec : repo_.getAll()) {
            if (rec.getInn() != inn) {
                continue;
            }
            auto t = rec.getTaxpayer();
            if (t->getType() == TaxpayerType::Budget) {
                out.budget = true;
            }else {
                out.cont = true;
                out.num = t->getContractNum();
            }
        }
        if (out.budget + out.cont == 0) {
            throw std::logic_error("Запись не найдена.");
        }
        return out;
    }
    /**
     * @brief Добавить новые выплаты к существующей записи.
     *
     * Метод принимает DTO записи и список новых выплат,
     * после чего передаёт данные в сервисный слой для добавления выплат.
     *
     * @param t DTO записи налогоплательщика.
     * @param v Вектор DTO новых выплат.
     *
     * @throws std::exception Если запись не найдена или произошла ошибка добавления выплат.
     */
    void addPays(TaxKeyDTO t, std::vector<PaymentDTO> v) override{
        repo_.search_el(t.inn_, t.worker.contractNum)->getTaxpayer()->addPayment(mapper::to_payment(v));
    }
private:
    TaxService& service_;
    InMemoryTaxTableRepository& repo_;
};
#endif