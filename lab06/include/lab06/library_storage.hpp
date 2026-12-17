#pragma once

#include <map>
#include <memory>
#include <vector>

#include "lab06/entities.hpp"
#include "lab06/loan.hpp"
#include "lab06/storage.hpp"

namespace lab06 {

class LibraryStorage final : public IStorage {
    std::map<int, Book> books_;
    std::map<int, Reader> readers_;
    std::map<int, std::unique_ptr<Loan>> loans_;

public:
    const Book* FindBook(int id) const override;
    const Reader* FindReader(int id) const override;
    const Loan* FindLoan(int book_id) const override;

    std::vector<const Book*> GetBooks() const override;
    std::vector<const Reader*> GetReaders() const override;
    std::vector<const Loan*> GetLoans() const override;

    void AddBook(Book book) override;
    void AddReader(Reader reader) override;
    void AddLoan(std::unique_ptr<Loan> loan) override;

    void UpdateBook(Book book) override;
    void UpdateReader(Reader reader) override;
    void UpdateLoan(std::unique_ptr<Loan> loan) override;

    void RemoveBook(int id) override;
    void RemoveReader(int id) override;
    void RemoveLoan(int book_id) override;

    void RemoveLoansByReader(int reader_id) override;
};

}  // namespace lab06
