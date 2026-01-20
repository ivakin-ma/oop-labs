#ifndef TAX_SERVICE_MAPPER_HPP
#define TAX_SERVICE_MAPPER_HPP
#include"dto.hpp"
#include"../entity/entity.hpp"
#include"../repository/repository.hpp"
/**
 * @brief Набор функций преобразования между DTO и доменными объектами.
 *
 * Структура mapper содержит статические методы для конвертации:
 * - PaymentDTO <-> Payment
 * - WorkerDTO <-> Taxpayer (BudgetWorker/ContractWorker)
 * - TaxKeyDTO <-> TaxKey
 *
 * Mapper используется для отделения представления данных (DTO) от доменной модели.
 * Все методы являются статическими и не требуют создания объекта mapper.
 */
struct mapper {
    /**
     * @brief Преобразовать список PaymentDTO в список Payment.
     *
     * @param dtos Вектор DTO выплат.
     * @return Вектор доменных объектов выплат.
     */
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
    /**
     * @brief Преобразовать WorkerDTO в объект Taxpayer.
     *
     * В зависимости от типа (TaxpayerType) создаёт соответствующий объект:
     * - BudgetWorker для TaxpayerType::Budget
     * - ContractWorker для TaxpayerType::Contract
     *
     * @param dto DTO работника.
     * @return Указатель (unique_ptr) на созданного налогоплательщика.
     *
     * @throws std::invalid_argument Если для контрактника номер контракта равен 0.
     * @throws std::logic_error Если тип налогоплательщика неизвестен.
     */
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
                        "Для контрактника номер контракта не может быть равен нулю."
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
                throw std::logic_error("Неизвестный тип налогоплательщика.");
        }
        return worker;
    }
    /**
     * @brief Преобразовать TaxKeyDTO в доменный объект TaxKey.
     *
     * @param dto DTO записи (ключ и данные работника).
     * @return Доменный объект TaxKey.
     *
     * @throws std::exception Возможны исключения из to_worker().
     */
    TaxKey static to_taxkey(const TaxKeyDTO &dto) {
        TaxKey key(to_worker(dto.worker), dto.inn_);
        return key;
    }
    /**
     * @brief Преобразовать список Payment в список PaymentDTO.
     *
     * @param payments Вектор доменных выплат.
     * @return Вектор DTO выплат.
     */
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
    /**
     * @brief Преобразовать доменный объект Taxpayer в WorkerDTO.
     *
     * Заполняет поля ФИО, место работы, должность, тип налогоплательщика,
     * номер контракта (если применимо) и список выплат.
     *
     * @param w Доменный объект налогоплательщика.
     * @return DTO работника.
     */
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
    /**
     * @brief Преобразовать доменный объект TaxKey в TaxKeyDTO.
     *
     * @param key Доменный объект записи.
     * @return DTO записи.
     */
    static TaxKeyDTO to_taxkey_dto(const TaxKey& key) {
        TaxKeyDTO dto;
        dto.inn_ = key.getInn();
        dto.worker = to_worker_dto(*key.getTaxpayer());
        return dto;
    }
};
#endif