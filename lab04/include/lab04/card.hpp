#pragma once

#include <iostream>

#include "lab04/bank_product.hpp"

namespace lab04 {

class Card final : public BankProduct {
    double spending_ = 0.0;
    double rate_ = 0.0;

public:
    Card();
    Card(double spending, double rate);

    double metric() const override;
    bool hasCashback() const;
    BankProduct* Clone() const override;
    void PrintFields(std::ostream& os) const override;
    void Read(std::istream& is) override;
};

}  // namespace lab04
