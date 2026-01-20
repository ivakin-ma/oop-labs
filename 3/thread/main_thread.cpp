#include <chrono>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <random>
#include <string>
#include <thread>
#include <vector>
#include "../repository/repository.hpp"
#include "../entity/entity.hpp"
#include "../service/service.hpp"
#include "../presenter/presenter.hpp"
static std::string randomFullName(std::mt19937_64& rng) {
    static const std::vector<std::string> first = {"Ivan","Petr","Alexey","Nikita","Olga","Anna","Maria","Dmitry"};
    static const std::vector<std::string> last  = {"Ivanov","Petrov","Sidorov","Smirnov","Kuznetsov","Popov"};
    std::uniform_int_distribution<size_t> df(0, first.size()-1);
    std::uniform_int_distribution<size_t> dl(0, last.size()-1);
    return first[df(rng)] + " " + last[dl(rng)];
}
static std::string randomWorkplace(std::mt19937_64& rng) {
    static const std::vector<std::string> places = {"Factory","IT Company","Bank","Hospital","University","School"};
    std::uniform_int_distribution<size_t> d(0, places.size()-1);
    return places[d(rng)];
}
static std::string randomPosition(std::mt19937_64& rng) {
    static const std::vector<std::string> positions = {"Engineer","Developer","Manager","Analyst","Teacher","Doctor"};
    std::uniform_int_distribution<size_t> d(0, positions.size()-1);
    return positions[d(rng)];
}
static std::chrono::year_month_day randomDate(std::mt19937_64& rng) {
    std::uniform_int_distribution<int> year(2020, 2025);
    std::uniform_int_distribution<unsigned> month(1, 12);
    std::uniform_int_distribution<unsigned> day(1, 28);
    return std::chrono::year{year(rng)} / std::chrono::month{month(rng)} / std::chrono::day{day(rng)};
}
static Payment randomPayment(std::mt19937_64& rng) {
    static const std::vector<std::string> notes = {"salary","bonus","award","fee","royalty"};
    std::uniform_int_distribution<size_t> dn(0, notes.size()-1);
    std::uniform_int_distribution<unsigned long> amount(10'000, 500'000);

    return Payment{
        amount(rng),
        randomDate(rng),
        notes[dn(rng)]
    };
}
static std::vector<Payment> randomPayments(std::mt19937_64& rng,
                                           std::size_t minCount,
                                           std::size_t maxCount) {
    std::uniform_int_distribution<std::size_t> cnt(minCount, maxCount);
    const std::size_t n = cnt(rng);

    std::vector<Payment> v;
    v.reserve(n);
    for (std::size_t i = 0; i < n; ++i) v.push_back(randomPayment(rng));
    return v;
}
int main() {
    for (std::size_t N = 5000000;N<=10000000;N+=1000000) {
        constexpr std::size_t minPays = 8;      // выплат/чел
        constexpr std::size_t maxPays = 20;
        std::mt19937_64 rng(123);
        InMemoryTaxTableRepository repo;
        TaxServiceImpl ser(repo);
        TaxPresenterImpl pres(ser, repo);
        std::uniform_int_distribution<int> kind(0, 1);
        std::uniform_int_distribution<unsigned long> contractNo(1, 1'000'000);
        std::cout << "Generating " << N << " records...\n";
        for (std::size_t i = 0; i < N; ++i) {
            auto pays = randomPayments(rng, minPays, maxPays);
            const std::string name = randomFullName(rng);
            const std::string work = randomWorkplace(rng);
            const std::string pos  = randomPosition(rng);
            if (kind(rng) == 0) {
                std::unique_ptr<Taxpayer> ptr = std::make_unique<BudgetWorker>(name, work, pos, pays);
                ser.registerNewRecord(TaxKey(std::move(ptr), i));
            } else {
                // 3) Вызов конструктора из entity (ContractWorker)
                std::unique_ptr<Taxpayer> ptr = std::make_unique<ContractWorker>(name, work, pos, contractNo(rng), pays);
                ser.registerNewRecord(TaxKey(std::move(ptr), i));
            }
        }
        using clock = std::chrono::high_resolution_clock;
        long best = std::numeric_limits<long long>::max();
        auto repeats = 5;
        for (int i = 0; i < repeats; ++i) {
            const auto start = clock::now();
            auto a = ser.findMaxTaxpayer(TaxpayerType::Budget);
            const auto end = clock::now();
            const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
            best = std::min(best, ms);
        }
        std::cout <<"best: " << best << " ms\n";
        best = std::numeric_limits<long long>::max();
        repeats = 5;
        for (int i = 0; i < repeats; ++i) {
            const auto start = clock::now();
            auto a = ser.findMaxTaxpayerMt(TaxpayerType::Budget);
            const auto end = clock::now();
            const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
            best = std::min(best, ms);
        }
        std::cout << "best: " << best << " ms\n";
    }
    return 0;
}
