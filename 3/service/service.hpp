#ifndef TAX_SERVICE_SERVICE_HPP
#define TAX_SERVICE_SERVICE_HPP
#include <memory>
#include "../repository/repository.hpp"
#include "../entity/entity.hpp"
class TaxService {
public:
    virtual ~TaxService() = default;

    virtual void registerNewRecord(TaxKey key) = 0;
    virtual unsigned long calcTaxByKey(const TaxKey& key) const = 0;
    virtual void correctRecord(TaxKey key) = 0;
    virtual const TaxKey*
        findMaxTaxpayer(TaxpayerType type) const = 0;
};
class TaxServiceImpl final : public TaxService {
    InMemoryTaxTableRepository& repo_;
public:
    explicit TaxServiceImpl(InMemoryTaxTableRepository& repo)
        : repo_(repo) {}
    void registerNewRecord(TaxKey key) override {
        if (key.getTaxpayer()->getType() == TaxpayerType::Contract &&
            key.getTaxpayer()->getContractNum() == 0) {
            throw std::invalid_argument(
                "ContractWorker requires non-zero contractNum"
            );
            }
        if (repo_.search_el(key.getInn(), key.getTaxpayer()->getContractNum()) != nullptr) {
            throw std::logic_error("Duplicate record: same INN and contract number already exists");
        }
        repo_.sorted_insert(std::move(key));
    }
    unsigned long calcTaxByKey(const TaxKey& key) const override {
        TaxKey* rec = repo_.search_el(
            key.getInn(),
            key.getTaxpayer()->getContractNum()
        );
        if (!rec) {
            throw std::logic_error("Taxpayer not found");
        }
        Taxpayer* t = rec->getTaxpayer();
        unsigned long income = t->calcAnnualIncome();
        unsigned long tax = income * 0.13;
        return tax;
    }
    void correctRecord(TaxKey key) override {
        unsigned long con =
        (key.getTaxpayer()->getType() == TaxpayerType::Contract)
            ? key.getTaxpayer()->getContractNum()
            : 0;
        TaxKey* old = repo_.search_el(key.getInn(), con);
        if (!old) {
            throw std::logic_error("Record not found for correction");
        }
        repo_.remove_el(key.getInn(), con);
        repo_.sorted_insert(std::move(key));
    };
    const TaxKey*
        findMaxTaxpayer(const TaxpayerType type) const override {
        const TaxKey* best = nullptr;
        unsigned long maxTax = 0;
        for (auto it = repo_.getAll().begin();
             it != repo_.getAll().end(); ++it)
        {
            const Taxpayer* t = it->getTaxpayer();
            if (!t) continue;
            if (t->getType() != type) continue;
            unsigned long tax = t->calcAnnualIncome() * 0.13;
            if (tax > maxTax) {
                maxTax = tax;
                best = &(*it);
            }
        }
        return best;
    };
};
#endif