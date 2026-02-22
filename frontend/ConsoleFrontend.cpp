/**
 * @file ConsoleFrontend.cpp
 * @brief Implementation of ConsoleFrontend class.
 * @author 
 * @date December 2025
 */

#include "ConsoleFrontend.h"
#include <iostream>
#include <iomanip>

#ifdef _WIN32
#include <windows.h>
#else
#include <cstdlib>
#endif

ConsoleFrontend::ConsoleFrontend(IntersectionScheduler* scheduler)
    : scheduler_(scheduler), width_(60), height_(20) {}

void ConsoleFrontend::displayIntersection() {
    std::cout << "\n";
    std::cout << "         INTERSECTION LAYOUT\n";
    std::cout << "    ================================\n";
    std::cout << "                NORTH\n";
    std::cout << "                  |\n";
    std::cout << "                  v\n";
    std::cout << "    WEST <===  [+NW+][+NE+]  ===> EAST\n";
    std::cout << "                  |\n";
    std::cout << "               [+SW+][+SE+]\n";
    std::cout << "                  |\n";
    std::cout << "                  v\n";
    std::cout << "                SOUTH\n";
    std::cout << "    ================================\n\n";
}

void ConsoleFrontend::displayVehicles(const LinkedList<Vehicle>& vehicles) {
    std::cout << "\n";
    drawBox("VEHICLE SCHEDULE", 70);
    
    std::cout << std::left << std::setw(8) << "ID"
              << std::setw(8) << "Arrival"
              << std::setw(10) << "Entry"
              << std::setw(10) << "Exit"
              << std::setw(10) << "Cross(s)"
              << std::setw(10) << "Status"
              << std::setw(10) << "Start(s)" << "\n";
    std::cout << std::string(70, '-') << "\n";

    for (auto it = vehicles.begin(); it != vehicles.end(); ++it) {
        const Vehicle& v = *it;
        std::cout << std::left << std::setw(8) << v.getId()
                  << std::setw(8) << std::fixed << std::setprecision(1) << v.getArrivalTime()
                  << std::setw(10) << v.getEntryLane()
                  << std::setw(10) << v.getExitLane()
                  << std::setw(10) << v.getCrossingTime()
                  << std::setw(10) << (v.isGranted() ? "GRANTED" : "DENIED")
                  << std::setw(10) << (v.isGranted() ? std::to_string(v.getStartTime()) : "-")
                  << "\n";
    }
    
    std::cout << std::string(70, '-') << "\n";
}

void ConsoleFrontend::displayStats() {
    std::cout << "\n";
    drawBox("STATISTICS", 50);
    
    std::cout << "Granted:         " << scheduler_->getGrantedCount() << "\n";
    std::cout << "Denied:          " << scheduler_->getDeniedCount() << "\n";
    std::cout << "Average Wait:    " << std::fixed << std::setprecision(2)
              << scheduler_->getAverageWaitTime() << " seconds\n";
    std::cout << "Throughput:      " << std::fixed << std::setprecision(2)
              << scheduler_->calculateThroughput(60.0) << " vehicles/min\n";
    
    std::cout << std::string(50, '=') << "\n\n";
}

void ConsoleFrontend::clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void ConsoleFrontend::drawBox(const std::string& title, int width) {
    std::cout << std::string(width, '=') << "\n";
    std::cout << " " << title << "\n";
    std::cout << std::string(width, '=') << "\n";
}
