#pragma once

#include <chrono>
#include <string>

#include "lab06/book_criterion.hpp"
#include "lab06/factory_registry.hpp"

namespace lab06 {

class Loan;

using LoanRegistry = FactoryRegistry<Loan, int, int, std::chrono::sys_days>;

LoanRegistry CreateLoanRegistry();

using CriterionRegistry = FactoryRegistry<BookCriterion, const std::string&>;

CriterionRegistry CreateCriterionRegistry();

}  // namespace lab06
