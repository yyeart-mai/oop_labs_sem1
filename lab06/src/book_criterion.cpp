#include "lab06/book_criterion.hpp"

#include <stdexcept>
#include <string>
#include <utility>

#include "lab06/entities.hpp"

namespace lab06 {

AuthorCriterion::AuthorCriterion(std::string author) : author_(std::move(author)) {
    if (author_.empty()) {
        throw std::invalid_argument("author cannot be empty");
    }
}

bool AuthorCriterion::Matches(const Book& book) const {
    return author_ == book.author();
}

YearCriterion::YearCriterion(int year) : year_(year) {
    if (year_ <= 0) {
        throw std::invalid_argument("year must be positive");
    }
}

bool YearCriterion::Matches(const Book& book) const {
    return book.year() == year_;
}

}  // namespace lab06
