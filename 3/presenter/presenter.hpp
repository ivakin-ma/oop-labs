#ifndef TAX_SERVICE_PRESENTER_HPP
#define TAX_SERVICE_PRESENTER_HPP
#include "../service/service.hpp"
#include "../mapper/mapper.hpp"
#include "../repository/repository.hpp"
class TaxPresenter {
public:
    virtual ~TaxPresenter() = default;
    virtual void addRecord(const TaxKeyDTO& dto) = 0;
    virtual void correctRecord(const TaxKeyDTO& dto) = 0;
    virtual unsigned long calculateTax(const TaxKeyDTO& dto) const = 0;
    virtual TaxKeyDTO findRecordDto(const SearchDTO& dto) const = 0;
    virtual void deleteRecord(const SearchDTO& dto) = 0;
    virtual TaxKeyDTO findMaxByCategoryDto(TaxpayerType type) const = 0;
};
class TaxPresenterImpl final : public TaxPresenter {
public:
    TaxPresenterImpl(TaxService& service, InMemoryTaxTableRepository& repo)
        : service_(service), repo_(repo) {}
    void addRecord(const TaxKeyDTO& dto) override {
        TaxKey key = mapper::to_taxkey(dto);
        service_.registerNewRecord(std::move(key));
    }
    void correctRecord(const TaxKeyDTO& dto) override {
        TaxKey key = mapper::to_taxkey(dto);
        service_.correctRecord(std::move(key));
    }
    unsigned long calculateTax(const TaxKeyDTO& dto) const override {
        TaxKey key = mapper::to_taxkey(dto);
        return service_.calcTaxByKey(key);
    }
    TaxKeyDTO findRecordDto(const SearchDTO& dto) const override {
        TaxKey* rec = repo_.search_el(dto.inn_, dto.contractNum);
        if (!rec) {
            throw std::logic_error("Record not found");
        }
        return mapper::to_taxkey_dto(*rec);
    }
    void deleteRecord(const SearchDTO& dto) override {
        TaxKey* rec = repo_.search_el(dto.inn_, dto.contractNum);
        if (!rec) {
            throw std::logic_error("Record not found");
        }
        repo_.remove_el(dto.inn_, dto.contractNum);
    }
    TaxKeyDTO findMaxByCategoryDto(TaxpayerType type) const override {
        const TaxKey* rec = service_.findMaxTaxpayer(type);
        if (!rec) {
            throw std::logic_error("No taxpayers of this category");
        }
        return mapper::to_taxkey_dto(*rec);
    }
private:
    TaxService& service_;
    InMemoryTaxTableRepository& repo_;
};
#endif