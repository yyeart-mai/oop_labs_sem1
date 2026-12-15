#include "lab05/student.hpp"

#include <stdexcept>
#include <string>
#include <utility>

namespace lab05 {

int Student::student_counter_ = 0;

Student::Student(std::string name, std::string group, int grade)
    : name_(std::move(name)), group_(std::move(group)), grade_(grade) {
    if (grade_ < 0 || grade_ > 100) {
        throw std::invalid_argument("grade must be between 0 and 100");
    }
    student_counter_++;
}

Student::Student(int grade) : Student("", "", grade) {}

Student::~Student() {
    student_counter_--;
}

Student::Student(const Student& other) : Student(other.name_, other.group_, other.grade_) {}

Student::Student(Student&& other)
    : name_(std::move(other.name_)), group_(std::move(other.group_)), grade_(other.grade_) {
    student_counter_++;
}

std::string Student::name() const {
    return name_;
}

std::string Student::group() const {
    return group_;
}

int Student::grade() const {
    return grade_;
}

int Student::live_count() {
    return student_counter_;
}

bool Student::operator<(const Student& other) const {
    return grade_ < other.grade_;
}

bool Student::operator==(const Student& other) const {
    return grade_ == other.grade_;
}

}  // namespace lab05
