/**
 * @file main.cpp
 * @brief Main entry point for Autonomous Intersection Scheduler.
 * @author 
 * @date December 2025
 */

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "IntersectionScheduler.h"
#include "Vehicle.h"

/**
 * @brief Simple JSON parser for vehicle data.
 *
 * @param filename Path to JSON input file.
 * @param scheduler Scheduler to add vehicles to.
 */
void loadVehiclesFromJSON(const std::string& filename, IntersectionScheduler& scheduler,
                          LinkedList<Vehicle>& vehicles);

/**
 * @brief Display program usage information.
 */
void printUsage(const char* programName);

/**
 * @brief Display welcome banner.
 */
void printBanner();

int main(int argc, char* argv[]) {
    std::cout << "Starting program...\n" << std::flush;
    
    try {
        printBanner();

        std::string inputFile = "data/input_default.json";

        if (argc > 1) {
            std::string arg = argv[1];
            if (arg == "-h" || arg == "--help") {
                printUsage(argv[0]);
                return 0;
            }
            inputFile = argv[1];
        }

        std::cout << "Loading data from: " << inputFile << "\n\n";

        IntersectionScheduler scheduler;
        scheduler.initializePaths();

        LinkedList<Vehicle> vehicles;

        try {
            loadVehiclesFromJSON(inputFile, scheduler, vehicles);
        } catch (const std::exception& e) {
            std::cerr << "Error loading data: " << e.what() << "\n";
            return 1;
        }

        std::cout << "Processing " << vehicles.getSize() << " vehicles...\n\n";

        for (auto it = vehicles.begin(); it != vehicles.end(); ++it) {
            Vehicle v = *it;
            bool granted = scheduler.processVehicle(v);

            if (granted) {
                std::cout << "[GRANTED] Vehicle " << v.getId() << " | Entry: " << v.getEntryLane()
                          << " -> Exit: " << v.getExitLane() << " | Arrival: " << v.getArrivalTime()
                          << "s | Start: " << v.getStartTime() << "s | Wait: "
                          << (v.getStartTime() - v.getArrivalTime()) << "s\n";
            } else {
                std::cout << "[DENIED]  Vehicle " << v.getId() << " | Entry: " << v.getEntryLane()
                          << " -> Exit: " << v.getExitLane()
                          << " | Arrival: " << v.getArrivalTime() << "s (retry later)\n";
            }
        }

        scheduler.printStatistics();

        double simulationTime = 60.0;
        std::cout << "Throughput: " << scheduler.calculateThroughput(simulationTime)
                  << " vehicles/minute\n\n";

        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << "\n";
        return 1;
    } catch (...) {
        std::cerr << "Unknown fatal error\n";
        return 1;
    }
}

void loadVehiclesFromJSON(const std::string& filename, IntersectionScheduler& /* scheduler */,
                          LinkedList<Vehicle>& vehicles) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }

    std::string line;
    bool inVehicles = false;

    while (std::getline(file, line)) {
        if (line.find("\"vehicles\"") != std::string::npos) {
            inVehicles = true;
            continue;
        }

        if (inVehicles && line.find("}") != std::string::npos &&
            line.find("]") != std::string::npos) {
            break;
        }

        if (inVehicles && line.find("\"id\"") != std::string::npos) {
            std::string id, entry, exit;
            double arrivalTime = 0.0, crossingTime = 0.0;

            size_t idPos = line.find("\"id\":");
            if (idPos != std::string::npos) {
                size_t start = line.find("\"", idPos + 5) + 1;
                size_t end = line.find("\"", start);
                id = line.substr(start, end - start);
            }

            std::getline(file, line);
            size_t arrivalPos = line.find("\"arrival_time\":");
            if (arrivalPos != std::string::npos) {
                size_t start = line.find(":", arrivalPos) + 1;
                std::string value = line.substr(start);
                arrivalTime = std::stod(value);
            }

            std::getline(file, line);
            size_t entryPos = line.find("\"entry\":");
            if (entryPos != std::string::npos) {
                size_t start = line.find("\"", entryPos + 8) + 1;
                size_t end = line.find("\"", start);
                entry = line.substr(start, end - start);
            }

            std::getline(file, line);
            size_t exitPos = line.find("\"exit\":");
            if (exitPos != std::string::npos) {
                size_t start = line.find("\"", exitPos + 7) + 1;
                size_t end = line.find("\"", start);
                exit = line.substr(start, end - start);
            }

            std::getline(file, line);
            size_t crossingPos = line.find("\"crossing_time\":");
            if (crossingPos != std::string::npos) {
                size_t start = line.find(":", crossingPos) + 1;
                std::string value = line.substr(start);
                crossingTime = std::stod(value);
            }

            Vehicle v(id, arrivalTime, entry, exit, crossingTime);
            vehicles.pushBack(v);
        }
    }

    file.close();
}

void printUsage(const char* programName) {
    std::cout << "Usage: " << programName << " [options] [input_file]\n";
    std::cout << "\nOptions:\n";
    std::cout << "  -h, --help     Show this help message\n";
    std::cout << "\nDefault input: data/input_default.json\n";
    std::cout << "\nExamples:\n";
    std::cout << "  " << programName << "                         # Use default input\n";
    std::cout << "  " << programName << " data/input_large.json   # Use specific file\n";
}

void printBanner() {
    std::cout << "========================================\n";
    std::cout << "  AUTONOMOUS INTERSECTION SCHEDULER\n";
    std::cout << "  CSE211 Data Structures Project\n";
    std::cout << "========================================\n\n";
}
