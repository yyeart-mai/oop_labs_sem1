#include <cstddef>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "lab04/bank_product.hpp"
#include "lab04/card.hpp"
#include "lab04/credit.hpp"
#include "lab04/deposit.hpp"
#include "lab04/product_collection.hpp"

namespace {

bool IsValidFlag(int flag) {
    if (flag == 0 || flag == 1) {
        return true;
    }
    std::cerr << "Флаг должен быть 0 или 1.\n";
    return false;
}

}  // namespace

int main() {
    lab04::ProductCollection collection;
    std::cout
        << "Команды:\n"
        << "1 расходы ставка                  Добавить карту\n"
        << "2                                 Показать суммарный годовой эффект\n"
        << "3 сумма ставка годы капитализация Добавить вклад (флаг 0/1)\n"
        << "4 сумма ставка годы аннуитет      Добавить кредит (флаг 0/1)\n"
        << "5                                 Показать продукты и их индексы\n"
        << "6 индекс                          Удалить продукт\n"
        << "7 индекс                          Показать свойство продукта\n"
        << "0                                 Выйти\n";

    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream input(line);
        input >> std::ws;
        if (input.eof()) {
            continue;
        }
        int cmd{};
        if (!(input >> cmd)) {
            std::cerr << "Введите номер команды от 0 до 7\n";
            continue;
        }
        switch (cmd) {
            case 1: {
                double spending{};
                double rate{};
                if (!(input >> spending >> rate)) {
                    break;
                }
                try {
                    lab04::Card card(spending, rate);
                    collection.Add(card);
                } catch (const std::invalid_argument& err) {
                    std::cerr << err.what() << '\n';
                }
                break;
            }

            case 2:
                std::cout << collection.TotalMetric() << '\n';
                break;

            case 3: {
                double sum{};
                double rate{};
                int years{};
                int cumulative{};
                if (!(input >> sum >> rate >> years >> cumulative) || !IsValidFlag(cumulative)) {
                    break;
                }
                try {
                    lab04::Deposit deposit(sum, rate, years, static_cast<bool>(cumulative));
                    collection.Add(deposit);
                } catch (const std::invalid_argument& err) {
                    std::cerr << err.what() << '\n';
                }
                break;
            }

            case 4: {
                double sum{};
                double rate{};
                int years{};
                int annuity{};
                if (!(input >> sum >> rate >> years >> annuity) || !IsValidFlag(annuity)) {
                    break;
                }
                try {
                    lab04::Credit credit(sum, rate, years, static_cast<bool>(annuity));
                    collection.Add(credit);
                } catch (const std::invalid_argument& err) {
                    std::cerr << err.what() << '\n';
                }
                break;
            }

            case 5:
                for (std::size_t i = 0; i < collection.size(); ++i) {
                    std::cout << i << ' ' << collection.At(i) << '\n';
                }
                break;

            case 6: {
                std::size_t index{};
                if (!(input >> index)) {
                    break;
                }
                try {
                    collection.RemoveAt(index);
                } catch (const std::out_of_range& err) {
                    std::cerr << err.what() << '\n';
                }
                break;
            }

            case 7: {
                std::size_t index{};
                if (!(input >> index)) {
                    break;
                }
                try {
                    const lab04::BankProduct& product = collection.At(index);
                    if (const auto* card = dynamic_cast<const lab04::Card*>(&product)) {
                        std::cout << "hasCashback=" << static_cast<int>(card->hasCashback()) << '\n';
                    } else if (const auto* deposit = dynamic_cast<const lab04::Deposit*>(&product)) {
                        std::cout << "isCumulative=" << static_cast<int>(deposit->isCumulative()) << '\n';
                    } else if (const auto* credit = dynamic_cast<const lab04::Credit*>(&product)) {
                        std::cout << "isAnnuity=" << static_cast<int>(credit->isAnnuity()) << '\n';
                    }
                } catch (const std::out_of_range& err) {
                    std::cerr << err.what() << '\n';
                }
                break;
            }

            case 0:
                return 0;
            default:
                std::cerr << "Неизвестная команда. Введите номер от 0 до 7\n";
                break;
        }
        if (input.fail()) {
            std::cerr << "Ошибка в аргументах команды\n";
        }
    }

    return 0;
}
