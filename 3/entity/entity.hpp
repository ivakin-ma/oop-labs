#ifndef TAX_SERVICE_MODEL_HPP
#define TAX_SERVICE_MODEL_HPP
#include <string>
#include <chrono>
enum class TaxpayerType {Contract, Budget};
class Payment {
  unsigned long amount_;
  std::chrono::year_month_day date_;
  std::string type_;
public:
  Payment(const double amount,const std::chrono::year_month_day date,const std::string& note) :
  amount_(amount), date_(date), type_(note){};
  unsigned long amount() const noexcept { return amount_; }
  std::chrono::year_month_day date() const noexcept { return date_; }
  const std::string& note() const noexcept { return type_; }
  void set_note(const std::string& note) {
    type_ = note;
  };
};
class Taxpayer {
public:
  virtual ~Taxpayer() = default;
  virtual TaxpayerType getType() const = 0;
  virtual const std::string &getFullName() const = 0;
  virtual const std::string &getWorkplace() const = 0;
  virtual const std::string &getPosition() const = 0;
  virtual unsigned long calcAnnualIncome() const = 0;
  virtual unsigned long int getContractNum() const = 0;
  virtual void addPayment(Payment p) = 0;
  virtual std::vector<Payment> getPayment() const = 0;
};
class DefaultWorker : public Taxpayer {
protected:
  std::string full_name;
  std::string work_place;
  std::string position;
  std::vector<Payment> payments;
  unsigned long int contractNum;
public:
  DefaultWorker(const std::string& fullName,
               const std::string& workplace,
               const std::string& position,
               const std::vector<Payment> &pays,
               const unsigned long con)
    : full_name(std::move(fullName)),
      work_place(std::move(workplace)),
      position(std::move(position)),
      payments(std::move(pays)),
      contractNum(con){};
  const std::string& getFullName() const override { return full_name; }
  const std::string& getWorkplace() const override { return work_place; }
  const std::string& getPosition() const override { return position; }
  void addPayment(Payment p) override { payments.push_back(std::move(p)); }
  std::vector<Payment> getPayment() const override { return payments; }
  unsigned long calcAnnualIncome() const override{
    unsigned long sum = 0;
    for (const auto& p : payments) {
      sum += p.amount();
    }
    return sum;
  }
  unsigned long int getContractNum() const override { return contractNum ;}
};
class BudgetWorker final : public DefaultWorker {
public:
  BudgetWorker(const std::string& fullName,
               const std::string& workplace,
               const std::string& position,
               const std::vector<Payment> &pays)
                 : DefaultWorker(fullName, workplace, position, pays, 0){};

  TaxpayerType getType() const override { return TaxpayerType::Budget; }
};
class ContractWorker final : public DefaultWorker {
public:
  ContractWorker(const std::string& fullName,
               const std::string& workplace,
               const std::string& position,
               const unsigned long contract_num,
               const std::vector<Payment> &pays)
                  : DefaultWorker(fullName, workplace, position,pays, contract_num){};
  TaxpayerType getType() const override { return TaxpayerType::Contract; }
};
#endif