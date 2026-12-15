#pragma once

#include <iostream>

#include "lab04/bank_product.hpp"

namespace lab04 {

class Deposit final : public BankProduct {
    double sum_ = 0.0;
    double rate_ = 0.0;
    int years_ = 1;
    bool cumulative_ = false;

public:
    Deposit();
    Deposit(double sum, double rate, int years, bool cumulative);

    double metric() const override;
    bool isCumulative() const;
    BankProduct* Clone() const override;
    void PrintFields(std::ostream& os) const override;
    void Read(std::istream& is) override;
};

}  // namespace lab04
