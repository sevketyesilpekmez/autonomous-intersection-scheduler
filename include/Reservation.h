/**
 * @file Reservation.h
 * @brief Reservation for zone occupancy at a time interval.
 * @author 
 * @date December 2025
 */

#pragma once

#include <string>

/**
 * @brief Represents a time slot reservation for a conflict zone.
 *
 * A reservation associates a vehicle with a zone and time interval.
 * Used to track which zones are occupied at which times.
 */
class Reservation {
   private:
    std::string vehicleId_;
    std::string zone_;
    double startTime_;
    double endTime_;

   public:
    /**
     * @brief Constructor with reservation details.
     *
     * @pre startTime >= 0
     * @pre endTime > startTime
     * @post getVehicleId() == vehicleId
     * @post getZone() == zone
     *
     * @param vehicleId ID of vehicle making reservation.
     * @param zone Conflict zone being reserved.
     * @param startTime Start of time interval.
     * @param endTime End of time interval.
     */
    Reservation(const std::string& vehicleId, const std::string& zone, double startTime,
                double endTime);

    /**
     * @brief Default constructor.
     */
    Reservation();

    /**
     * @brief Get vehicle ID.
     *
     * @return Vehicle identifier.
     */
    std::string getVehicleId() const;

    /**
     * @brief Get zone.
     *
     * @return Conflict zone name.
     */
    std::string getZone() const;

    /**
     * @brief Get start time.
     *
     * @return Start time in seconds.
     */
    double getStartTime() const;

    /**
     * @brief Get end time.
     *
     * @return End time in seconds.
     */
    double getEndTime() const;

    /**
     * @brief Check if two reservations conflict.
     *
     * Two reservations conflict if they occupy the same zone
     * and their time intervals overlap.
     *
     * @param other Other reservation to check.
     * @return true if conflict exists, false otherwise.
     */
    bool conflictsWith(const Reservation& other) const;

    /**
     * @brief Check if time intervals overlap.
     *
     * @param otherStart Start time of other interval.
     * @param otherEnd End time of other interval.
     * @return true if overlap, false otherwise.
     */
    bool overlaps(double otherStart, double otherEnd) const;
};
