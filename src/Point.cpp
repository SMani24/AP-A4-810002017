#include "Point.h"

#include <cstdlib>

using namespace std;

long long Point::distanceTo(Point other) const {
    return abs(static_cast<long long>(x) - other.x)
        + abs(static_cast<long long>(y) - other.y);
}
