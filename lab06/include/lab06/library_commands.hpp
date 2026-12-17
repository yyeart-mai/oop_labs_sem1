#pragma once

#include <memory>

namespace lab06 {

class IStorage;
class Book;
class Reader;
class Loan;

class LibraryCommands {
    IStorage& storage_;

    void ValidateLoan(const Loan& loan) const;

public:
    explicit LibraryCommands(IStorage& storage);

    void AddBook(Book book);
    void UpdateBook(Book book);
    void RemoveBook(int id);

    void AddReader(Reader reader);
    void UpdateReader(Reader reader);
    void RemoveReader(int id);

    void AddLoan(std::unique_ptr<Loan> loan);
    void UpdateLoan(std::unique_ptr<Loan> loan);
    void ReturnBook(int book_id);

    void ReturnAllBooks(int reader_id);
};

}  // namespace lab06
