#pragma once

#include <memory>
#include <vector>

namespace lab06 {

class Book;
class Reader;
class Loan;

class IReadStorage {
public:
    virtual ~IReadStorage() = default;

    virtual const Book* FindBook(int id) const = 0;
    virtual const Reader* FindReader(int id) const = 0;
    virtual const Loan* FindLoan(int book_id) const = 0;

    virtual std::vector<const Book*> GetBooks() const = 0;
    virtual std::vector<const Reader*> GetReaders() const = 0;
    virtual std::vector<const Loan*> GetLoans() const = 0;
};

class IWriteStorage {
public:
    virtual ~IWriteStorage() = default;

    virtual void AddBook(Book book) = 0;
    virtual void AddReader(Reader reader) = 0;
    virtual void AddLoan(std::unique_ptr<Loan> loan) = 0;

    virtual void UpdateBook(Book book) = 0;
    virtual void UpdateReader(Reader reader) = 0;
    virtual void UpdateLoan(std::unique_ptr<Loan> loan) = 0;

    virtual void RemoveBook(int id) = 0;
    virtual void RemoveReader(int id) = 0;
    virtual void RemoveLoan(int book_id) = 0;

    virtual void RemoveLoansByReader(int reader_id) = 0;
};

class IStorage : public IReadStorage, public IWriteStorage {};

}  // namespace lab06
