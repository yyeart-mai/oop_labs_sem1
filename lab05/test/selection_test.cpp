#include "lab05/selection.hpp"

#include <utility>

#include <gtest/gtest.h>

#include "lab05/selector.hpp"
#include "lab05/student.hpp"
#include "lab05/student_tree.hpp"

namespace lab05 {
namespace {

TEST(SelectionTest, CopiesShareWeakReferencesButGrowIndependently) {
    StudentTree tree;
    ASSERT_TRUE(tree.Insert(Student(75)));
    ASSERT_TRUE(tree.Insert(Student(70)));
    ASSERT_TRUE(tree.Insert(Student(80)));
    ASSERT_TRUE(tree.Insert(Student(85)));
    const auto original = tree.Select(GradeSelector(70, 90));
    Selection copy(original);
    copy.Add(tree.Find(Student(85)));
    const int before = Student::live_count();

    ASSERT_TRUE(tree.Remove(Student(75)));

    EXPECT_EQ(Student::live_count(), before - 1);
    ASSERT_EQ(original.size(), 4u);
    ASSERT_EQ(copy.size(), 5u);
    EXPECT_TRUE(original[1].expired());
    EXPECT_TRUE(copy[1].expired());
    EXPECT_FALSE(original[2].expired());
    EXPECT_FALSE(copy[2].expired());
}

TEST(SelectionTest, MoveTransfersRecordsAndEmptiesSource) {
    StudentTree tree;
    ASSERT_TRUE(tree.Insert(Student(75)));
    auto source = tree.Select(AllSelector{});
    const Selection moved(std::move(source));
    EXPECT_TRUE(source.empty());
    ASSERT_EQ(moved.size(), 1u);
    EXPECT_EQ(moved[0].lock(), tree.Find(Student(75)).lock());
}

}  // namespace
}  // namespace lab05
