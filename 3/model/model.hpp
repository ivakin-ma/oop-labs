#ifndef TAX_SERVICE_MODEL_HPP
#define TAX_SERVICE_MODEL_HPP
#include <string>
#include <chrono>
enum class TaxpayerType {Contract, Budget};
class Taxpayer {
public:
  virtual ~Taxpayer() = default;
  virtual unsigned long int getTaxId() const = 0;
  virtual TaxpayerType getType() const = 0;
  virtual const std::string &getFullName() const = 0;
  virtual const std::string &getWorkplace() const = 0;
  virtual const std::string &getPosition() const = 0;
  virtual double calcAnnualIncome() const = 0;
  virtual void printInfo() const = 0;
};
class Payment {
  double amount_;
  std::chrono::year_month_day date_;
  std::string type_;
public:
  Payment(double amount, std::chrono::year_month_day date, std::string note) = default;
  double amount() const noexcept { return amount_; }
  std::chrono::year_month_day date() const noexcept { return date_; }
  const std::string& note() const noexcept { return type_; }
  void set_note(const std::string& note);
};
class TaxRecord {
  long int tax_id;
  Taxpayer &taxpayer_;
  long int contract_num;
public:
  TaxRecord(long int tax_id, Taxpayer &taxpayer, long int contract_num);
};
class BudgetWorker : public Taxpayer {
public:
  BudgetWorker(unsigned long taxId,
               std::string fullName,
               std::string workplace,
               std::string position)
    : taxId_(taxId),
      fullName_(std::move(fullName)),
      workplace_(std::move(workplace)),
      position_(std::move(position))
  {
    if (taxId_ == 0) throw std::invalid_argument("taxId must be > 0");
  }
  unsigned long getTaxId() const override { return taxId_; }
  TaxpayerType getType() const override { return TaxpayerType::Budget; }
  const std::string& getFullName() const override { return fullName_; }
  const std::string& getWorkplace() const override { return workplace_; }
  const std::string& getPosition() const override { return position_; }
  void addPayment(Payment p) { payments_.push_back(std::move(p)); }
  double calcAnnualIncome() const override;
  void printInfo() const override;
private:
  unsigned int taxId_;
  std::string fullName_, workplace_, position_;
  std::vector<Payment> payments_;
};
class ContractWorker : public Taxpayer {
public:
  ContractWorker(unsigned long taxId,
               std::string fullName,
               std::string workplace,
               std::string position, unsigned long int contractNum)
    : taxId_(taxId),
      fullName_(std::move(fullName)),
      workplace_(std::move(workplace)),
      position_(std::move(position)),
      contractNum(contractNum)
  {
    if (taxId_ == 0) throw std::invalid_argument("taxId must be > 0");
  }
  unsigned long getTaxId() const override { return taxId_; }
  TaxpayerType getType() const override { return TaxpayerType::Budget; }
  const std::string& getFullName() const override { return fullName_; }
  const std::string& getWorkplace() const override { return workplace_; }
  const std::string& getPosition() const override { return position_; }
  void addPayment(Payment p) { payments_.push_back(std::move(p)); }
  double calcAnnualIncome() const override;
  void printInfo() const override;
  unsigned long int getContractNum() const;
private:
  unsigned int taxId_;
  std::string fullName_, workplace_, position_;
  std::vector<Payment> payments_;
  unsigned long int contractNum;
};
#endif