#include "lab04/deposit.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>

#include "lab04/input_utils.hpp"

namespace lab04 {

Deposit::Deposit() = default;

Deposit::Deposit(double sum, double rate, int years, bool cumulative)
    : sum_(sum), rate_(rate), years_(years), cumulative_(cumulative) {
    if (!std::isfinite(sum_) || sum_ < 0) {
        throw std::invalid_argument("sum must be finite and non-negative");
    }
    if (!std::isfinite(rate_) || rate_ < 0) {
        throw std::invalid_argument("rate must be finite and non-negative");
    }
    if (years_ <= 0) {
        throw std::invalid_argument("years must be positive");
    }
}

double Deposit::metric() const {
    if (cumulative_) {
        return sum_ * (std::pow(1.0 + rate_, years_) - 1.0) / years_;
    }

    return sum_ * rate_;
}

bool Deposit::isCumulative() const {
    return cumulative_;
}

BankProduct* Deposit::Clone() const {
    return new Deposit(*this);
}

void Deposit::PrintFields(std::ostream& os) const {
    os << "Deposit: sum=" << sum_ << " rate=" << rate_ << " years=" << years_
       << " cumulative=" << static_cast<int>(cumulative_) << " metric=" << metric();
}

void Deposit::Read(std::istream& is) {
    double sum{};
    double rate{};
    int years{};
    int cumulative{};
    double printed_metric{};

    if (!ReadLabel(is, "Deposit:") || !ReadLabel(is, "sum=") || !(is >> sum) || !ReadLabel(is, "rate=") ||
        !(is >> rate) || !ReadLabel(is, "years=") || !(is >> years) || !ReadLabel(is, "cumulative=") ||
        !(is >> cumulative) || !ReadLabel(is, "metric=") || !(is >> printed_metric))
    {
        return;
    }

    if (cumulative != 0 && cumulative != 1) {
        is.setstate(std::ios::failbit);
        return;
    }

    try {
        Deposit candidate(sum, rate, years, cumulative);
        const double kEps = 1e-6;
        if (!(std::abs(candidate.metric() - printed_metric) <= kEps)) {
            is.setstate(std::ios::failbit);
            return;
        }

        *this = candidate;
    } catch (const std::invalid_argument&) {
        is.setstate(std::ios::failbit);
    }
}

}  // namespace lab04
