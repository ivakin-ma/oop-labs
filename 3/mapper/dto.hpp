#ifndef TAX_SERVICE_DTO_HPP
#define TAX_SERVICE_DTO_HPP
#include <string>
#include <vector>
#include <chrono>
#include"../entity/entity.hpp"
struct PaymentDTO {
    unsigned long amount{};
    std::chrono::year_month_day date{};
    std::string note;
};
struct NewPayment {
    std::vector<PaymentDTO> pay;
};
struct WorkerDTO {
    std::string fullName;
    std::string workplace;
    std::string position;
    TaxpayerType type;
    std::vector<PaymentDTO> payments;
    unsigned long contractNum{};
};
struct TaxKeyDTO {
    long inn_;
    WorkerDTO worker;
};
struct SearchDTO {
    long inn_;
    unsigned long contractNum{};
};
struct InnWorkerTypesDTO {
    bool budget;
    bool cont;
    unsigned long num{};
};
#endif