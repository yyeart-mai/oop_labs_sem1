#include "lab04/bank_product.hpp"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>

namespace lab04 {

BankProduct::operator double() const {
    return metric();
}

bool operator==(const BankProduct& lhs, const BankProduct& rhs) {
    const double kEps = 1e-6;
    return std::abs(lhs.metric() - rhs.metric()) <= kEps;
}

void BankProduct::Print(std::ostream& os) const {
    const auto old_flags = os.flags();
    const auto old_precision = os.precision();

    os << std::defaultfloat << std::setprecision(std::numeric_limits<double>::max_digits10);
    PrintFields(os);

    os.flags(old_flags);
    os.precision(old_precision);
}

std::ostream& operator<<(std::ostream& os, const BankProduct& product) {
    product.Print(os);
    return os;
}

std::istream& operator>>(std::istream& is, BankProduct& product) {
    product.Read(is);
    return is;
}

}  // namespace lab04
