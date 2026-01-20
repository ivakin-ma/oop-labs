#ifndef TAX_SERVICE_SERVICE_HPP
#define TAX_SERVICE_SERVICE_HPP
#include "../repository/repository.hpp"
#include "../entity/entity.hpp"
#include <cmath>
#include <stdexcept>
#include <thread>
/**
 * @brief Интерфейс сервисного слоя для работы с налоговыми данными.
 *
 * Класс TaxService определяет бизнес-логику приложения и инкапсулирует
 * операции над записями налогоплательщиков:
 * - регистрацию новых записей;
 * - расчёт налога;
 * - корректировку существующих записей;
 * - поиск налогоплательщика с максимальным налогом по категории.
 *
 * Реализация сервиса не занимается вводом/выводом данных и не зависит
 * от конкретного пользовательского интерфейса.
 */
class TaxService {
public:
    virtual ~TaxService() = default;
    virtual void registerNewRecord(TaxKey key) = 0;
    [[nodiscard]]virtual unsigned long calcTaxByKey(const TaxKey& key) const = 0;
    virtual void correctRecord(TaxKey key) = 0;
    [[nodiscard]]virtual const TaxKey*
        findMaxTaxpayer(TaxpayerType type) const = 0;
    [[nodiscard]] virtual const TaxKey* findMaxTaxpayerMt(TaxpayerType type) const = 0;
};
class TaxServiceImpl final : public TaxService {
    InMemoryTaxTableRepository& repo_;
public:
    explicit TaxServiceImpl(InMemoryTaxTableRepository& repo)
        : repo_(repo) {}
    /**
     * @brief Зарегистрировать новую запись налогоплательщика.
     *
     * Добавляет новую запись в хранилище.
     * Реализация должна выполнять необходимую валидацию
     * (например, проверку уникальности записи и корректности данных).
     *
     * @param key Ключ записи с данными налогоплательщика.
     *
     * @throws std::exception В случае ошибок валидации или при попытке
     * добавления дублирующей записи.
     */
    void registerNewRecord(TaxKey key) override {
        if (key.getTaxpayer()->getType() == TaxpayerType::Contract &&
            key.getTaxpayer()->getContractNum() == 0) {
            throw std::invalid_argument(
                "Для контрактника номер контракта не может быть равен нулю."
            );
            }
        if (repo_.search_el(key.getInn(), key.getTaxpayer()->getContractNum()) != nullptr) {
            throw std::logic_error("Дублирующая запись: ИНН и номер контракта уже существуют.");
        }
        repo_.sorted_insert(std::move(key));
    }
    /**
     * @brief Рассчитать налог для заданной записи.
     *
     * Метод находит соответствующую запись в хранилище и вычисляет
     * величину налога на основе годового дохода налогоплательщика.
     *
     * @param key Ключ записи, для которой требуется рассчитать налог.
     * @return Рассчитанная сумма налога.
     *
     * @throws std::exception Если запись не найдена или произошла ошибка расчёта.
     */
    [[nodiscard]]unsigned long calcTaxByKey(const TaxKey& key) const override {
        TaxKey* rec = repo_.search_el(
            key.getInn(),
            key.getTaxpayer()->getContractNum()
        );
        if (!rec) {
            throw std::logic_error("Налогоплательщик не найден.");
        }
        Taxpayer* t = rec->getTaxpayer();
        long double income = t->calcAnnualIncome();
        auto tax = static_cast<unsigned long>(std::lround(income * 0.13));
        return tax;
    }
    /**
     * @brief Скорректировать существующую запись налогоплательщика.
     *
     * Метод заменяет существующую запись новой версией,
     * определяемой переданным ключом.
     *
     * @param key Ключ записи с обновлёнными данными.
     *
     * @throws std::exception Если запись для корректировки не найдена
     * или произошла ошибка обработки данных.
     */
    void correctRecord(TaxKey key) override {
        unsigned long con =
        (key.getTaxpayer()->getType() == TaxpayerType::Contract)
            ? key.getTaxpayer()->getContractNum()
            : 0;
        TaxKey* old = repo_.search_el(key.getInn(), con);
        if (!old) {
            throw std::logic_error("Запись для корректировки не найдена.");
        }
        repo_.remove_el(key.getInn(), con);
        repo_.sorted_insert(std::move(key));
    };
    /**
     * @brief Найти налогоплательщика с максимальным налогом в заданной категории.
     *
     * Выполняет поиск записи с наибольшей суммой налога
     * среди налогоплательщиков указанного типа.
     *
     * @param type Тип налогоплательщика (например, бюджетник или контрактник).
     * @return Указатель на запись с максимальным налогом или nullptr,
     * если налогоплательщики данной категории отсутствуют.
     */
    [[nodiscard]]const TaxKey*
        findMaxTaxpayer(const TaxpayerType type) const override {
        const TaxKey* best = nullptr;
        unsigned long maxTax = 0;
        // NOLINTNEXTLINE(modernize-loop-convert)
        for (auto it = repo_.getAll().begin();
             it != repo_.getAll().end(); ++it)
        {
            const Taxpayer* t = it->getTaxpayer();
            if (!t) continue;
            if (t->getType() != type) continue;
            auto tax = static_cast<unsigned long>(std::lround(static_cast<long double>(t->calcAnnualIncome()) * 0.13));
            if (tax > maxTax) {
                maxTax = tax;
                best = &(*it);
            }
        }
        return best;
    };
    [[nodiscard]] const TaxKey* findMaxTaxpayerMt(const TaxpayerType type) const override {
        const auto total = static_cast<std::size_t>(std::distance(repo_.getAll().begin(), repo_.getAll().end()));
        if (total == 0) return nullptr;
        unsigned int nThreads = std::thread::hardware_concurrency();
        if (nThreads == 0) nThreads = 8;                 // fallback как на слайде/в примере
        nThreads = static_cast<unsigned int>(std::min<std::size_t>(nThreads, total));
        if (nThreads == 0) nThreads = 1;
        struct LocalBest {
            const TaxKey* key = nullptr;
            unsigned long tax = 0;
        };
        std::vector<LocalBest> bests(nThreads);
        std::vector<std::thread> threads;
        threads.reserve(nThreads);
        auto chunkBegin = repo_.getAll().begin();
        const std::size_t baseChunk = total / nThreads;
        const std::size_t rem = total % nThreads;
        for (unsigned int i = 0; i < nThreads; ++i) {
            const std::size_t thisChunk = baseChunk + (i < rem ? 1u : 0u);
            auto chunkEnd = chunkBegin;
            std::advance(chunkEnd, static_cast<std::ptrdiff_t>(thisChunk));
            threads.emplace_back([&, i, chunkBegin, chunkEnd]() {
                LocalBest local;
                for (auto it = chunkBegin; it != chunkEnd; ++it) {
                    const Taxpayer* t = it->getTaxpayer();
                    if (!t) continue;
                    if (t->getType() != type) continue;
                    const auto tax = static_cast<unsigned long>(
                        std::lround(static_cast<long double>(t->calcAnnualIncome()) * 0.13L)
                    );
                    if (tax > local.tax) {
                        local.tax = tax;
                        local.key = &(*it);   // адрес элемента (TaxKey) в контейнере
                    }
                }
                bests[i] = local;
            });
            chunkBegin = chunkEnd;
        }
        for (auto& th : threads) th.join();
        const TaxKey* best = nullptr;
        unsigned long maxTax = 0;
        for (const auto& b : bests) {
            if (b.key && b.tax > maxTax) {
                maxTax = b.tax;
                best = b.key;
            }
        }
        return best;
    }
};
#endif
