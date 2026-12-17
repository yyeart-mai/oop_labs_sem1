#include "lab06/input.hpp"

#include <algorithm>
#include <cctype>
#include <charconv>
#include <chrono>
#include <istream>
#include <optional>
#include <ostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>

#include "lab06/date.hpp"

namespace lab06 {

std::optional<std::string> ReadLine(std::istream& input, std::ostream& output, std::string_view prompt) {
    std::string line;
    while (input.good()) {
        output << prompt << std::flush;
        if (!std::getline(input, line)) {
            break;
        }
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (std::any_of(
                line.begin(),
                line.end(),
                [](unsigned char ch) {
                    return !std::isspace(ch);
                }
            ))
        {
            return line;
        }
        output << "Введите непустую строку.\n";
    }
    return std::nullopt;
}

std::optional<int> ReadNumber(
    std::istream& input,
    std::ostream& output,
    std::string_view prompt,
    int minimum,
    int maximum
) {
    while (const auto text = ReadLine(input, output, prompt)) {
        int value{};
        const auto end = text->data() + text->size();
        const auto [ptr, error] = std::from_chars(text->data(), end, value);
        if (error == std::errc{} && ptr == end && value >= minimum && value <= maximum) {
            return value;
        }
        output << "Введите целое число от " << minimum << " до " << maximum << ".\n";
    }
    return std::nullopt;
}

std::optional<std::chrono::sys_days> ReadDate(std::istream& input, std::ostream& output, std::string_view prompt) {
    while (const auto text = ReadLine(input, output, prompt)) {
        try {
            return ParseDate(*text);
        } catch (const std::invalid_argument&) {
            output << "Неверная дата. Пример: 2026-12-17.\n";
        }
    }
    return std::nullopt;
}

}  // namespace lab06
