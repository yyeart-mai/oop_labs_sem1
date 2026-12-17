#include "lab06/library_storage.hpp"

#include <algorithm>
#include <iterator>
#include <map>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

#include "lab06/entities.hpp"
#include "lab06/loan.hpp"

namespace lab06 {

const Book* LibraryStorage::FindBook(int id) const {
    const auto it = books_.find(id);
    if (it == books_.end()) {
        return nullptr;
    }

    return &it->second;
}

const Reader* LibraryStorage::FindReader(int id) const {
    const auto it = readers_.find(id);
    if (it == readers_.end()) {
        return nullptr;
    }

    return &it->second;
}

const Loan* LibraryStorage::FindLoan(int book_id) const {
    const auto it = loans_.find(book_id);
    if (it == loans_.end()) {
        return nullptr;
    }

    return it->second.get();
}

std::vector<const Book*> LibraryStorage::GetBooks() const {
    std::vector<const Book*> result;
    result.reserve(books_.size());

    std::transform(books_.begin(), books_.end(), std::back_inserter(result), [](const auto& pair) {
        return &pair.second;
    });

    return result;
}

std::vector<const Reader*> LibraryStorage::GetReaders() const {
    std::vector<const Reader*> result;
    result.reserve(readers_.size());

    std::transform(readers_.begin(), readers_.end(), std::back_inserter(result), [](const auto& pair) {
        return &pair.second;
    });

    return result;
}

std::vector<const Loan*> LibraryStorage::GetLoans() const {
    std::vector<const Loan*> result;
    result.reserve(loans_.size());

    std::transform(loans_.begin(), loans_.end(), std::back_inserter(result), [](const auto& pair) {
        return pair.second.get();
    });

    return result;
}

void LibraryStorage::AddBook(Book book) {
    const auto result = books_.try_emplace(book.id(), std::move(book));
    if (!result.second) {
        throw std::invalid_argument("storage already contains this book");
    }
}

void LibraryStorage::AddReader(Reader reader) {
    const auto result = readers_.try_emplace(reader.id(), std::move(reader));
    if (!result.second) {
        throw std::invalid_argument("storage already contains this reader");
    }
}

void LibraryStorage::AddLoan(std::unique_ptr<Loan> loan) {
    if (loan == nullptr) {
        throw std::invalid_argument(kNullLoanError);
    }

    const auto result = loans_.try_emplace(loan->book_id(), std::move(loan));
    if (!result.second) {
        throw std::invalid_argument("storage already contains this loan");
    }
}

void LibraryStorage::UpdateBook(Book book) {
    books_.at(book.id()) = std::move(book);
}

void LibraryStorage::UpdateReader(Reader reader) {
    readers_.at(reader.id()) = std::move(reader);
}

void LibraryStorage::UpdateLoan(std::unique_ptr<Loan> loan) {
    if (loan == nullptr) {
        throw std::invalid_argument(kNullLoanError);
    }

    loans_.at(loan->book_id()) = std::move(loan);
}

void LibraryStorage::RemoveBook(int id) {
    const auto result = books_.erase(id);
    if (result == 0) {
        throw std::out_of_range("storage does not contain this book");
    }
}

void LibraryStorage::RemoveReader(int id) {
    const auto result = readers_.erase(id);
    if (result == 0) {
        throw std::out_of_range("storage does not contain this reader");
    }
}

void LibraryStorage::RemoveLoan(int book_id) {
    const auto result = loans_.erase(book_id);
    if (result == 0) {
        throw std::out_of_range("storage does not contain this loan");
    }
}

void LibraryStorage::RemoveLoansByReader(int reader_id) {
    std::erase_if(loans_, [reader_id](const auto& loan) {
        return loan.second->reader_id() == reader_id;
    });
}

}  // namespace lab06
