#pragma once

#include <chrono>
#include <iosfwd>
#include <limits>
#include <optional>
#include <string>
#include <string_view>

namespace lab06 {

std::optional<std::string> ReadLine(std::istream& input, std::ostream& output, std::string_view prompt);
std::optional<int> ReadNumber(
    std::istream& input,
    std::ostream& output,
    std::string_view prompt,
    int minimum = 1,
    int maximum = std::numeric_limits<int>::max()
);
std::optional<std::chrono::sys_days> ReadDate(std::istream& input, std::ostream& output, std::string_view prompt);

}  // namespace lab06
