#include <catch2/catch_test_macros.hpp>

#include "../service/service.hpp"
#include "../repository/repository.hpp"
#include "../entity/entity.hpp"

#include <chrono>
#include <memory>
#include <string>
#include <vector>
#include <cmath>

static Payment makePay(unsigned long amount) {
    // Если у тебя Payment хранит std::chrono::year_month_day:
    auto d = std::chrono::year{2024}/std::chrono::month{1}/std::chrono::day{1};
    return Payment(amount, d, "зарплата");
}

static TaxKey makeBudget(long inn, std::string name, std::vector<Payment> pays) {
    auto w = std::make_unique<BudgetWorker>(name, "work", "pos", pays);
    return TaxKey(std::move(w), inn);
}

static TaxKey makeContract(long inn, unsigned long con, std::string name, std::vector<Payment> pays) {
    auto w = std::make_unique<ContractWorker>(name, "work", "pos", con, pays);
    return TaxKey(std::move(w), inn);
}

TEST_CASE("registerNewRecord: duplicate record throws", "[service]") {
    InMemoryTaxTableRepository repo;
    TaxServiceImpl service(repo);

    service.registerNewRecord(makeBudget(111, "Ivan", {makePay(1000), makePay(2000)}));

    // дубликат: тот же ИНН и contractNum=0 (бюджетник)
    REQUIRE_THROWS_AS(service.registerNewRecord(makeBudget(111, "Ivan2", {makePay(1)})), std::logic_error);

    REQUIRE(repo.getAll().size() == 1);
}

TEST_CASE("calcTaxByKey: not found throws", "[service]") {
    InMemoryTaxTableRepository repo;
    TaxServiceImpl service(repo);

    auto key = makeBudget(999, "X", {});
    REQUIRE_THROWS_AS(service.calcTaxByKey(key), std::logic_error);
}

TEST_CASE("calcTaxByKey: correct rounding with lround", "[service]") {
    InMemoryTaxTableRepository repo;
    TaxServiceImpl service(repo);

    // income = 10 => 10*0.13=1.3 => lround=1
    service.registerNewRecord(makeBudget(1, "A", {makePay(10)}));
    REQUIRE(service.calcTaxByKey(makeBudget(1, "A", {})) == 1UL);

    // income = 12 => 1.56 => lround=2
    service.registerNewRecord(makeBudget(2, "B", {makePay(12)}));
    REQUIRE(service.calcTaxByKey(makeBudget(2, "B", {})) == 2UL);

    // income = 100 => 13
    service.registerNewRecord(makeBudget(3, "C", {makePay(100)}));
    REQUIRE(service.calcTaxByKey(makeBudget(3, "C", {})) == 13UL);
}

TEST_CASE("correctRecord: not found throws", "[service]") {
    InMemoryTaxTableRepository repo;
    TaxServiceImpl service(repo);

    REQUIRE_THROWS_AS(service.correctRecord(makeBudget(123, "New", {makePay(100)})), std::logic_error);
}

TEST_CASE("correctRecord: replaces record data", "[service]") {
    InMemoryTaxTableRepository repo;
    TaxServiceImpl service(repo);

    service.registerNewRecord(makeBudget(10, "Old", {makePay(100)}));

    // меняем выплаты: было 100, станет 200
    service.correctRecord(makeBudget(10, "Old", {makePay(200)}));

    auto tax = service.calcTaxByKey(makeBudget(10, "Any", {}));
    auto expected = static_cast<unsigned long>(std::lround(200.0L * 0.13L));
    REQUIRE(tax == expected);
}

TEST_CASE("findMaxTaxpayer: returns nullptr when no taxpayers of category", "[service]") {
    InMemoryTaxTableRepository repo;
    TaxServiceImpl service(repo);

    service.registerNewRecord(makeBudget(1, "A", {makePay(100)}));

    REQUIRE(service.findMaxTaxpayer(TaxpayerType::Contract) == nullptr);
}

TEST_CASE("findMaxTaxpayer: finds max inside category", "[service]") {
    InMemoryTaxTableRepository repo;
    TaxServiceImpl service(repo);

    // Контрактники
    service.registerNewRecord(makeContract(1, 10, "C1", {makePay(100)})); // tax ~ 13
    service.registerNewRecord(makeContract(2, 20, "C2", {makePay(300)})); // tax ~ 39
    // Бюджетник (другая категория)
    service.registerNewRecord(makeBudget(3, "B1", {makePay(1000)}));

    const TaxKey* best = service.findMaxTaxpayer(TaxpayerType::Contract);
    REQUIRE(best != nullptr);
    REQUIRE(best->getInn() == 2);
    REQUIRE(best->getTaxpayer()->getContractNum() == 20);
}
