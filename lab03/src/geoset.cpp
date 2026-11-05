#include "lab03/geoset.hpp"

#include <cstddef>
#include <iostream>
#include <utility>

namespace lab03 {

GeoCoordinateSet::GeoCoordinateSet() = default;

GeoCoordinateSet::GeoCoordinateSet(const GeoCoordinateSet& other)
    : data_(new GeoCoordinate[other.capacity_]), size_(other.size_), capacity_(other.capacity_) {
    for (std::size_t i = 0; i < other.size_; ++i) {
        data_[i] = other.data_[i];
    }
}

GeoCoordinateSet::~GeoCoordinateSet() {
    delete[] data_;
}

void GeoCoordinateSet::swap(GeoCoordinateSet& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

GeoCoordinateSet::GeoCoordinateSet(GeoCoordinateSet&& other) noexcept
    : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

GeoCoordinateSet& GeoCoordinateSet::operator=(const GeoCoordinateSet& other) {
    if (this == &other) {
        return *this;
    }

    GeoCoordinateSet temp(other);

    swap(temp);

    return *this;
}

GeoCoordinateSet& GeoCoordinateSet::operator=(GeoCoordinateSet&& other) noexcept {
    if (this == &other) {
        return *this;
    }

    delete[] data_;

    data_ = other.data_;
    size_ = other.size_;
    capacity_ = other.capacity_;

    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;

    return *this;
}

std::size_t GeoCoordinateSet::size() const {
    return size_;
}

bool GeoCoordinateSet::empty() const {
    return size_ == 0;
}

std::size_t GeoCoordinateSet::FindPosition(const GeoCoordinate& coordinate) const {
    std::size_t left = 0;
    std::size_t right = size_;

    while (left < right) {
        const std::size_t mid = left + (right - left) / 2;
        if (data_[mid] < coordinate) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }

    return left;
}

bool GeoCoordinateSet::contains(const GeoCoordinate& coordinate) const {
    if (!coordinate.is_valid()) {
        return false;
    }

    const std::size_t pos = FindPosition(coordinate);
    return pos < size_ && data_[pos] == coordinate;
}

bool GeoCoordinateSet::operator()(const GeoCoordinate& coordinate) const {
    return contains(coordinate);
}

bool GeoCoordinateSet::add(const GeoCoordinate& coordinate) {
    if (!coordinate.is_valid()) {
        return false;
    }

    if (contains(coordinate)) {
        return false;
    }

    const std::size_t pos = FindPosition(coordinate);

    if (size_ == capacity_) {
        AddCapacity(size_ + 1);
    }

    for (std::size_t i = size_; i > pos; --i) {
        data_[i] = data_[i - 1];
    }
    data_[pos] = coordinate;
    ++size_;

    return true;
}

bool GeoCoordinateSet::remove(const GeoCoordinate& coordinate) {
    if (!contains(coordinate)) {
        return false;
    }

    const std::size_t pos = FindPosition(coordinate);

    for (std::size_t i = pos + 1; i < size_; ++i) {
        data_[i - 1] = data_[i];
    }
    --size_;

    return true;
}

void GeoCoordinateSet::AddCapacity(std::size_t required) {
    if (required <= capacity_) {
        return;
    }

    std::size_t new_cap = capacity_ == 0 ? 1 : capacity_;
    while (new_cap < required) {
        new_cap *= 2;
    }

    GeoCoordinate* const new_data = new GeoCoordinate[new_cap];
    for (std::size_t i = 0; i < size_; ++i) {
        new_data[i] = data_[i];
    }

    delete[] data_;

    data_ = new_data;
    capacity_ = new_cap;
}

void GeoCoordinateSet::AppendSorted(const GeoCoordinate& coordinate) {
    AddCapacity(size_ + 1);
    data_[size_] = coordinate;
    ++size_;
}

GeoCoordinateSet& GeoCoordinateSet::operator+=(const GeoCoordinate& coordinate) {
    add(coordinate);
    return *this;
}

GeoCoordinateSet& GeoCoordinateSet::operator-=(const GeoCoordinate& coordinate) {
    remove(coordinate);
    return *this;
}

GeoCoordinateSet GeoCoordinateSet::operator|(const GeoCoordinateSet& other) const {
    GeoCoordinateSet result;
    std::size_t i = 0;
    std::size_t j = 0;

    while (i < size_ && j < other.size_) {
        if (data_[i] < other.data_[j]) {
            result.AppendSorted(data_[i]);
            ++i;
        } else if (other.data_[j] < data_[i]) {
            result.AppendSorted(other.data_[j]);
            ++j;
        } else {
            result.AppendSorted(data_[i]);
            ++i;
            ++j;
        }
    }

    while (i < size_) {
        result.AppendSorted(data_[i]);
        ++i;
    }

    while (j < other.size_) {
        result.AppendSorted(other.data_[j]);
        ++j;
    }

    return result;
}

GeoCoordinateSet GeoCoordinateSet::operator&(const GeoCoordinateSet& other) const {
    GeoCoordinateSet result;
    std::size_t i = 0;
    std::size_t j = 0;

    while (i < size_ && j < other.size_) {
        if (data_[i] < other.data_[j]) {
            ++i;
        } else if (other.data_[j] < data_[i]) {
            ++j;
        } else {
            result.AppendSorted(data_[i]);
            ++i;
            ++j;
        }
    }

    return result;
}

GeoCoordinateSet GeoCoordinateSet::operator-(const GeoCoordinateSet& other) const {
    GeoCoordinateSet result;
    std::size_t i = 0;
    std::size_t j = 0;

    while (i < size_ && j < other.size_) {
        if (data_[i] < other.data_[j]) {
            result.AppendSorted(data_[i]);
            ++i;
        } else if (other.data_[j] < data_[i]) {
            ++j;
        } else {
            ++i;
            ++j;
        }
    }

    while (i < size_) {
        result.AppendSorted(data_[i]);
        ++i;
    }

    return result;
}

bool GeoCoordinateSet::operator<=(const GeoCoordinateSet& other) const {
    std::size_t i = 0;
    std::size_t j = 0;

    while (i < size_ && j < other.size_) {
        if (data_[i] == other.data_[j]) {
            ++i;
            ++j;
        } else if (other.data_[j] < data_[i]) {
            ++j;
        } else {
            return false;
        }
    }

    return i == size_;
}

bool GeoCoordinateSet::operator==(const GeoCoordinateSet& other) const {
    if (size_ != other.size_) {
        return false;
    }

    for (std::size_t i = 0; i < size_; ++i) {
        if (!(data_[i] == other.data_[i])) {
            return false;
        }
    }

    return true;
}

bool GeoCoordinateSet::operator!=(const GeoCoordinateSet& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const GeoCoordinateSet& other) {
    if (other.empty()) {
        os << "{}";
        return os;
    }

    os << "{ ";
    for (std::size_t i = 0; i < other.size_; ++i) {
        os << other.data_[i];
        if (i != other.size_ - 1) {
            os << ", ";
        }
    }
    os << " }";

    return os;
}

}  // namespace lab03
