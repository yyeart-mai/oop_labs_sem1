#include "lab04/card.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>

#include "lab04/input_utils.hpp"

namespace lab04 {

Card::Card() = default;

Card::Card(double spending, double rate) : spending_(spending), rate_(rate) {
    if (!std::isfinite(spending_) || spending_ < 0) {
        throw std::invalid_argument("spending must be finite and non-negative");
    }
    if (!std::isfinite(rate_) || rate_ < 0) {
        throw std::invalid_argument("rate must be finite and non-negative");
    }
}

double Card::metric() const {
    return spending_ * rate_;
}

bool Card::hasCashback() const {
    return rate_ > 0;
}

BankProduct* Card::Clone() const {
    return new Card(*this);
}

void Card::PrintFields(std::ostream& os) const {
    os << "Card: spending=" << spending_ << " rate=" << rate_ << " metric=" << metric();
}

void Card::Read(std::istream& is) {
    double spending{};
    double rate{};
    double printed_metric{};

    if (!ReadLabel(is, "Card:") || !ReadLabel(is, "spending=") || !(is >> spending) || !ReadLabel(is, "rate=") ||
        !(is >> rate) || !ReadLabel(is, "metric=") || !(is >> printed_metric))
    {
        return;
    }

    try {
        Card candidate(spending, rate);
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
