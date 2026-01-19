#ifndef TAX_SERVICE_MAPPER_HPP
#define TAX_SERVICE_MAPPER_HPP
#include"dto.hpp"
#include"../entity/entity.hpp"
#include"../repository/repository.hpp"
struct mapper {
    std::vector<Payment> static to_payment(const std::vector<PaymentDTO>& dtos) {
        std::vector<Payment> result;
        result.reserve(dtos.size());
        for (const auto& dto : dtos) {
            result.emplace_back(
                dto.amount,
                dto.date,
                dto.note
            );
        }
        return result;
    }
    std::unique_ptr<Taxpayer> static to_worker(const WorkerDTO& dto) {
        std::unique_ptr<Taxpayer> worker;
        switch (dto.type) {
            case TaxpayerType::Budget:
                worker = std::make_unique<BudgetWorker>(
                    dto.fullName,
                    dto.workplace,
                    dto.position,
                    to_payment(dto.payments)
                );
                break;

            case TaxpayerType::Contract:
                if (dto.contractNum == 0) {
                    throw std::invalid_argument(
                        "ContractWorker requires non-zero contractNum"
                    );
                }
                worker = std::make_unique<ContractWorker>(
                    dto.fullName,
                    dto.workplace,
                    dto.position,
                    dto.contractNum,
                    to_payment(dto.payments)
                );
                break;
            default:
                throw std::logic_error("Unknown TaxpayerType");
        }
        return worker;
    }
    TaxKey static to_taxkey(const TaxKeyDTO &dto) {
        TaxKey key(to_worker(dto.worker), dto.inn_);
        return key;
    }
    static std::vector<PaymentDTO> to_payment_dto(const std::vector<Payment>& payments) {
        std::vector<PaymentDTO> result;
        result.reserve(payments.size());
        for (const auto& p : payments) {
            result.push_back(PaymentDTO{
                .amount = p.amount(),
                .date   = p.date(),
                .note   = p.note()
            });
        }
        return result;
    }
    static WorkerDTO to_worker_dto(const Taxpayer& w) {
        WorkerDTO dto;
        dto.fullName   = w.getFullName();
        dto.workplace  = w.getWorkplace();
        dto.position   = w.getPosition();
        dto.type       = w.getType();
        dto.contractNum = (w.getType() == TaxpayerType::Contract) ? w.getContractNum() : 0;
        dto.payments   = to_payment_dto(w.getPayment());
        return dto;
    }
    static TaxKeyDTO to_taxkey_dto(const TaxKey& key) {
        TaxKeyDTO dto;
        dto.inn_ = key.getInn();
        dto.worker = to_worker_dto(*key.getTaxpayer());
        return dto;
    }
};
#endif