/**
 * @file test_main.cpp
 * @brief Test suite for Autonomous Intersection Scheduler.
 * @author 
 * @date December 2025
 */

#include <cassert>
#include <iostream>
#include "HashTable.h"
#include "IntersectionScheduler.h"
#include "LinkedList.h"
#include "PriorityQueue.h"
#include "Reservation.h"
#include "Vehicle.h"

void testLinkedList();
void testPriorityQueue();
void testHashTable();
void testVehicle();
void testReservation();
void testIntersectionScheduler();

int passedTests = 0;
int failedTests = 0;

void runTest(const char* testName, void (*testFunc)()) {
    std::cout << "Running: " << testName << " ... ";
    try {
        testFunc();
        std::cout << "PASSED\n";
        passedTests++;
    } catch (const std::exception& e) {
        std::cout << "FAILED: " << e.what() << "\n";
        failedTests++;
    }
}

int main() {
    std::cout << "========================================\n";
    std::cout << "    RUNNING TEST SUITE\n";
    std::cout << "========================================\n\n";

    try {
        runTest("LinkedList Tests", testLinkedList);
        runTest("PriorityQueue Tests", testPriorityQueue);
        runTest("HashTable Tests", testHashTable);
        runTest("Vehicle Tests", testVehicle);
        runTest("Reservation Tests", testReservation);
        runTest("IntersectionScheduler Tests", testIntersectionScheduler);
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << "\n";
        return 1;
    } catch (...) {
        std::cerr << "Unknown fatal error occurred\n";
        return 1;
    }

    std::cout << "\n========================================\n";
    std::cout << "TEST RESULTS\n";
    std::cout << "========================================\n";
    std::cout << "Passed: " << passedTests << "\n";
    std::cout << "Failed: " << failedTests << "\n";
    std::cout << "Total:  " << (passedTests + failedTests) << "\n";
    std::cout << "========================================\n";

    return failedTests == 0 ? 0 : 1;
}

void testLinkedList() {
    LinkedList<int> list;

    assert(list.isEmpty());
    assert(list.getSize() == 0);

    list.pushBack(10);
    assert(!list.isEmpty());
    assert(list.getSize() == 1);
    assert(list.front() == 10);
    assert(list.back() == 10);

    list.pushBack(20);
    list.pushBack(30);
    assert(list.getSize() == 3);
    assert(list.front() == 10);
    assert(list.back() == 30);

    list.pushFront(5);
    assert(list.front() == 5);
    assert(list.getSize() == 4);

    list.popFront();
    assert(list.front() == 10);
    assert(list.getSize() == 3);

    list.popBack();
    assert(list.back() == 20);
    assert(list.getSize() == 2);

    list.clear();
    assert(list.isEmpty());
    assert(list.getSize() == 0);
}

void testPriorityQueue() {
    PriorityQueue<int> pq;

    assert(pq.isEmpty());
    assert(pq.getSize() == 0);

    // Test with single element
    pq.push(10);
    assert(!pq.isEmpty());
    assert(pq.getSize() == 1);
    assert(pq.top() == 10);

    pq.pop();
    assert(pq.isEmpty());
    assert(pq.getSize() == 0);

    // Test with two elements
    pq.push(20);
    pq.push(10);
    assert(pq.getSize() == 2);
    assert(pq.top() == 10);

    pq.clear();
    assert(pq.isEmpty());
}

void testHashTable() {
    HashTable<std::string, int> table;

    assert(table.isEmpty());
    assert(table.getSize() == 0);

    table.insert("one", 1);
    table.insert("two", 2);
    table.insert("three", 3);

    assert(!table.isEmpty());
    assert(table.getSize() == 3);
    assert(table.contains("one"));
    assert(table.contains("two"));
    assert(table.contains("three"));
    assert(!table.contains("four"));

    assert(table.get("one") == 1);
    assert(table.get("two") == 2);
    assert(table.get("three") == 3);

    table.insert("two", 22);
    assert(table.get("two") == 22);

    table.remove("one");
    assert(!table.contains("one"));
    assert(table.getSize() == 2);

    table.clear();
    assert(table.isEmpty());
}

void testVehicle() {
    Vehicle v1("V1", 0.0, "N", "S", 2.0);

    assert(v1.getId() == "V1");
    assert(v1.getArrivalTime() == 0.0);
    assert(v1.getEntryLane() == "N");
    assert(v1.getExitLane() == "S");
    assert(v1.getCrossingTime() == 2.0);
    assert(!v1.isGranted());

    v1.grantReservation(1.0);
    assert(v1.isGranted());
    assert(v1.getStartTime() == 1.0);

    Vehicle v2("V2", 1.0, "E", "W", 2.5);
    assert(v1 < v2);
    assert(v2 > v1);
}

void testReservation() {
    Reservation r1("V1", "NW", 0.0, 2.0);

    assert(r1.getVehicleId() == "V1");
    assert(r1.getZone() == "NW");
    assert(r1.getStartTime() == 0.0);
    assert(r1.getEndTime() == 2.0);

    Reservation r2("V2", "NW", 1.0, 3.0);
    assert(r1.conflictsWith(r2));

    Reservation r3("V3", "NE", 0.0, 2.0);
    assert(!r1.conflictsWith(r3));

    Reservation r4("V4", "NW", 2.0, 4.0);
    assert(!r1.conflictsWith(r4));

    assert(r1.overlaps(1.0, 3.0));
    assert(!r1.overlaps(2.0, 4.0));
    assert(!r1.overlaps(-2.0, 0.0));
}

void testIntersectionScheduler() {
    IntersectionScheduler scheduler;
    scheduler.initializePaths();

    assert(scheduler.getGrantedCount() == 0);
    assert(scheduler.getDeniedCount() == 0);

    Vehicle v1("V1", 0.0, "N", "S", 2.0);
    assert(scheduler.processVehicle(v1));
    assert(scheduler.getGrantedCount() == 1);

    Vehicle v2("V2", 0.5, "E", "W", 2.0);
    scheduler.processVehicle(v2);

    Vehicle v3("V3", 3.0, "S", "N", 2.0);
    assert(scheduler.processVehicle(v3));

    assert(scheduler.getGrantedCount() >= 2);
    assert(scheduler.getAverageWaitTime() >= 0.0);

    double throughput = scheduler.calculateThroughput(60.0);
    assert(throughput >= 0.0);
}
