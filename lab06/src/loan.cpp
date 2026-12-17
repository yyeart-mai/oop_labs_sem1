#include "lab06/loan.hpp"

#include <chrono>
#include <stdexcept>

namespace lab06 {

namespace {

constexpr std::chrono::days kIssuePeriod{14};

}

Loan::Loan(int book_id, int reader_id, std::chrono::sys_days issued_date)
    : book_id_(book_id), reader_id_(reader_id), issued_date_(issued_date) {
    if (book_id_ <= 0) {
        throw std::invalid_argument("book_id must be positive");
    }
    if (reader_id_ <= 0) {
        throw std::invalid_argument("reader_id must be positive");
    }
}

Loan::~Loan() = default;

int Loan::book_id() const {
    return book_id_;
}

int Loan::reader_id() const {
    return reader_id_;
}

std::chrono::sys_days Loan::issued_date() const {
    return issued_date_;
}

HomeLoan::HomeLoan(int book_id, int reader_id, std::chrono::sys_days issued_date)
    : Loan(book_id, reader_id, issued_date) {}

std::chrono::sys_days HomeLoan::DueDate() const {
    return issued_date() + kIssuePeriod;
}

ReadingRoomLoan::ReadingRoomLoan(int book_id, int reader_id, std::chrono::sys_days issued_date)
    : Loan(book_id, reader_id, issued_date) {}

std::chrono::sys_days ReadingRoomLoan::DueDate() const {
    return issued_date();
}

}  // namespace lab06
