#include "lab05/selector.hpp"

#include "lab05/student.hpp"

namespace lab05 {

GradeSelector::GradeSelector(int lo, int hi) : lo_(lo), hi_(hi) {}

bool GradeSelector::Matches(const Student& student) const {
    return lo_ <= student.grade() && student.grade() < hi_;
}

bool AllSelector::Matches(const Student&) const {
    return true;
}

}  // namespace lab05
