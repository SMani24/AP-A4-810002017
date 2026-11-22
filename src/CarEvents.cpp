#include "UTCab.h"

CarEventStatus UTCab::checkCarStatus(int carId, CarStatus requiredStatus) const {
    if (cars.count(carId) == 0) {
        return CarNotFound;
    }
    if (cars.at(carId).getStatus() != requiredStatus) {
        return WrongCarStatus;
    }
    return EventAccepted;
}

CarEventResult UTCab::carArrivalOrigin(int carId) {
    const CarEventStatus status = checkCarStatus(carId, CarStatus::ToOrigin);
    if (status != EventAccepted) {
        return {status, {}};
    }

    Car& car = cars.at(carId);
    car.arriveAtOrigin(trips.at(car.getTripId()).origin);
    return {EventAccepted, {}};
}

CarEventResult UTCab::carArrivalDestination(int carId) {
    const CarEventStatus status = checkCarStatus(carId, CarStatus::ToDestination);
    if (status != EventAccepted) {
        return {status, {}};
    }

    Car& car = cars.at(carId);
    const int tripId = car.getTripId();
    const Trip& trip = trips.at(tripId);
    car.arriveAtDestination(trip.destination);
    users.at(trip.username).finishTrip(trip.fare);
    trips.erase(tripId);

    if (car.getStatus() == CarStatus::Idle) {
        return {EventAccepted, matchWaitingTrips()};
    }
    return {EventAccepted, {}};
}

CarEventResult UTCab::carArrivalStation(int carId) {
    const CarEventStatus status = checkCarStatus(carId, CarStatus::ToStation);
    if (status != EventAccepted) {
        return {status, {}};
    }

    Car& car = cars.at(carId);
    ChargingStation& station = stations.at(car.getReservedStationId());
    car.arriveAtStation(station.getPosition());
    station.occupyPort(carId);
    return {EventAccepted, {}};
}

CarEventResult UTCab::carFullyCharged(int carId) {
    const CarEventStatus status = checkCarStatus(carId, CarStatus::Charging);
    if (status != EventAccepted) {
        return {status, {}};
    }

    Car& car = cars.at(carId);
    stations.at(car.getReservedStationId()).releasePort(carId);
    car.finishCharging();
    return {EventAccepted, matchWaitingTrips()};
}
