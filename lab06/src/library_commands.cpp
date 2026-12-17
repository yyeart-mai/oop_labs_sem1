#include "lab06/library_commands.hpp"

#include <algorithm>
#include <memory>
#include <stdexcept>
#include <utility>

#include "lab06/entities.hpp"
#include "lab06/loan.hpp"
#include "lab06/storage.hpp"

namespace lab06 {

LibraryCommands::LibraryCommands(IStorage& storage) : storage_(storage) {}

void LibraryCommands::AddBook(Book book) {
    storage_.AddBook(std::move(book));
}

void LibraryCommands::UpdateBook(Book book) {
    storage_.UpdateBook(std::move(book));
}

void LibraryCommands::RemoveBook(int id) {
    if (storage_.FindLoan(id) != nullptr) {
        throw std::logic_error("cannot remove a loaned book");
    }

    storage_.RemoveBook(id);
}

void LibraryCommands::AddReader(Reader reader) {
    storage_.AddReader(std::move(reader));
}

void LibraryCommands::UpdateReader(Reader reader) {
    storage_.UpdateReader(std::move(reader));
}

void LibraryCommands::RemoveReader(int id) {
    const auto loans = storage_.GetLoans();

    const bool has_loans = std::any_of(loans.begin(), loans.end(), [id](const Loan* loan) {
        return loan->reader_id() == id;
    });
    if (has_loans) {
        throw std::logic_error("cannot remove a reader with loanings");
    }

    storage_.RemoveReader(id);
}

void LibraryCommands::ValidateLoan(const Loan& loan) const {
    if (storage_.FindBook(loan.book_id()) == nullptr) {
        throw std::out_of_range("storage does not contain loaned book");
    }
    if (storage_.FindReader(loan.reader_id()) == nullptr) {
        throw std::out_of_range("storage does not contain such reader");
    }
}

void LibraryCommands::AddLoan(std::unique_ptr<Loan> loan) {
    if (loan == nullptr) {
        throw std::invalid_argument(kNullLoanError);
    }

    ValidateLoan(*loan);

    storage_.AddLoan(std::move(loan));
}

void LibraryCommands::UpdateLoan(std::unique_ptr<Loan> loan) {
    if (loan == nullptr) {
        throw std::invalid_argument(kNullLoanError);
    }

    ValidateLoan(*loan);

    storage_.UpdateLoan(std::move(loan));
}

void LibraryCommands::ReturnBook(int book_id) {
    storage_.RemoveLoan(book_id);
}

void LibraryCommands::ReturnAllBooks(int reader_id) {
    if (storage_.FindReader(reader_id) == nullptr) {
        throw std::out_of_range("storage does not contain this reader");
    }

    storage_.RemoveLoansByReader(reader_id);
}

}  // namespace lab06
