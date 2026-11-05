#include "lab03/geoset.hpp"

#include <sstream>
#include <utility>

#include <gtest/gtest.h>

namespace lab03 {
namespace {

TEST(GeoCoordinateSetTest, EmptySetHasZeroSizeAndNoElements) {
    const GeoCoordinateSet set;

    EXPECT_EQ(set.size(), 0U);
    EXPECT_TRUE(set.empty());
    EXPECT_FALSE(set.contains(GeoCoordinate{1.0, 2.0}));
}

TEST(GeoCoordinateSetTest_Fail, DuplicateAddLeavesSetUnchanged) {
    GeoCoordinateSet set;
    const GeoCoordinate coordinate{1.0, 2.0};

    EXPECT_TRUE(set.add(coordinate));
    EXPECT_FALSE(set.add(coordinate));
    EXPECT_EQ(set.size(), 1U);
    EXPECT_TRUE(set.contains(coordinate));
}

TEST(GeoCoordinateSetTest_Fail, RemoveMissingCoordinateReturnsFalse) {
    GeoCoordinateSet set;
    const GeoCoordinate coordinate{1.0, 2.0};

    ASSERT_TRUE(set.add(coordinate));
    EXPECT_TRUE(set.remove(coordinate));
    EXPECT_FALSE(set.remove(coordinate));
    EXPECT_TRUE(set.empty());
}

TEST(GeoCoordinateSetTest, ContainsAndCallOperatorAgree) {
    GeoCoordinateSet set;
    const GeoCoordinate present{1.0, 2.0};
    const GeoCoordinate absent{3.0, 4.0};
    ASSERT_TRUE(set.add(present));

    EXPECT_TRUE(set.contains(present));
    EXPECT_TRUE(set(present));
    EXPECT_FALSE(set.contains(absent));
    EXPECT_FALSE(set(absent));
}

TEST(GeoCoordinateSetTest, CopiesAreIndependent) {
    GeoCoordinateSet original;
    const GeoCoordinate first{1.0, 2.0};
    const GeoCoordinate second{3.0, 4.0};
    const GeoCoordinate third{5.0, 6.0};
    ASSERT_TRUE(original.add(first));
    ASSERT_TRUE(original.add(second));

    GeoCoordinateSet copy(original);
    ASSERT_TRUE(copy.remove(first));
    EXPECT_TRUE(original.contains(first));
    EXPECT_FALSE(copy.contains(first));

    GeoCoordinateSet assigned;
    ASSERT_TRUE(assigned.add(third));
    assigned = original;
    ASSERT_TRUE(assigned.add(third));
    EXPECT_FALSE(original.contains(third));
    EXPECT_EQ(original.size(), 2U);
}

TEST(GeoCoordinateSetTest, MovesLeaveSourcesEmptyAndReusable) {
    GeoCoordinateSet source;
    const GeoCoordinate first{1.0, 2.0};
    const GeoCoordinate second{3.0, 4.0};
    ASSERT_TRUE(source.add(first));

    GeoCoordinateSet moved(std::move(source));
    EXPECT_TRUE(source.empty());
    EXPECT_TRUE(moved.contains(first));
    EXPECT_TRUE(source.add(second));

    GeoCoordinateSet destination;
    ASSERT_TRUE(destination.add(second));
    destination = std::move(moved);
    EXPECT_TRUE(moved.empty());
    EXPECT_TRUE(destination.contains(first));
    EXPECT_FALSE(destination.contains(second));
    EXPECT_TRUE(moved.add(second));
}

TEST(GeoCoordinateSetTest, SetOperationsProduceExpectedElements) {
    GeoCoordinateSet first;
    GeoCoordinateSet second;
    const GeoCoordinate a{1.0, 1.0};
    const GeoCoordinate b{2.0, 2.0};
    const GeoCoordinate c{3.0, 3.0};
    ASSERT_TRUE(first.add(c));
    ASSERT_TRUE(first.add(a));
    ASSERT_TRUE(second.add(b));
    ASSERT_TRUE(second.add(c));

    const GeoCoordinateSet united = first | second;
    const GeoCoordinateSet common = first & second;
    const GeoCoordinateSet difference = first - second;

    EXPECT_EQ(united.size(), 3U);
    EXPECT_TRUE(united.contains(a));
    EXPECT_TRUE(united.contains(b));
    EXPECT_TRUE(united.contains(c));
    EXPECT_EQ(common.size(), 1U);
    EXPECT_TRUE(common.contains(c));
    EXPECT_EQ(difference.size(), 1U);
    EXPECT_TRUE(difference.contains(a));
    EXPECT_TRUE(common <= first);
    EXPECT_TRUE(common <= second);
    EXPECT_FALSE(first <= second);
    EXPECT_EQ(first.size(), 2U);
    EXPECT_EQ(second.size(), 2U);
}

TEST(GeoCoordinateSetTest, EqualityIgnoresInsertionOrder) {
    GeoCoordinateSet first;
    GeoCoordinateSet same;
    GeoCoordinateSet different;
    const GeoCoordinate a{1.0, 1.0};
    const GeoCoordinate b{2.0, 2.0};
    const GeoCoordinate c{3.0, 3.0};
    ASSERT_TRUE(first.add(a));
    ASSERT_TRUE(first.add(b));
    ASSERT_TRUE(same.add(b));
    ASSERT_TRUE(same.add(a));
    ASSERT_TRUE(different.add(a));
    ASSERT_TRUE(different.add(c));

    EXPECT_TRUE(first == same);
    EXPECT_FALSE(first != same);
    EXPECT_FALSE(first == different);
    EXPECT_TRUE(first != different);
}

TEST(GeoCoordinateSetTest, OutputUsesSortedCoordinatesAndBraces) {
    GeoCoordinateSet set;
    std::ostringstream empty_output;
    empty_output << set;
    EXPECT_EQ(empty_output.str(), "{}");

    ASSERT_TRUE(set.add(GeoCoordinate{2.0, 3.0}));
    ASSERT_TRUE(set.add(GeoCoordinate{1.0, 4.0}));
    std::ostringstream output;
    output << set;

    EXPECT_EQ(output.str(), "{ (1, 4), (2, 3) }");
}

TEST(GeoCoordinateSetTest, ThousandInsertionsRemainUnique) {
    GeoCoordinateSet set;

    for (int i = 999; i >= 0; --i) {
        EXPECT_TRUE(set.add(GeoCoordinate{static_cast<double>(i), static_cast<double>(-i)}));
    }

    EXPECT_EQ(set.size(), 1000U);
    for (int i = 0; i < 1000; ++i) {
        const GeoCoordinate coordinate{static_cast<double>(i), static_cast<double>(-i)};
        EXPECT_TRUE(set.contains(coordinate));
        EXPECT_FALSE(set.add(coordinate));
    }
    EXPECT_EQ(set.size(), 1000U);
}

}  // namespace
}  // namespace lab03
