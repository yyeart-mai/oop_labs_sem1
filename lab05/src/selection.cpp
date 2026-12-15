#include "lab05/selection.hpp"

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>

#include "lab05/student.hpp"

namespace lab05 {

Selection::Selection() = default;

Selection::~Selection() = default;

std::size_t Selection::size() const {
    return size_;
}

std::size_t Selection::capacity() const {
    return capacity_;
}

bool Selection::empty() const {
    return size_ == 0;
}

void Selection::Add(std::weak_ptr<const Student> student) {
    if (size_ == capacity_) {
        const std::size_t new_cap = capacity_ == 0 ? 1 : capacity_ * 2;
        auto new_arr = std::make_unique<std::weak_ptr<const Student>[]>(new_cap);
        for (std::size_t i = 0; i < size_; ++i) {
            new_arr[i] = arr_[i];
        }

        capacity_ = new_cap;
        arr_ = std::move(new_arr);
    }

    arr_[size_++] = student;
}

Selection::Selection(const Selection& other) : size_(other.size_), capacity_(other.capacity_) {
    if (capacity_ == 0) {
        return;
    }

    arr_ = std::make_unique<std::weak_ptr<const Student>[]>(capacity_);
    for (std::size_t i = 0; i < size_; ++i) {
        arr_[i] = other.arr_[i];
    }
}

Selection::Selection(Selection&& other) noexcept
    : arr_(std::move(other.arr_)), size_(other.size_), capacity_(other.capacity_) {
    other.size_ = 0;
    other.capacity_ = 0;
}

Selection& Selection::operator=(Selection&& other) noexcept {
    if (this == &other) {
        return *this;
    }

    arr_ = std::move(other.arr_);
    size_ = other.size_;
    capacity_ = other.capacity_;

    other.size_ = 0;
    other.capacity_ = 0;

    return *this;
}

Selection& Selection::operator=(const Selection& other) {
    if (this == &other) {
        return *this;
    }

    Selection temp(other);
    *this = std::move(temp);

    return *this;
}

std::weak_ptr<const Student> Selection::operator[](std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("index overflow");
    }

    return arr_[index];
}

}  // namespace lab05
