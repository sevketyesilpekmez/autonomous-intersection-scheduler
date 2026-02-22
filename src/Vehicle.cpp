/**
 * @file Vehicle.cpp
 * @brief Implementation of Vehicle class.
 * @author 
 * @date December 2025
 */

#include "Vehicle.h"

Vehicle::Vehicle(const std::string& id, double arrivalTime, const std::string& entryLane,
                 const std::string& exitLane, double crossingTime)
    : id_(id),
      arrivalTime_(arrivalTime),
      entryLane_(entryLane),
      exitLane_(exitLane),
      crossingTime_(crossingTime),
      granted_(false),
      startTime_(0.0) {}

Vehicle::Vehicle()
    : id_(""),
      arrivalTime_(0.0),
      entryLane_(""),
      exitLane_(""),
      crossingTime_(0.0),
      granted_(false),
      startTime_(0.0) {}

std::string Vehicle::getId() const {
    return id_;
}

double Vehicle::getArrivalTime() const {
    return arrivalTime_;
}

std::string Vehicle::getEntryLane() const {
    return entryLane_;
}

std::string Vehicle::getExitLane() const {
    return exitLane_;
}

double Vehicle::getCrossingTime() const {
    return crossingTime_;
}

bool Vehicle::isGranted() const {
    return granted_;
}

double Vehicle::getStartTime() const {
    return startTime_;
}

void Vehicle::grantReservation(double startTime) {
    granted_ = true;
    startTime_ = startTime;
}

bool Vehicle::operator<(const Vehicle& other) const {
    return arrivalTime_ < other.arrivalTime_;
}

bool Vehicle::operator>(const Vehicle& other) const {
    return arrivalTime_ > other.arrivalTime_;
}
