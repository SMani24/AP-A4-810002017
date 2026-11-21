#ifndef UTCAB_POINT_H
#define UTCAB_POINT_H

struct Point {
    int x;
    int y;

    long long distanceTo(Point other) const;
};

#endif
