#include "lab04/product_collection.hpp"

#include <gtest/gtest.h>

#include "lab04/card.hpp"
#include "lab04/credit.hpp"
#include "lab04/deposit.hpp"

namespace lab04 {
namespace {

TEST(ProductCollectionTest, EmptyCollectionHasZeroTotal) {
    const ProductCollection products;

    EXPECT_EQ(products.size(), 0U);
    EXPECT_DOUBLE_EQ(products.TotalMetric(), 0.0);
}

TEST(ProductCollectionTest, RemovingCreditSubtractsItsAnnualEffect) {
    ProductCollection products;
    products.Add(Card(1000.0, 0.02));
    products.Add(Credit(1000.0, 0.1, 1, false));
    products.Add(Deposit(500.0, 0.1, 1, false));

    EXPECT_DOUBLE_EQ(products.TotalMetric(), 170.0);
    products.RemoveAt(1);
    EXPECT_DOUBLE_EQ(products.TotalMetric(), 70.0);
}

TEST(ProductCollectionTest_Fail, CastingCardToCreditReturnsNull) {
    ProductCollection products;
    products.Add(Card(1000.0, 0.02));

    EXPECT_EQ(dynamic_cast<const Credit*>(&products.At(0)), nullptr);
}

}  // namespace
}  // namespace lab04
