#include "lab04/card.hpp"

#include <sstream>

#include <gtest/gtest.h>

#include "lab04/bank_product.hpp"

namespace lab04 {
namespace {

TEST(CardTest, ReadsAnnualCashbackFromRecord) {
    Card card;
    BankProduct& product = card;
    std::istringstream input("Card: spending=1000 rate=0.02 metric=20");

    ASSERT_TRUE(input >> product);
    EXPECT_DOUBLE_EQ(product.metric(), 20.0);
    EXPECT_DOUBLE_EQ(static_cast<double>(product), 20.0);
}

TEST(CardTest, PrintsTypeFieldsAndMetric) {
    const Card card(80.0, 0.25);
    std::ostringstream output;

    output << card;

    EXPECT_EQ(output.str(), "Card: spending=80 rate=0.25 metric=20");
}

TEST(CardTest, PositiveRateEnablesCashbackWithZeroSpending) {
    const Card card(0.0, 0.02);
    const BankProduct& product = card;
    const auto* typed = dynamic_cast<const Card*>(&product);

    ASSERT_NE(typed, nullptr);
    EXPECT_TRUE(typed->hasCashback());
    EXPECT_DOUBLE_EQ(product.metric(), 0.0);
}

}  // namespace
}  // namespace lab04
