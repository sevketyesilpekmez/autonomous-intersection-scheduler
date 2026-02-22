/**
 * @file Vehicle.h
 * @brief Vehicle representation for intersection crossing.
 * @author 
 * @date December 2025
 */

#pragma once

#include <string>

/**
 * @brief Represents a vehicle approaching the intersection.
 *
 * Stores vehicle information including ID, arrival time,
 * entry/exit lanes, and crossing time.
 */
class Vehicle {
   private:
    std::string id_;
    double arrivalTime_;
    std::string entryLane_;
    std::string exitLane_;
    double crossingTime_;
    bool granted_;
    double startTime_;

   public:
    /**
     * @brief Constructor with vehicle details.
     *
     * @pre arrivalTime >= 0
     * @pre crossingTime > 0
     * @post getId() == id
     * @post getArrivalTime() == arrivalTime
     *
     * @param id Vehicle identifier.
     * @param arrivalTime Time vehicle arrives at intersection.
     * @param entryLane Entry lane (N, S, E, W).
     * @param exitLane Exit lane (N, S, E, W).
     * @param crossingTime Time needed to cross intersection.
     */
    Vehicle(const std::string& id, double arrivalTime, const std::string& entryLane,
            const std::string& exitLane, double crossingTime);

    /**
     * @brief Default constructor.
     */
    Vehicle();

    /**
     * @brief Get vehicle ID.
     *
     * @return Vehicle identifier string.
     */
    std::string getId() const;

    /**
     * @brief Get arrival time.
     *
     * @return Arrival time in seconds.
     */
    double getArrivalTime() const;

    /**
     * @brief Get entry lane.
     *
     * @return Entry lane string.
     */
    std::string getEntryLane() const;

    /**
     * @brief Get exit lane.
     *
     * @return Exit lane string.
     */
    std::string getExitLane() const;

    /**
     * @brief Get crossing time.
     *
     * @return Time to cross in seconds.
     */
    double getCrossingTime() const;

    /**
     * @brief Check if reservation is granted.
     *
     * @return true if granted, false otherwise.
     */
    bool isGranted() const;

    /**
     * @brief Get scheduled start time.
     *
     * @return Start time in seconds.
     */
    double getStartTime() const;

    /**
     * @brief Grant reservation and set start time.
     *
     * @pre !isGranted()
     * @post isGranted() == true
     * @post getStartTime() == startTime
     *
     * @param startTime Scheduled start time.
     */
    void grantReservation(double startTime);

    /**
     * @brief Comparison for priority queue (by arrival time).
     */
    bool operator<(const Vehicle& other) const;

    /**
     * @brief Comparison for priority queue (by arrival time).
     */
    bool operator>(const Vehicle& other) const;
};
