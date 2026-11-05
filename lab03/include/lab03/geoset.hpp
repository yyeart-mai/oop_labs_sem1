#pragma once

#include <cstddef>
#include <iostream>

#include "lab03/geocoordinate.hpp"

namespace lab03 {

class GeoCoordinateSet {
    GeoCoordinate* data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;

    std::size_t FindPosition(const GeoCoordinate& coordinate) const;
    void AddCapacity(std::size_t required);
    void AppendSorted(const GeoCoordinate& coordinate);

public:
    GeoCoordinateSet();
    GeoCoordinateSet(const GeoCoordinateSet& other);
    ~GeoCoordinateSet();
    GeoCoordinateSet(GeoCoordinateSet&& other) noexcept;

    GeoCoordinateSet& operator=(const GeoCoordinateSet& other);
    GeoCoordinateSet& operator=(GeoCoordinateSet&& other) noexcept;

    void swap(GeoCoordinateSet& other) noexcept;

    std::size_t size() const;
    bool empty() const;
    bool contains(const GeoCoordinate& coordinate) const;
    bool operator()(const GeoCoordinate& coordinate) const;
    bool add(const GeoCoordinate& coordinate);
    bool remove(const GeoCoordinate& coordinate);

    GeoCoordinateSet& operator+=(const GeoCoordinate& coordinate);
    GeoCoordinateSet& operator-=(const GeoCoordinate& coordinate);

    GeoCoordinateSet operator|(const GeoCoordinateSet& other) const;
    GeoCoordinateSet operator&(const GeoCoordinateSet& other) const;
    GeoCoordinateSet operator-(const GeoCoordinateSet& other) const;
    bool operator<=(const GeoCoordinateSet& other) const;
    bool operator==(const GeoCoordinateSet& other) const;
    bool operator!=(const GeoCoordinateSet& other) const;

    friend std::ostream& operator<<(std::ostream& os, const GeoCoordinateSet& gcs);
};

}  // namespace lab03
