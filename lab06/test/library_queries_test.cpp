#include "lab06/library_queries.hpp"

#include <chrono>
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

#include <gtest/gtest.h>

#include "lab06/book_criterion.hpp"
#include "lab06/date.hpp"
#include "lab06/entities.hpp"
#include "lab06/library_storage.hpp"
#include "lab06/loan.hpp"

namespace lab06 {
namespace {

class LibraryQueriesTest : public testing::Test {
protected:
    LibraryStorage storage_;
    const LibraryQueries queries_{storage_};
    const std::chrono::sys_days date_ = ParseDate("2026-12-17");

    void SetUp() override {
        for (const int id : {1, 2, 3}) {
            storage_.AddBook({id, "Title", "Author", 1999 + id});
            storage_.AddReader({id, "Reader"});
        }
    }
};

using LibraryQueriesTest_Throw = LibraryQueriesTest;

TEST_F(LibraryQueriesTest, EmptySearchReturnsAllBooks) {
    EXPECT_EQ(queries_.FindBooks({}), storage_.GetBooks());
}

TEST_F(LibraryQueriesTest_Throw, RejectsNullEvenAfterUnmatchedFilter) {
    std::vector<std::unique_ptr<BookCriterion>> criteria;
    criteria.push_back(std::make_unique<YearCriterion>(1990));
    criteria.push_back(nullptr);
    EXPECT_THROW(queries_.FindBooks(criteria), std::invalid_argument);
}

TEST_F(LibraryQueriesTest, CountsOnlyAfterDeadline) {
    storage_.AddLoan(std::make_unique<HomeLoan>(1, 2, date_));
    storage_.AddLoan(std::make_unique<ReadingRoomLoan>(2, 1, date_));
    EXPECT_EQ(queries_.CountOverdueLoans(date_), 0u);
    EXPECT_EQ(queries_.CountOverdueLoans(ParseDate("2026-12-31")), 1u);
    EXPECT_EQ(queries_.CountOverdueLoans(ParseDate("2027-01-01")), 2u);
}

TEST_F(LibraryQueriesTest, DistinguishesAbsentAndZeroAverage) {
    EXPECT_FALSE(queries_.AverageLoanDuration().has_value());
    storage_.AddLoan(std::make_unique<ReadingRoomLoan>(1, 2, date_));
    EXPECT_EQ(queries_.AverageLoanDuration(), 0.0);
}

TEST_F(LibraryQueriesTest, PreservesFractionalAverage) {
    storage_.AddLoan(std::make_unique<HomeLoan>(1, 1, date_));
    storage_.AddLoan(std::make_unique<HomeLoan>(2, 1, date_));
    storage_.AddLoan(std::make_unique<ReadingRoomLoan>(3, 2, date_));
    const auto average = queries_.AverageLoanDuration();
    ASSERT_TRUE(average.has_value());
    EXPECT_DOUBLE_EQ(*average, 28.0 / 3.0);
}

TEST_F(LibraryQueriesTest, RanksByCountThenReaderId) {
    using Ranking = std::vector<std::pair<int, std::size_t>>;
    storage_.AddLoan(std::make_unique<HomeLoan>(1, 2, date_));
    storage_.AddLoan(std::make_unique<HomeLoan>(2, 1, date_));
    EXPECT_TRUE(queries_.TopReaders(0).empty());
    EXPECT_EQ(queries_.TopReaders(1), (Ranking{{1, 1}}));
    storage_.AddLoan(std::make_unique<HomeLoan>(3, 2, date_));
    EXPECT_EQ(queries_.TopReaders(10), (Ranking{{2, 2}, {1, 1}}));
}

}  // namespace
}  // namespace lab06
