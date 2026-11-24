#include "lab04/bank_product.hpp"

#include <gtest/gtest.h>

#include "lab04/card.hpp"
#include "lab04/deposit.hpp"

namespace lab04 {
namespace {

TEST(BankProductTest, ComparesDifferentTypesWithinMetricTolerance) {
    const Deposit deposit(1000.0, 0.1, 1, false);

    EXPECT_EQ(deposit, Card(100.0, 1.0));
    EXPECT_EQ(deposit, Card(100.0000005, 1.0));
    EXPECT_NE(deposit, Card(100.000002, 1.0));
}

}  // namespace
}  // namespace lab04
