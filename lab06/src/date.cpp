#include "lab06/date.hpp"

#include <charconv>
#include <chrono>
#include <format>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>

namespace {

unsigned int ParseNumber(std::string_view text) {
    unsigned int value{};
    const auto end = text.data() + text.size();
    const auto result = std::from_chars(text.data(), end, value);

    if (result.ec != std::errc{} || result.ptr != end) {
        throw std::invalid_argument("invalid date component");
    }

    return value;
}

}  // namespace

namespace lab06 {

std::chrono::sys_days ParseDate(const std::string& text) {
    if (text.size() != 10 || text[4] != '-' || text[7] != '-') {
        throw std::invalid_argument("incorrect date format");
    }
    const std::string_view view{text};

    const unsigned int year = ParseNumber(view.substr(0, 4));
    const unsigned int month = ParseNumber(view.substr(5, 2));
    const unsigned int day = ParseNumber(view.substr(8, 2));

    if (year < 1 || year > 9999) {
        throw std::invalid_argument("year must be between 1 and 9999");
    }

    const std::chrono::year_month_day
        date{std::chrono::year{static_cast<int>(year)}, std::chrono::month{month}, std::chrono::day{day}};

    if (!date.ok()) {
        throw std::invalid_argument("invalid date");
    }

    return std::chrono::sys_days{date};
}

std::string FormatDate(std::chrono::sys_days date) {
    return std::format("{:%F}", date);
}

}  // namespace lab06
