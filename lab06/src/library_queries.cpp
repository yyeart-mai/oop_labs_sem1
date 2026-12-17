#include "lab06/library_queries.hpp"

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <iterator>
#include <map>
#include <memory>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

#include "lab06/book_criterion.hpp"
#include "lab06/entities.hpp"
#include "lab06/loan.hpp"
#include "lab06/storage.hpp"

namespace lab06 {

LibraryQueries::LibraryQueries(const IReadStorage& storage) : storage_(storage) {}

std::vector<const Loan*> LibraryQueries::GetReaderLoans(int reader_id) const {
    if (storage_.FindReader(reader_id) == nullptr) {
        throw std::out_of_range("storage does not contain reader with such id");
    }

    const auto loans = storage_.GetLoans();
    std::vector<const Loan*> result;

    std::copy_if(loans.begin(), loans.end(), std::back_inserter(result), [reader_id](const Loan* loan) {
        return loan->reader_id() == reader_id;
    });

    return result;
}

std::vector<const Book*> LibraryQueries::FindBooks(const std::vector<std::unique_ptr<BookCriterion>>& criteria) const {
    if (std::any_of(
            criteria.begin(),
            criteria.end(),
            [](const auto& criterion) {
                return criterion == nullptr;
            }
        ))
    {
        throw std::invalid_argument("criterion cannot be a nullptr");
    }

    const auto books = storage_.GetBooks();
    std::vector<const Book*> result;

    std::copy_if(books.begin(), books.end(), std::back_inserter(result), [&criteria](const Book* book) {
        return std::all_of(criteria.begin(), criteria.end(), [book](const auto& criterion) {
            return criterion->Matches(*book);
        });
    });

    return result;
}

std::size_t LibraryQueries::CountOverdueLoans(std::chrono::sys_days today) const {
    const auto loans = storage_.GetLoans();
    const auto result = std::count_if(loans.begin(), loans.end(), [today](const auto& loan) {
        return today > loan->DueDate();
    });

    return static_cast<std::size_t>(result);
}

std::optional<double> LibraryQueries::AverageLoanDuration() const {
    const auto loans = storage_.GetLoans();
    if (loans.empty()) {
        return std::nullopt;
    }

    const double sum = std::accumulate(loans.begin(), loans.end(), 0.0, [](double acc, const auto& loan) {
        const auto duration = loan->DueDate() - loan->issued_date();
        return acc + static_cast<double>(duration.count());
    });

    return sum / static_cast<double>(loans.size());
}

std::vector<std::pair<int, std::size_t>> LibraryQueries::TopReaders(std::size_t n) const {
    if (n == 0) {
        return {};
    }

    const auto loans = storage_.GetLoans();

    std::map<int, std::size_t> freq;
    for (const auto& loan : loans) {
        ++freq[loan->reader_id()];
    }

    std::vector<std::pair<int, std::size_t>> items(freq.begin(), freq.end());

    std::sort(items.begin(), items.end(), [](const auto& a, const auto& b) {
        if (a.second != b.second) {
            return a.second > b.second;
        }
        return a.first < b.first;
    });

    if (items.size() > n) {
        items.resize(n);
    }

    return items;
}

}  // namespace lab06
