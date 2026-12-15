#include "lab04/credit.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

namespace lab04 {

Credit::Credit() = default;

Credit::Credit(double sum, double rate, int years, bool annuity)
    : sum_(sum), rate_(rate), years_(years), annuity_(annuity) {
    if (!std::isfinite(sum_) || sum_ < 0) {
        throw std::invalid_argument("sum must be finite and non-negative");
    }
    if (!std::isfinite(rate_) || rate_ < 0) {
        throw std::invalid_argument("rate must be finite and non-negative");
    }
    if (years <= 0) {
        throw std::invalid_argument("years must be positive");
    }
    if (annuity_ && rate_ == 0.0) {
        throw std::invalid_argument("zero rate is not permitted for an annuity credit");
    }
}

double Credit::metric() const {
    if (annuity_) {
        const double r = rate_ / 1200.0;
        const double n = 12.0 * years_;
        return 12.0 * sum_ * r / (1.0 - std::pow(1.0 + r, -n));
    }

    return sum_ * rate_;
}

bool Credit::isAnnuity() const {
    return annuity_;
}

BankProduct* Credit::Clone() const {
    return new Credit(*this);
}

void Credit::PrintFields(std::ostream& os) const {
    os << "Credit: sum=" << sum_ << " rate=" << rate_ << " years=" << years_
       << " annuity=" << static_cast<int>(annuity_) << " metric=" << metric();
}

void Credit::Read(std::istream& is) {
    double sum{};
    double rate{};
    int years{};
    int annuity{};
    double printed_metric{};

    std::string label;
    if (!std::getline(is >> std::ws, label, ':') || label != "Credit" || !std::getline(is >> std::ws, label, '=') ||
        label != "sum" || !(is >> sum) || !std::getline(is >> std::ws, label, '=') || label != "rate" ||
        !(is >> rate) || !std::getline(is >> std::ws, label, '=') || label != "years" || !(is >> years) ||
        !std::getline(is >> std::ws, label, '=') || label != "annuity" || !(is >> annuity) ||
        !std::getline(is >> std::ws, label, '=') || label != "metric" || !(is >> printed_metric))
    {
        is.setstate(std::ios::failbit);
        return;
    }

    if (annuity != 0 && annuity != 1) {
        is.setstate(std::ios::failbit);
        return;
    }

    try {
        Credit candidate(sum, rate, years, annuity);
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
