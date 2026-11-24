#include "lab04/deposit.hpp"

#include <initializer_list>

#include <gtest/gtest.h>

#include "lab04/bank_product.hpp"

namespace lab04 {
namespace {

TEST(DepositTest, CapitalizationChangesAverageAnnualIncome) {
    for (const bool cumulative : {false, true}) {
        const Deposit deposit(1000.0, 0.1, 2, cumulative);
        const BankProduct& product = deposit;
        const auto* typed = dynamic_cast<const Deposit*>(&product);

        ASSERT_NE(typed, nullptr);
        EXPECT_EQ(typed->isCumulative(), cumulative);
        EXPECT_NEAR(product.metric(), cumulative ? 105.0 : 100.0, 1e-6);
    }
}

}  // namespace
}  // namespace lab04
