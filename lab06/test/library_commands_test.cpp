#include "lab06/library_commands.hpp"

#include <chrono>
#include <memory>
#include <stdexcept>

#include <gtest/gtest.h>

#include "lab06/entities.hpp"
#include "lab06/library_storage.hpp"
#include "lab06/loan.hpp"

namespace lab06 {
namespace {

class LibraryCommandsTest : public testing::Test {
protected:
    LibraryStorage storage_;
    LibraryCommands commands_{storage_};
    const std::chrono::sys_days date_{};

    void SetUp() override {
        commands_.AddBook({1, "A", "B", 2000});
        commands_.AddBook({2, "C", "D", 2001});
        commands_.AddReader({7, "Alice"});
        commands_.AddReader({8, "Bob"});
        commands_.AddLoan(std::make_unique<HomeLoan>(1, 7, date_));
    }
};

using LibraryCommandsTest_Throw = LibraryCommandsTest;

TEST_F(LibraryCommandsTest_Throw, ProtectsLoanedBookAndReader) {
    EXPECT_THROW(commands_.RemoveBook(1), std::logic_error);
    EXPECT_THROW(commands_.RemoveReader(7), std::logic_error);
    EXPECT_NE(storage_.FindBook(1), nullptr);
    EXPECT_NE(storage_.FindReader(7), nullptr);
    EXPECT_NE(storage_.FindLoan(1), nullptr);
}

TEST_F(LibraryCommandsTest_Throw, RejectsMissingBookOrReader) {
    EXPECT_THROW(commands_.AddLoan(std::make_unique<HomeLoan>(3, 7, date_)), std::out_of_range);
    EXPECT_THROW(commands_.AddLoan(std::make_unique<HomeLoan>(2, 9, date_)), std::out_of_range);
    EXPECT_EQ(storage_.GetLoans().size(), 1u);
}

TEST_F(LibraryCommandsTest_Throw, DuplicateLoanKeepsOriginalReader) {
    EXPECT_THROW(commands_.AddLoan(std::make_unique<HomeLoan>(1, 8, date_)), std::invalid_argument);
    ASSERT_NE(storage_.FindLoan(1), nullptr);
    EXPECT_EQ(storage_.FindLoan(1)->reader_id(), 7);
}

TEST_F(LibraryCommandsTest_Throw, InvalidReplacementKeepsOldLoan) {
    EXPECT_THROW(commands_.UpdateLoan(nullptr), std::invalid_argument);
    EXPECT_THROW(commands_.UpdateLoan(std::make_unique<ReadingRoomLoan>(1, 9, date_)), std::out_of_range);
    ASSERT_NE(storage_.FindLoan(1), nullptr);
    EXPECT_EQ(storage_.FindLoan(1)->DueDate(), date_ + std::chrono::days{14});
}

TEST_F(LibraryCommandsTest, BulkReturnOnlyClearsSelectedReader) {
    commands_.AddLoan(std::make_unique<ReadingRoomLoan>(2, 8, date_));
    commands_.ReturnAllBooks(7);
    commands_.ReturnAllBooks(7);
    EXPECT_EQ(storage_.FindLoan(1), nullptr);
    EXPECT_NE(storage_.FindLoan(2), nullptr);
    EXPECT_NE(storage_.FindBook(1), nullptr);
    EXPECT_NE(storage_.FindReader(7), nullptr);
}

TEST_F(LibraryCommandsTest, ReturnedBookCanBeIssuedAgain) {
    commands_.ReturnBook(1);
    commands_.AddLoan(std::make_unique<ReadingRoomLoan>(1, 8, date_));
    ASSERT_NE(storage_.FindLoan(1), nullptr);
    EXPECT_EQ(storage_.FindLoan(1)->reader_id(), 8);
    EXPECT_EQ(storage_.FindLoan(1)->DueDate(), date_);
}

}  // namespace
}  // namespace lab06
