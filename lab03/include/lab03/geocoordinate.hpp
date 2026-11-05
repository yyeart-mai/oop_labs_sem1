#pragma once

#include <iostream>

namespace lab03 {

class GeoCoordinate {
    double latitude_ = 0.0;
    double longitude_ = 0.0;

public:
    GeoCoordinate();
    GeoCoordinate(double latitude, double longitude);

    bool operator==(const GeoCoordinate& other) const;
    bool operator<(const GeoCoordinate& other) const;
    friend std::ostream& operator<<(std::ostream& os, const GeoCoordinate& gc);

    double latitude() const;
    double longitude() const;

    bool is_valid() const;
};

}  // namespace lab03
