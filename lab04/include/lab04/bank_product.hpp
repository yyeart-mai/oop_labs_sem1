#pragma once

#include <iostream>

namespace lab04 {

class BankProduct {
public:
    virtual ~BankProduct() = default;

    virtual double metric() const = 0;
    explicit operator double() const;

    friend bool operator==(const BankProduct& lhs, const BankProduct& rhs);

    virtual BankProduct* Clone() const = 0;

    virtual void PrintFields(std::ostream& os) const = 0;
    virtual void Print(std::ostream& os) const final;
    friend std::ostream& operator<<(std::ostream& os, const BankProduct& product);

    virtual void Read(std::istream& is) = 0;
    friend std::istream& operator>>(std::istream& is, BankProduct& product);
};

}  // namespace lab04
