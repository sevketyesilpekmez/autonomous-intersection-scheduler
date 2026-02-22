/**
 * @file IntersectionScheduler.cpp
 * @brief Implementation of IntersectionScheduler class.
 * @author 
 * @date December 2025
 */

#include "IntersectionScheduler.h"
#include <iostream>
#include <iomanip>

IntersectionScheduler::IntersectionScheduler()
    : grantedCount_(0), deniedCount_(0), simulationTime_(0.0) {
    pathMap_ = new HashTable<std::string, LinkedList<std::string>>(16);
    reservations_ = new LinkedList<Reservation>();
    processedVehicles_ = new LinkedList<Vehicle>();
}

IntersectionScheduler::~IntersectionScheduler() {
    delete pathMap_;
    delete reservations_;
    delete processedVehicles_;
}

void IntersectionScheduler::initializePaths() {
    LinkedList<std::string> path;

    path.clear();
    path.pushBack("NW");
    path.pushBack("SW");
    pathMap_->insert("N_to_S", path);

    path.clear();
    path.pushBack("NW");
    path.pushBack("NE");
    pathMap_->insert("N_to_E", path);

    path.clear();
    path.pushBack("NW");
    pathMap_->insert("N_to_W", path);

    path.clear();
    path.pushBack("NE");
    path.pushBack("NW");
    pathMap_->insert("E_to_W", path);

    path.clear();
    path.pushBack("NE");
    path.pushBack("SE");
    pathMap_->insert("E_to_S", path);

    path.clear();
    path.pushBack("NE");
    pathMap_->insert("E_to_N", path);

    path.clear();
    path.pushBack("SE");
    path.pushBack("NE");
    pathMap_->insert("S_to_E", path);

    path.clear();
    path.pushBack("SE");
    path.pushBack("SW");
    pathMap_->insert("S_to_W", path);

    path.clear();
    path.pushBack("SW");
    path.pushBack("NW");
    pathMap_->insert("S_to_N", path);

    path.clear();
    path.pushBack("SW");
    pathMap_->insert("W_to_S", path);

    path.clear();
    path.pushBack("SW");
    path.pushBack("SE");
    pathMap_->insert("W_to_E", path);

    path.clear();
    path.pushBack("NW");
    pathMap_->insert("W_to_N", path);
}

void IntersectionScheduler::addPath(const std::string& key, const LinkedList<std::string>& zones) {
    pathMap_->insert(key, zones);
}

LinkedList<std::string> IntersectionScheduler::getPath(const std::string& entry,
                                                        const std::string& exit) {
    std::string key = entry + "_to_" + exit;

    if (pathMap_->contains(key)) {
        return pathMap_->get(key);
    }

    return LinkedList<std::string>();
}

bool IntersectionScheduler::canSchedule(const Vehicle& vehicle, double startTime) {
    LinkedList<std::string> path = getPath(vehicle.getEntryLane(), vehicle.getExitLane());
    
    if (path.isEmpty()) {
        return false;
    }

    double endTime = startTime + vehicle.getCrossingTime();

    for (auto it = path.begin(); it != path.end(); ++it) {
        std::string zone = *it;

        for (auto resIt = reservations_->begin(); resIt != reservations_->end(); ++resIt) {
            Reservation& res = *resIt;
            if (res.getZone() == zone && res.overlaps(startTime, endTime)) {
                return false;
            }
        }
    }

    return true;
}

void IntersectionScheduler::addReservations(const Vehicle& vehicle, double startTime) {
    LinkedList<std::string> path = getPath(vehicle.getEntryLane(), vehicle.getExitLane());
    double endTime = startTime + vehicle.getCrossingTime();

    for (auto it = path.begin(); it != path.end(); ++it) {
        std::string zone = *it;
        Reservation res(vehicle.getId(), zone, startTime, endTime);
        reservations_->pushBack(res);
    }
}

bool IntersectionScheduler::processVehicle(Vehicle& vehicle) {
    double requestedTime = vehicle.getArrivalTime();

    if (canSchedule(vehicle, requestedTime)) {
        vehicle.grantReservation(requestedTime);
        addReservations(vehicle, requestedTime);
        processedVehicles_->pushBack(vehicle);
        grantedCount_++;
        return true;
    } else {
        double searchTime = requestedTime + 0.1;
        bool found = false;

        for (int i = 0; i < 100; i++) {
            if (canSchedule(vehicle, searchTime)) {
                vehicle.grantReservation(searchTime);
                addReservations(vehicle, searchTime);
                processedVehicles_->pushBack(vehicle);
                grantedCount_++;
                found = true;
                break;
            }
            searchTime += 0.1;
        }

        if (!found) {
            deniedCount_++;
            return false;
        }

        return true;
    }
}

int IntersectionScheduler::getGrantedCount() const {
    return grantedCount_;
}

int IntersectionScheduler::getDeniedCount() const {
    return deniedCount_;
}

const LinkedList<Reservation>* IntersectionScheduler::getReservations() const {
    return reservations_;
}

const LinkedList<Vehicle>* IntersectionScheduler::getProcessedVehicles() const {
    return processedVehicles_;
}

double IntersectionScheduler::calculateThroughput(double simulationTime) const {
    if (simulationTime <= 0) {
        return 0.0;
    }
    return (grantedCount_ / simulationTime) * 60.0;
}

double IntersectionScheduler::getAverageWaitTime() const {
    if (processedVehicles_->isEmpty()) {
        return 0.0;
    }

    double totalWait = 0.0;
    int count = 0;

    for (auto it = processedVehicles_->begin(); it != processedVehicles_->end(); ++it) {
        const Vehicle& v = *it;
        if (v.isGranted()) {
            double wait = v.getStartTime() - v.getArrivalTime();
            totalWait += wait;
            count++;
        }
    }

    return count > 0 ? totalWait / count : 0.0;
}

void IntersectionScheduler::printStatistics() const {
    std::cout << "\n========================================\n";
    std::cout << "    INTERSECTION SCHEDULER STATS\n";
    std::cout << "========================================\n";
    std::cout << "Granted Reservations: " << grantedCount_ << "\n";
    std::cout << "Denied Reservations:  " << deniedCount_ << "\n";
    std::cout << "Total Requests:       " << (grantedCount_ + deniedCount_) << "\n";
    std::cout << "Success Rate:         " << std::fixed << std::setprecision(2)
              << (grantedCount_ * 100.0 / (grantedCount_ + deniedCount_)) << "%\n";
    std::cout << "Average Wait Time:    " << std::fixed << std::setprecision(3)
              << getAverageWaitTime() << " seconds\n";
    std::cout << "Total Reservations:   " << reservations_->getSize() << "\n";
    std::cout << "========================================\n\n";
}
