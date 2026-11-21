#ifndef UTCAB_CAR_H
#define UTCAB_CAR_H

#include "Point.h"

#include <string>
#include <utility>

class Car {
public:
    Car(std::string model, Point position, int battery, int consumption)
        : model(std::move(model)), position(position),
          battery(battery), consumption(consumption) {}

private:
    std::string model;
    Point position;
    int battery;
    int consumption;
};

#endif
