#include "lab06/registries.hpp"

#include <charconv>
#include <chrono>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>

#include "lab06/book_criterion.hpp"
#include "lab06/loan.hpp"

namespace lab06 {

namespace {

int ParseYear(std::string_view year) {
    int value{};
    const auto end = year.data() + year.size();
    const auto result = std::from_chars(year.data(), end, value);
    if (result.ec != std::errc{} || result.ptr != end) {
        throw std::invalid_argument("invalid year format");
    }

    return value;
}

}  // namespace

LoanRegistry CreateLoanRegistry() {
    LoanRegistry registry;

    registry.Register("На дом", [](int book_id, int reader_id, std::chrono::sys_days date) {
        return std::make_unique<HomeLoan>(book_id, reader_id, date);
    });

    registry.Register("В читальный зал", [](int book_id, int reader_id, std::chrono::sys_days issued_date) {
        return std::make_unique<ReadingRoomLoan>(book_id, reader_id, issued_date);
    });

    return registry;
}

CriterionRegistry CreateCriterionRegistry() {
    CriterionRegistry registry;

    registry.Register("Автор", [](const std::string& author) {
        return std::make_unique<AuthorCriterion>(author);
    });

    registry.Register("Год издания", [](const std::string& year) {
        return std::make_unique<YearCriterion>(ParseYear(year));
    });

    return registry;
}

}  // namespace lab06
