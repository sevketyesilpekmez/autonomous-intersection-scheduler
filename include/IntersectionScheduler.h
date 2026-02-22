/**
 * @file IntersectionScheduler.h
 * @brief Main scheduler for autonomous intersection management.
 * @author 
 * @date December 2025
 */

#pragma once

#include <string>
#include "HashTable.h"
#include "LinkedList.h"
#include "PriorityQueue.h"
#include "Reservation.h"
#include "Vehicle.h"

/**
 * @brief Manages vehicle reservations at an autonomous intersection.
 *
 * The scheduler processes vehicle requests, detects conflicts,
 * and grants reservations while ensuring zero collisions.
 */
class IntersectionScheduler {
   private:
    HashTable<std::string, LinkedList<std::string>>* pathMap_;
    LinkedList<Reservation>* reservations_;
    LinkedList<Vehicle>* processedVehicles_;
    int grantedCount_;
    int deniedCount_;
    double simulationTime_;

    /**
     * @brief Get path (zones) for entry-exit combination.
     *
     * @param entry Entry lane.
     * @param exit Exit lane.
     * @return List of zones in the path.
     */
    LinkedList<std::string> getPath(const std::string& entry, const std::string& exit);

    /**
     * @brief Check if vehicle can be scheduled at given time.
     *
     * @param vehicle Vehicle to check.
     * @param startTime Proposed start time.
     * @return true if no conflicts, false otherwise.
     */
    bool canSchedule(const Vehicle& vehicle, double startTime);

    /**
     * @brief Add reservations for vehicle.
     *
     * @pre canSchedule(vehicle, startTime) == true
     * @post Reservations added for all zones in path
     *
     * @param vehicle Vehicle to schedule.
     * @param startTime Start time for crossing.
     */
    void addReservations(const Vehicle& vehicle, double startTime);

   public:
    /**
     * @brief Constructor.
     *
     * @post isEmpty() == true
     * @post getGrantedCount() == 0
     */
    IntersectionScheduler();

    /**
     * @brief Destructor.
     *
     * @post All memory freed.
     */
    ~IntersectionScheduler();

    /**
     * @brief Initialize intersection geometry and paths.
     *
     * Sets up the mapping from entry-exit combinations to conflict zones.
     *
     * @post Path map is populated.
     */
    void initializePaths();

    /**
     * @brief Add a path mapping.
     *
     * @param key Path key (e.g., "N_to_S").
     * @param zones List of zones in the path.
     */
    void addPath(const std::string& key, const LinkedList<std::string>& zones);

    /**
     * @brief Process a vehicle reservation request.
     *
     * Checks for conflicts and either grants or denies the request.
     * If denied, vehicle must retry later.
     *
     * @pre vehicle.getArrivalTime() >= 0
     * @post vehicle is processed (granted or denied)
     *
     * @param vehicle Vehicle requesting reservation.
     * @return true if granted, false if denied.
     */
    bool processVehicle(Vehicle& vehicle);

    /**
     * @brief Get number of granted reservations.
     *
     * @return Count of granted vehicles.
     */
    int getGrantedCount() const;

    /**
     * @brief Get number of denied reservations.
     *
     * @return Count of denied vehicles.
     */
    int getDeniedCount() const;

    /**
     * @brief Get all reservations.
     *
     * @return List of all reservations.
     */
    const LinkedList<Reservation>* getReservations() const;

    /**
     * @brief Get all processed vehicles.
     *
     * @return List of processed vehicles.
     */
    const LinkedList<Vehicle>* getProcessedVehicles() const;

    /**
     * @brief Calculate throughput (vehicles per minute).
     *
     * @pre simulationTime > 0
     *
     * @param simulationTime Total simulation time in seconds.
     * @return Throughput in vehicles per minute.
     */
    double calculateThroughput(double simulationTime) const;

    /**
     * @brief Get average wait time.
     *
     * @return Average wait time in seconds.
     */
    double getAverageWaitTime() const;

    /**
     * @brief Print statistics.
     */
    void printStatistics() const;
};
