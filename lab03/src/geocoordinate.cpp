#include "lab03/geocoordinate.hpp"

#include <cmath>
#include <iostream>

namespace lab03 {

GeoCoordinate::GeoCoordinate() = default;

GeoCoordinate::GeoCoordinate(double latitude, double longitude) : latitude_(latitude), longitude_(longitude) {}

double GeoCoordinate::latitude() const {
    return latitude_;
}

double GeoCoordinate::longitude() const {
    return longitude_;
}

bool GeoCoordinate::is_valid() const {
    return std::isfinite(latitude_) && std::isfinite(longitude_);
}

bool GeoCoordinate::operator==(const GeoCoordinate& other) const {
    return latitude_ == other.latitude_ && longitude_ == other.longitude_;
}

bool GeoCoordinate::operator<(const GeoCoordinate& other) const {
    if (latitude_ != other.latitude_) {
        return latitude_ < other.latitude_;
    }
    return longitude_ < other.longitude_;
}

std::ostream& operator<<(std::ostream& os, const GeoCoordinate& gc) {
    return os << '(' << gc.latitude_ << ", " << gc.longitude_ << ')';
}

}  // namespace lab03
