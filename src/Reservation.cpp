/**
 * @file Reservation.cpp
 * @brief Implementation of Reservation class.
 * @author 
 * @date December 2025
 */

#include "Reservation.h"
#include <algorithm>

Reservation::Reservation(const std::string& vehicleId, const std::string& zone, double startTime,
                         double endTime)
    : vehicleId_(vehicleId), zone_(zone), startTime_(startTime), endTime_(endTime) {}

Reservation::Reservation() : vehicleId_(""), zone_(""), startTime_(0.0), endTime_(0.0) {}

std::string Reservation::getVehicleId() const {
    return vehicleId_;
}

std::string Reservation::getZone() const {
    return zone_;
}

double Reservation::getStartTime() const {
    return startTime_;
}

double Reservation::getEndTime() const {
    return endTime_;
}

bool Reservation::conflictsWith(const Reservation& other) const {
    if (zone_ != other.zone_) {
        return false;
    }

    return overlaps(other.startTime_, other.endTime_);
}

bool Reservation::overlaps(double otherStart, double otherEnd) const {
    return !(endTime_ <= otherStart || startTime_ >= otherEnd);
}
