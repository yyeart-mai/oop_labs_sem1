#pragma once

#include <cstddef>

#include "lab04/bank_product.hpp"

namespace lab04 {

class ProductCollection final {
    BankProduct** items_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;

public:
    ProductCollection();
    ProductCollection(const ProductCollection& other);
    ProductCollection(ProductCollection&& other) noexcept;
    ~ProductCollection();
    ProductCollection& operator=(const ProductCollection& other);
    ProductCollection& operator=(ProductCollection&& other) noexcept;

    void Swap(ProductCollection& other) noexcept;

    std::size_t size() const;

    void Add(const BankProduct& product);
    BankProduct& At(std::size_t index);
    const BankProduct& At(std::size_t index) const;
    void RemoveAt(std::size_t index);
    double TotalMetric() const;
};

}  // namespace lab04
