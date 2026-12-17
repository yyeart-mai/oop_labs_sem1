#pragma once

#include <iosfwd>

#include "lab06/registries.hpp"

namespace lab06 {

class IReadStorage;
class LibraryCommands;
class LibraryQueries;
class Loan;

class Menu {
public:
    Menu(
        const IReadStorage& storage,
        LibraryCommands& commands,
        const LibraryQueries& queries,
        const LoanRegistry& loans,
        const CriterionRegistry& criteria,
        std::istream& input,
        std::ostream& output
    );

    void Run();

private:
    const IReadStorage& storage_;
    LibraryCommands& commands_;
    const LibraryQueries& queries_;
    const LoanRegistry& loans_;
    const CriterionRegistry& criteria_;
    std::istream& input_;
    std::ostream& output_;

    void Books(int action);
    void Readers(int action);
    void Loans(int action);
    void ReaderLoans(bool return_all);
    void Search();
    void Statistics(int action);
    void PrintLoan(const Loan& loan) const;
};

}  // namespace lab06
