#include "./view/view.hpp"
#include "repository/repository.hpp"
#include "service/service.hpp"
#include <iostream>
#include <chrono>
int main() {
    InMemoryTaxTableRepository rep;
    TaxServiceImpl ser(rep);
    TaxPresenterImpl pres(ser, rep);
    ConsoleTaxDialogView view(pres);
    int sp = 0;
    while (true) {
        std::cout << "\n=================== МЕНЮ ===================\n";
        std::cout << "1 - Добавить запись.\n";
        std::cout << "2 - Удалить запись.\n";
        std::cout << "3 - Найти запись (ИНН + контракт).\n";
        std::cout << "4 - Исправить запись.\n";
        std::cout << "5 - Найти тип работника по ИНН.\n";
        std::cout << "6 - Добавить выплаты.\n";
        std::cout << "7 - Вывод таблицы.\n";
        std::cout << "8 - Вывод максимального налогоплательщика.\n";
        std::cout << "0 - Выход.\n";
        std::cout << "Выбор: ";
        std::cin >> sp;
        switch (sp) {
            case 1:
                view.requestNewRecord();
                break;
            case 2:
                view.requestDeleteKey();
                break;

            case 3:
                view.requestSearchKey();
                break;

            case 4:
                view.requestCorrection();
                break;

            case 5:
                view.requestFindTypesByInn();
                break;

            case 6:
                view.requestNewPayments();
                break;
            case 7:
                view.showTable();
                break;
            case 8:
                view.requestCategoryForMaxTax();
                break;
            case 0:
                std::cout << "Выход из программы.\n";
                return 0;

            default:
                std::cout << "Неверный пункт меню.\n";
                break;
        }
    }
}
