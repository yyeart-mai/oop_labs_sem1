#include "lab04/product_collection.hpp"

#include <cstddef>
#include <stdexcept>
#include <utility>

namespace lab04 {

ProductCollection::ProductCollection() = default;

ProductCollection::ProductCollection(const ProductCollection& other) : ProductCollection() {
    for (std::size_t i = 0; i < other.size_; ++i) {
        Add(*other.items_[i]);
    }
}

void ProductCollection::Swap(ProductCollection& other) noexcept {
    std::swap(items_, other.items_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

ProductCollection& ProductCollection::operator=(const ProductCollection& other) {
    ProductCollection temp(other);
    Swap(temp);
    return *this;
}

ProductCollection::ProductCollection(ProductCollection&& other) noexcept {
    Swap(other);
}

ProductCollection& ProductCollection::operator=(ProductCollection&& other) noexcept {
    ProductCollection temp(std::move(other));
    Swap(temp);
    return *this;
}

std::size_t ProductCollection::size() const {
    return size_;
}

ProductCollection::~ProductCollection() {
    for (std::size_t i = 0; i < size_; ++i) {
        delete items_[i];
    }

    delete[] items_;
}

void ProductCollection::Add(const BankProduct& product) {
    if (size_ == capacity_) {
        const std::size_t new_cap = capacity_ == 0 ? 1 : capacity_ * 2;
        BankProduct** new_items = new BankProduct*[new_cap];
        for (std::size_t i = 0; i < size_; ++i) {
            new_items[i] = items_[i];
        }

        delete[] items_;
        items_ = new_items;
        capacity_ = new_cap;
    }

    items_[size_] = product.Clone();
    ++size_;
}

BankProduct& ProductCollection::At(std::size_t index) {
    if (index >= size_) {
        throw std::out_of_range("index overflow");
    }

    return *items_[index];
}

const BankProduct& ProductCollection::At(std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("index overflow");
    }

    return *items_[index];
}

void ProductCollection::RemoveAt(std::size_t index) {
    if (index >= size_) {
        throw std::out_of_range("index overflow");
    }

    delete items_[index];

    for (std::size_t i = index; i < size_ - 1; ++i) {
        items_[i] = items_[i + 1];
    }
    items_[--size_] = nullptr;
}

double ProductCollection::TotalMetric() const {
    double total_metric{};

    for (std::size_t i = 0; i < size_; ++i) {
        total_metric += items_[i]->metric();
    }

    return total_metric;
}

}  // namespace lab04
