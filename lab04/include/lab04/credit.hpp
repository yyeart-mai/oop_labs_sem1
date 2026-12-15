#pragma once

#include <iostream>

#include "lab04/bank_product.hpp"

namespace lab04 {

class Credit final : public BankProduct {
    double sum_ = 0.0;
    double rate_ = 0.0;
    int years_ = 1;
    bool annuity_ = false;

public:
    Credit();
    Credit(double sum, double rate, int years, bool annuity);

    double metric() const override;
    bool isAnnuity() const;
    BankProduct* Clone() const override;
    void PrintFields(std::ostream& os) const override;
    void Read(std::istream& is) override;
};

}  // namespace lab04
