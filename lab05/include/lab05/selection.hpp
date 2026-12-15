#pragma once

#include <cstddef>
#include <memory>

namespace lab05 {

class Student;

class Selection {
    std::unique_ptr<std::weak_ptr<const Student>[]> arr_;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;

public:
    Selection();
    Selection(const Selection& other);
    Selection(Selection&& other) noexcept;
    ~Selection();
    Selection& operator=(const Selection& other);
    Selection& operator=(Selection&& other) noexcept;

    std::size_t size() const;
    std::size_t capacity() const;

    bool empty() const;
    std::weak_ptr<const Student> operator[](std::size_t index) const;

    void Add(std::weak_ptr<const Student> student);
};

}  // namespace lab05
