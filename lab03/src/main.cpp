#include <iostream>
#include <utility>

#include "lab03/geoset.hpp"

int main() {
    const lab03::GeoCoordinate paris{48.86, 2.35};
    const lab03::GeoCoordinate london{51.51, -0.13};
    const lab03::GeoCoordinate moscow{55.75, 37.62};
    const lab03::GeoCoordinate tokyo{35.68, 139.69};

    lab03::GeoCoordinateSet first;
    first += moscow;
    first += paris;
    first += london;

    lab03::GeoCoordinateSet second;
    second += tokyo;
    second += paris;

    std::cout << std::boolalpha;
    std::cout << "A = " << first << '\n';
    std::cout << "B = " << second << '\n';
    std::cout << "Paris in A: " << first.contains(paris) << '\n';
    std::cout << "London in A via operator(): " << first(london) << '\n';
    std::cout << "Add Paris again: " << first.add(paris) << '\n';

    const lab03::GeoCoordinateSet united = first | second;
    const lab03::GeoCoordinateSet common = first & second;
    const lab03::GeoCoordinateSet difference = first - second;

    std::cout << "A | B = " << united << '\n';
    std::cout << "A & B = " << common << '\n';
    std::cout << "A - B = " << difference << '\n';
    std::cout << "A & B is a subset of A: " << (common <= first) << '\n';

    lab03::GeoCoordinateSet copy(first);
    copy -= moscow;
    std::cout << "A after changing its copy = " << first << '\n';
    std::cout << "Copy after removing Moscow = " << copy << '\n';

    lab03::GeoCoordinateSet moved(std::move(copy));
    std::cout << "Moved copy = " << moved << '\n';
    std::cout << "Source after move = " << copy << '\n';

    return 0;
}
