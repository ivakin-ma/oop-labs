#ifndef TAX_SERVICE_MODEL_HPP
#define TAX_SERVICE_MODEL_HPP
#include <string>
#include <chrono>
enum class TaxpayerType {Contract, Budget};
/**
 * @brief Доменная сущность выплаты.
 *
 * Класс Payment описывает одну выплату налогоплательщика:
 * - сумма выплаты;
 * - дата выплаты;
 * - тип/примечание (например: "зарплата", "премия" и т.п.).
 */
class Payment {
  unsigned long amount_;
  std::chrono::year_month_day date_;
  std::string type_;
public:
  Payment(const unsigned long amount,const std::chrono::year_month_day date,std::string note) :
  amount_(amount), date_(date), type_(std::move(note)){};
  [[nodiscard]]unsigned long amount() const noexcept { return amount_; }
  [[nodiscard]]std::chrono::year_month_day date() const noexcept { return date_; }
  [[nodiscard]]const std::string& note() const noexcept { return type_; }
  void set_note(const std::string& note) {
    type_ = note;
  };
};
/**
 * @brief Абстрактный интерфейс налогоплательщика.
 *
 * Класс Taxpayer задаёт общий контракт для различных типов налогоплательщиков
 * (например, бюджетник и контрактник). Содержит методы доступа к персональным данным,
 * получения типа, расчёта годового дохода и управления выплатами.
 */
class Taxpayer {
public:
  virtual ~Taxpayer() = default;
  [[nodiscard]]virtual TaxpayerType getType() const = 0;
  [[nodiscard]]virtual const std::string &getFullName() const = 0;
  [[nodiscard]]virtual const std::string &getWorkplace() const = 0;
  [[nodiscard]]virtual const std::string &getPosition() const = 0;
  /**
   * @brief Рассчитать годовой доход.
   *
   * Обычно вычисляется как сумма всех выплат.
   *
   * @return Годовой доход.
   */
  [[nodiscard]]virtual unsigned long calcAnnualIncome() const = 0;
  [[nodiscard]]virtual unsigned long int getContractNum() const = 0;
  /**
   * @brief Добавить выплаты налогоплательщику.
   *
   * @param p Вектор выплат для добавления.
   */
  virtual void addPayment(std::vector<Payment> p) = 0;
  [[nodiscard]]virtual std::vector<Payment> getPayment() const = 0;
};
/**
 * @brief Базовая реализация налогоплательщика с общими полями.
 *
 * Класс DefaultWorker содержит общие данные и реализацию большинства методов:
 * - ФИО, место работы, должность;
 * - список выплат;
 * - номер контракта;
 * - расчёт годового дохода как суммы выплат.
 *
 * Конкретный тип (Budget/Contract) определяется в наследниках через getType().
 */
class DefaultWorker : public Taxpayer {
protected:
  std::string full_name;
  std::string work_place;
  std::string position;
  std::vector<Payment> payments;
  unsigned long int contractNum;
public:
  DefaultWorker(std::string fullName,
               std::string workplace,
               std::string position,
               std::vector<Payment> pays,
               const unsigned long con)
    : full_name(std::move(fullName)),
      work_place(std::move(workplace)),
      position(std::move(position)),
      payments(std::move(pays)),
      contractNum(con){};
  [[nodiscard]]const std::string& getFullName() const override { return full_name; }
  [[nodiscard]]const std::string& getWorkplace() const override { return work_place; }
  [[nodiscard]]const std::string& getPosition() const override { return position; }
  void addPayment(std::vector<Payment> p) override { payments.insert(payments.end(), p.begin(), p.end()); }
  [[nodiscard]]std::vector<Payment> getPayment() const override { return payments; }
  [[nodiscard]]unsigned long calcAnnualIncome() const override{
    unsigned long sum = 0;
    for (const auto& p : payments) {
      sum += p.amount();
    }
    return sum;
  }
  [[nodiscard]]unsigned long int getContractNum() const override { return contractNum ;}
};
/**
 * @brief Налогоплательщик-бюджетник.
 *
 * Номер контракта для бюджетника фиксирован и равен 0.
 */
class BudgetWorker final : public DefaultWorker {
public:
  BudgetWorker(const std::string& fullName,
               const std::string& workplace,
               const std::string& position,
               const std::vector<Payment> &pays)
                 : DefaultWorker(fullName, workplace, position, pays, 0){};

  [[nodiscard]]TaxpayerType getType() const override { return TaxpayerType::Budget; }
};
/**
 * @brief Налогоплательщик-контрактник.
 *
 * Хранит ненулевой номер контракта.
 */
class ContractWorker final : public DefaultWorker {
public:
  ContractWorker(const std::string& fullName,
               const std::string& workplace,
               const std::string& position,
               const unsigned long contract_num,
               const std::vector<Payment> &pays)
                  : DefaultWorker(fullName, workplace, position,pays, contract_num){};
  [[nodiscard]]TaxpayerType getType() const override { return TaxpayerType::Contract; }
};
#endif