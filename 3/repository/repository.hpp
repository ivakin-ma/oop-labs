#ifndef TAX_SERVICE_REPOSITORY_HPP
#define TAX_SERVICE_REPOSITORY_HPP
#include <memory>
#include <utility>
#include "table.hpp"
#include "../entity/entity.hpp"
class TaxKey {
    std::unique_ptr<Taxpayer> item_;
    long inn_{};
public:
    TaxKey() = default;
    TaxKey(std::unique_ptr<Taxpayer> item,const long inn):
    item_(std::move(item)), inn_(inn){};
    [[nodiscard]]long getInn() const { return inn_ ;};
    [[nodiscard]]Taxpayer *getTaxpayer() const { return item_.get() ;};
};
/**
 * @brief Репозиторий для хранения налоговых записей в оперативной памяти.
 *
 * Класс InMemoryTaxTableRepository реализует слой доступа к данным (Repository)
 * и предоставляет операции хранения, поиска, удаления и получения всех записей.
 *
 * Записи хранятся в отсортированном виде по ИНН, что позволяет использовать
 * бинарный поиск (std::lower_bound / std::upper_bound) для эффективного доступа.
 *
 * Репозиторий не содержит бизнес-логики и используется сервисным слоем.
 */
class InMemoryTaxTableRepository {
public:
    InMemoryTaxTableRepository() = default;
    /**
     * @brief Вставить запись в репозиторий с сохранением сортировки.
     *
     * Запись вставляется в контейнер таким образом, чтобы порядок
     * по ИНН сохранялся.
     *
     * @param item Запись налогоплательщика для добавления.
     */
    void sorted_insert(TaxKey item) {
        auto it = std::lower_bound(
                records_.begin(), records_.end(), item.getInn(),
                [](const TaxKey &p,const long value) {
                    return p.getInn() < value;
                }
            );
        auto index = static_cast<repo::CrudTable<std::unique_ptr<TaxKey>>::size_type>(it - records_.begin());
        records_.insert(index, std::move(item));
    }
    /**
     * @brief Найти запись по ИНН и номеру контракта.
     *
     * Выполняет поиск записи с заданным ИНН и номером контракта.
     * Для поиска используется диапазон записей с одинаковым ИНН.
     *
     * @param inn ИНН налогоплательщика.
     * @param con Номер контракта (0 для бюджетника).
     * @return Указатель на найденную запись или nullptr, если запись не найдена.
     */
    [[nodiscard]] TaxKey *search_el(const long inn,const unsigned long con) {
        auto lower_it = std::lower_bound(
                records_.begin(), records_.end(), inn,
                [](const TaxKey& rec, const long value) {
                    return rec.getInn() < value;
                }
            );
        if (lower_it == records_.end() || lower_it->getInn() != inn) {
            return nullptr;
        }
        auto upper_it = std::upper_bound(
                lower_it, records_.end(), inn,
                [](const long value, const TaxKey& rec) {
                    return value < rec.getInn();
                }
            );
        auto it = std::find_if(lower_it, upper_it,
                [&](const TaxKey& rec) {
                    return rec.getTaxpayer()->getContractNum() == con;
                }
            );
        if (it == upper_it) {
            return nullptr;
        }
        return &*it;
    }
    /**
     * @brief Удалить запись по ИНН и номеру контракта.
     *
     * Выполняет поиск записи с заданным ИНН и номером контракта
     * и удаляет её из репозитория.
     *
     * @param inn ИНН налогоплательщика.
     * @param con Номер контракта (0 для бюджетника).
     * @return true, если запись была найдена и удалена; false — если запись не найдена.
     */
    bool remove_el(const long inn, const unsigned long con) {
        auto lower_it = std::lower_bound(
            records_.begin(), records_.end(), inn,
            [](const TaxKey& rec, long value) {
                return rec.getInn() < value;
            }
        );
        if (lower_it == records_.end() || lower_it->getInn() != inn) {
            return false;
        }
        auto upper_it = std::upper_bound(
            lower_it, records_.end(), inn,
            [](long value, const TaxKey& rec) {
                return value < rec.getInn();
            }
        );
        auto it = std::find_if(
            lower_it, upper_it,
            [&](const TaxKey& rec) {
                auto* tp = rec.getTaxpayer();
                return tp && tp->getContractNum() == con;
            }
        );
        if (it == upper_it) {
            return false;
        }
        auto index = static_cast<repo::CrudTable<TaxKey>::size_type>(
            it - records_.begin()
        );
        records_.remove(index);
        return true;
    }
    /**
    * @brief Получить доступ ко всем записям репозитория.
    *
    * Метод возвращает ссылку на внутренний контейнер,
    * содержащий все записи налогоплательщиков.
    *
    * @return Ссылка на контейнер всех записей.
    */
    repo::CrudTable<TaxKey> &getAll(){ return records_ ;};
private:
    repo::CrudTable<TaxKey> records_;
};
#endif // TAX_SERVICE_REPOSITORY_HPP
