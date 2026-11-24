#include "lab04/input_utils.hpp"

#include <istream>

namespace lab04 {

bool ReadLabel(std::istream& is, std::string_view label) {
    is >> std::ws;
    for (char expected : label) {
        char actual{};
        if (!is.get(actual) || actual != expected) {
            is.setstate(std::ios::failbit);
            return false;
        }
    }
    return true;
}

}  // namespace lab04
