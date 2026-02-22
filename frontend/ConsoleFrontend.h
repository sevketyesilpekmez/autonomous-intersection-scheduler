/**
 * @file ConsoleFrontend.h
 * @brief Console-based visualization for intersection scheduler.
 * @author 
 * @date December 2025
 */

#pragma once

#include <string>
#include "IntersectionScheduler.h"
#include "LinkedList.h"
#include "Vehicle.h"

/**
 * @brief Text-based UI for visualizing intersection activity.
 *
 * Provides a simple console interface showing vehicle movements
 * and reservation status in real-time.
 */
class ConsoleFrontend {
   private:
    IntersectionScheduler* scheduler_;
    int width_;
    int height_;

   public:
    /**
     * @brief Constructor.
     *
     * @param scheduler Pointer to scheduler instance.
     */
    explicit ConsoleFrontend(IntersectionScheduler* scheduler);

    /**
     * @brief Display intersection grid.
     */
    void displayIntersection();

    /**
     * @brief Display vehicle list.
     *
     * @param vehicles List of vehicles to display.
     */
    void displayVehicles(const LinkedList<Vehicle>& vehicles);

    /**
     * @brief Display statistics.
     */
    void displayStats();

    /**
     * @brief Clear screen (platform-independent).
     */
    void clearScreen();

    /**
     * @brief Draw box with title.
     *
     * @param title Box title.
     * @param width Box width.
     */
    void drawBox(const std::string& title, int width);
};
