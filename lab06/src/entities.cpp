#include "lab06/entities.hpp"

#include <stdexcept>
#include <string>
#include <utility>

namespace lab06 {

Book::Book(int id, std::string title, std::string author, int year)
    : id_(id), title_(std::move(title)), author_(std::move(author)), year_(year) {
    if (id_ <= 0) {
        throw std::invalid_argument("id must be positive");
    }
    if (title_.empty()) {
        throw std::invalid_argument("title must not be empty");
    }
    if (author_.empty()) {
        throw std::invalid_argument("author must not be empty");
    }
    if (year_ <= 0) {
        throw std::invalid_argument("year must be positive");
    }
}

int Book::id() const {
    return id_;
}

const std::string& Book::title() const {
    return title_;
}

const std::string& Book::author() const {
    return author_;
}

int Book::year() const {
    return year_;
}

Reader::Reader(int id, std::string full_name) : id_(id), full_name_(std::move(full_name)) {
    if (id_ <= 0) {
        throw std::invalid_argument("id must be positive");
    }
    if (full_name_.empty()) {
        throw std::invalid_argument("full_name must not be empty");
    }
}

int Reader::id() const {
    return id_;
}

const std::string& Reader::full_name() const {
    return full_name_;
}

}  // namespace lab06
