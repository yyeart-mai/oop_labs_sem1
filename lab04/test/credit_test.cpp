#include "lab04/credit.hpp"

#include <initializer_list>
#include <stdexcept>

#include <gtest/gtest.h>

#include "lab04/bank_product.hpp"

namespace lab04 {
namespace {

TEST(CreditTest, ComputesAnnualEffectForBothPaymentTypes) {
    for (const bool annuity : {false, true}) {
        const Credit credit(1000.0, annuity ? 12.0 : 0.12, 1, annuity);
        const BankProduct& product = credit;
        const auto* typed = dynamic_cast<const Credit*>(&product);

        ASSERT_NE(typed, nullptr);
        EXPECT_EQ(typed->isAnnuity(), annuity);
        EXPECT_NEAR(product.metric(), annuity ? 1066.185464 : 120.0, 1e-6);
    }
}

TEST(CreditTest_Throw, RejectsInvalidLoanTerms) {
    EXPECT_THROW(Credit(-1.0, 0.1, 1, false), std::invalid_argument);
    EXPECT_THROW(Credit(1000.0, 0.1, 0, false), std::invalid_argument);
    EXPECT_THROW(Credit(1000.0, 0.0, 1, true), std::invalid_argument);
}

}  // namespace
}  // namespace lab04
