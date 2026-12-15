#pragma once

namespace lab05 {

class Student;

class Selector {
public:
    virtual ~Selector() = default;

    virtual bool Matches(const Student& student) const = 0;
};

class GradeSelector : public Selector {
    int lo_;
    int hi_;

public:
    GradeSelector(int lo, int hi);

    bool Matches(const Student& student) const override;
};

class AllSelector : public Selector {
public:
    bool Matches(const Student& student) const override;
};

}  // namespace lab05
