#pragma once

#include <chrono>
#include <cstddef>
#include <memory>
#include <optional>
#include <utility>
#include <vector>

namespace lab06 {

class IReadStorage;
class Loan;
class Book;
class BookCriterion;

class LibraryQueries {
    const IReadStorage& storage_;

public:
    explicit LibraryQueries(const IReadStorage& storage);

    std::vector<const Loan*> GetReaderLoans(int reader_id) const;
    std::vector<const Book*> FindBooks(const std::vector<std::unique_ptr<BookCriterion>>& criteria) const;
    std::size_t CountOverdueLoans(std::chrono::sys_days today) const;
    std::optional<double> AverageLoanDuration() const;
    std::vector<std::pair<int, std::size_t>> TopReaders(std::size_t n) const;
};

}  // namespace lab06
