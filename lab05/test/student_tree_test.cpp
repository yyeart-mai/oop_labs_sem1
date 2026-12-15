#include "lab05/student_tree.hpp"

#include <cstddef>
#include <initializer_list>

#include <gtest/gtest.h>

#include "lab05/selection.hpp"
#include "lab05/selector.hpp"
#include "lab05/student.hpp"

namespace lab05 {
namespace {

void ExpectGrades(const Selection& selection, std::initializer_list<int> expected) {
    ASSERT_EQ(selection.size(), expected.size());
    std::size_t index{};
    for (const int grade : expected) {
        const auto student = selection[index++].lock();
        ASSERT_NE(student, nullptr);
        EXPECT_EQ(student->grade(), grade);
    }
}

TEST(StudentTreeTest, FindsInsertedRecordByGrade) {
    StudentTree tree;
    ASSERT_TRUE(tree.Insert(Student("Антонов", "806", 85)));
    EXPECT_EQ(tree.size(), 1u);
    const auto found = tree.Find(Student(85)).lock();
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->name(), "Антонов");
    EXPECT_EQ(found->group(), "806");
}

TEST(StudentTreeTest_Fail, RejectsDuplicateGrade) {
    StudentTree tree;
    ASSERT_TRUE(tree.Insert(Student("Антонов", "806", 85)));
    EXPECT_FALSE(tree.Insert(Student("Гусев", "807", 85)));
    EXPECT_EQ(tree.size(), 1u);
}

TEST(StudentTreeTest_Fail, MissingGradeReturnsEmptyReference) {
    StudentTree tree;
    ASSERT_TRUE(tree.Insert(Student(70)));
    EXPECT_TRUE(tree.Find(Student(75)).expired());
}

TEST(StudentTreeTest, HeightCountsLevels) {
    StudentTree tree;
    EXPECT_EQ(tree.height(), 0u);
    ASSERT_TRUE(tree.Insert(Student(80)));
    EXPECT_EQ(tree.height(), 1u);
    ASSERT_TRUE(tree.Insert(Student(70)));
    ASSERT_TRUE(tree.Insert(Student(75)));
    EXPECT_EQ(tree.height(), 3u);
}

TEST(StudentTreeTest, TraversesInBothDirections) {
    StudentTree tree;
    for (const int grade : {80, 90, 70}) {
        ASSERT_TRUE(tree.Insert(Student(grade)));
    }
    ExpectGrades(tree.Select(AllSelector{}), {70, 80, 90});
    ExpectGrades(tree.Select(AllSelector{}, TraversalOrder::Desc), {90, 80, 70});
}

TEST(StudentTreeTest, RemovesLeaf) {
    StudentTree tree;
    for (const int grade : {80, 70, 90}) {
        ASSERT_TRUE(tree.Insert(Student(grade)));
    }
    ASSERT_TRUE(tree.Remove(Student(70)));
    EXPECT_EQ(tree.size(), 2u);
    EXPECT_TRUE(tree.Find(Student(70)).expired());
    ExpectGrades(tree.Select(AllSelector{}), {80, 90});
}

TEST(StudentTreeTest, PromotesOnlyChild) {
    StudentTree tree;
    for (const int grade : {80, 50, 30, 20}) {
        ASSERT_TRUE(tree.Insert(Student(grade)));
    }
    ASSERT_TRUE(tree.Remove(Student(50)));
    EXPECT_EQ(tree.size(), 3u);
    ExpectGrades(tree.Select(AllSelector{}), {20, 30, 80});
}

TEST(StudentTreeTest, RemovesRootAndPreservesSuccessorSubtree) {
    StudentTree tree;
    for (const int grade : {50, 30, 80, 60, 90, 65}) {
        ASSERT_TRUE(tree.Insert(Student(grade)));
    }
    const auto successor = tree.Find(Student(60));
    ASSERT_TRUE(tree.Remove(Student(50)));
    EXPECT_EQ(tree.size(), 5u);
    EXPECT_FALSE(successor.expired());
    ExpectGrades(tree.Select(AllSelector{}), {30, 60, 65, 80, 90});
}

TEST(StudentTreeTest_Fail, MissingGradeLeavesTreeUnchanged) {
    StudentTree tree;
    EXPECT_FALSE(tree.Remove(Student(70)));
    EXPECT_EQ(tree.size(), 0u);
    ASSERT_TRUE(tree.Insert(Student(80)));
    EXPECT_FALSE(tree.Remove(Student(70)));
    EXPECT_EQ(tree.size(), 1u);
    ExpectGrades(tree.Select(AllSelector{}), {80});
}

TEST(StudentTreeTest, GradeFilterPreservesTree) {
    StudentTree tree;
    for (const int grade : {85, 70, 90, 75, 95, 80}) {
        ASSERT_TRUE(tree.Insert(Student(grade)));
    }
    const auto size = tree.size();
    const auto height = tree.height();
    ExpectGrades(tree.Select(AllSelector{}), {70, 75, 80, 85, 90, 95});
    ExpectGrades(tree.Select(GradeSelector(70, 90)), {70, 75, 80, 85});
    EXPECT_EQ(tree.size(), size);
    EXPECT_EQ(tree.height(), height);
    ExpectGrades(tree.Select(AllSelector{}), {70, 75, 80, 85, 90, 95});
}

TEST(StudentTreeTest, NoMatchesGivesEmptySelection) {
    StudentTree tree;
    ASSERT_TRUE(tree.Insert(Student(90)));
    EXPECT_TRUE(tree.Select(GradeSelector(70, 90)).empty());
}

TEST(StudentTreeTest, DestructionReleasesAllRecords) {
    Selection saved;
    {
        StudentTree tree;
        ASSERT_TRUE(tree.Insert(Student(80)));
        ASSERT_TRUE(tree.Insert(Student(70)));
        saved = tree.Select(AllSelector{});
        EXPECT_EQ(Student::live_count(), 2);
    }
    EXPECT_EQ(Student::live_count(), 0);
    ASSERT_EQ(saved.size(), 2u);
    EXPECT_TRUE(saved[0].expired());
    EXPECT_TRUE(saved[1].expired());
}

}  // namespace
}  // namespace lab05
