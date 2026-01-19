#ifndef TAX_SERVICE_REPOSITORY_HPP
#define TAX_SERVICE_REPOSITORY_HPP
#include <memory>
#include <utility>
#include "table.hpp"
#include "../entity/entity.hpp"
class TaxKey {
    std::unique_ptr<Taxpayer> item_;
    long inn_;
public:
    TaxKey() = default;
    TaxKey(std::unique_ptr<Taxpayer> item,const long inn):
    item_(std::move(item)), inn_(inn){};
    long getInn() const { return inn_ ;};
    Taxpayer *getTaxpayer() const { return item_.get() ;};
};
class InMemoryTaxTableRepository {
public:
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
    repo::CrudTable<TaxKey> &getAll(){ return records_ ;};
private:
    repo::CrudTable<TaxKey> records_;
};
#endif // TAX_SERVICE_REPOSITORY_HPP
