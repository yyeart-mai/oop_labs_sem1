#pragma once

#include <string>

namespace lab05 {

class Student {
    std::string name_ = "";
    std::string group_ = "";
    int grade_ = 0;
    static int student_counter_;

public:
    Student(std::string name, std::string group, int grade);
    explicit Student(int grade);
    ~Student();
    Student(const Student& other);
    Student(Student&& other);

    std::string name() const;
    std::string group() const;
    int grade() const;
    static int live_count();

    bool operator<(const Student& other) const;
    bool operator==(const Student& other) const;
};

}  // namespace lab05
