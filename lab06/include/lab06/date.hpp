#pragma once

#include <chrono>
#include <string>

namespace lab06 {

std::chrono::sys_days ParseDate(const std::string& text);
std::string FormatDate(std::chrono::sys_days date);

}  // namespace lab06
