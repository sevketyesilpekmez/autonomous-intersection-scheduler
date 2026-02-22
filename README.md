# Autonomous Intersection Scheduler

**CSE211 Data Structures Term Project**  
**Project ID:** PROJ-12  
**Yeditepe University - Fall 2025-2026**

## Project Overview

This project implements an autonomous intersection management system that coordinates vehicle crossings without traditional traffic lights. Vehicles communicate with the intersection controller to reserve time slots, preventing collisions while minimizing wait times.

## Group Information

- **Course:** CSE211 Data Structures
- **Instructor:** Batuhan Edgüer
- **Project:** PROJ-12 - Autonomous Intersection Scheduler
- **Academic Year:** 2025-2026 Fall Semester

## Features

- **Custom Data Structures:** Implemented from scratch using pointers
  - Doubly Linked List for storing reservations and vehicles
  - Binary Min-Heap Priority Queue for scheduling
  - Hash Table with chaining for conflict zone management
  
- **Conflict Detection:** Real-time zone occupancy checking
- **Smart Scheduling:** First-available time slot allocation
- **Console Visualization:** Text-based intersection display
- **Comprehensive Testing:** Unit, integration, and edge case tests
- **Memory Safety:** No memory leaks (verified with testing)

## Build Instructions

### Prerequisites

- **Compiler:** g++ or clang++ with C++17 support
- **Build Tool:** make
- **OS:** Windows (MinGW/MSYS2) or Linux

### Building the Project

```bash
# Extract the project
cd autonomous-intersection-scheduler

# Build the main program
make

# Build and run tests
make test

# Build and run the program
make run

# Clean build artifacts
make clean
```

### Build Targets

| Target | Description |
|--------|-------------|
| `make` | Build the main executable |
| `make run` | Build and execute the program |
| `make test` | Build and run test suite |
| `make clean` | Remove build artifacts |
| `make format` | Format code with clang-format |
| `make docs` | Generate Doxygen documentation |

## Usage

### Running with Default Data

```bash
./build/bin/scheduler
```

### Running with Custom Data

```bash
./build/bin/scheduler data/input_large.json
```

### Command Line Options

```bash
./build/bin/scheduler [options] [input_file]

Options:
  -h, --help     Show help message
```

## Project Structure

```
autonomous-intersection-scheduler/
├── include/               # Header files
│   ├── LinkedList.h      # Custom doubly linked list
│   ├── PriorityQueue.h   # Custom min-heap priority queue
│   ├── HashTable.h       # Custom hash table with chaining
│   ├── Vehicle.h         # Vehicle data structure
│   ├── Reservation.h     # Reservation/time slot
│   └── IntersectionScheduler.h  # Main scheduler
├── src/                  # Source files
│   ├── Vehicle.cpp
│   ├── Reservation.cpp
│   ├── IntersectionScheduler.cpp
│   └── main.cpp          # Entry point
├── tests/                # Test suite
│   └── test_main.cpp     # Unit and integration tests
├── data/                 # Input data files
│   ├── input_default.json
│   ├── input_small.json
│   ├── input_large.json
│   ├── edge_case_empty.json
│   ├── edge_case_single.json
│   └── edge_case_conflict.json
├── frontend/             # Console UI
│   ├── ConsoleFrontend.h
│   └── ConsoleFrontend.cpp
├── docs/                 # Documentation
│   └── uml/             # UML diagrams
├── Makefile             # Build system
├── .clang-format        # Code formatting config
└── README.md            # This file
```

## Data Structures Used

### 1. Doubly Linked List (LinkedList<T>)

**Purpose:** Store reservations, vehicles, and path zones  
**Implementation:** Pointer-based with Node* structure  
**Why:** Dynamic size, efficient insertion/deletion, no array overhead

**Complexity:**
- Insert/Delete: O(1) at ends
- Search: O(n)
- Memory: O(n)

### 2. Binary Min-Heap (PriorityQueue<T>)

**Purpose:** Process vehicles by arrival time priority  
**Implementation:** Pointer-based binary tree with parent/child pointers  
**Why:** Efficient priority-based scheduling, O(log n) operations

**Complexity:**
- Insert: O(log n)
- Extract Min: O(log n)
- Peek: O(1)

### 3. Hash Table (HashTable<K,V>)

**Purpose:** Map entry-exit paths to conflict zones, fast conflict checking  
**Implementation:** Separate chaining with linked lists  
**Why:** O(1) average lookup for path resolution and zone queries

**Complexity:**
- Insert/Search/Delete: O(1) average
- Worst case: O(n) with poor hash function
- Space: O(n + m) where m = capacity

## Algorithm Explanation

### Reservation Processing

1. **Vehicle Arrival:** Vehicle sends request with entry/exit lanes and arrival time
2. **Path Lookup:** System retrieves conflict zones for the requested path
3. **Conflict Detection:** Check if any zone is occupied during the crossing time window
4. **Scheduling:**
   - If no conflict: Grant reservation at arrival time
   - If conflict: Search for next available time slot (up to 10 seconds ahead)
   - If no slot found: Deny reservation (vehicle must retry)
5. **Reservation Recording:** Store zone-time reservations for future conflict checks

### Time Complexity

- **Per Vehicle Processing:** O(Z × R) where Z = zones in path, R = existing reservations
- **Total Processing:** O(N × Z × R) for N vehicles
- **With Optimization:** Can be improved to O(N × Z × log R) using sorted time slots

## Test Data

The `data/` directory contains multiple test scenarios:

### Test Files

| File | Description | Vehicles |
|------|-------------|----------|
| `input_default.json` | Basic test case | 4 |
| `input_small.json` | Small dataset | 2 |
| `input_large.json` | Stress test | 20 |
| `edge_case_empty.json` | No vehicles | 0 |
| `edge_case_single.json` | Single vehicle | 1 |
| `edge_case_conflict.json` | Simultaneous arrivals | 4 |

### Input Format

```json
{
    "intersection": {
        "zones": ["NW", "NE", "SW", "SE"],
        "paths": {
            "N_to_S": ["NW", "SW"],
            "N_to_E": ["NW", "NE"]
        }
    },
    "vehicles": [
        {
            "id": "V1",
            "arrival_time": 0.0,
            "entry": "N",
            "exit": "S",
            "crossing_time": 2.0
        }
    ],
    "simulation": {"duration_seconds": 60}
}
```

## Testing

### Test Coverage

- **Unit Tests:** All custom data structures tested independently
- **Integration Tests:** Scheduler with multiple vehicles
- **Edge Cases:** Empty input, single vehicle, conflicts
- **Memory Tests:** No leaks detected

### Running Tests

```bash
# Run all tests
make test

# Expected output:
# ========================================
#     RUNNING TEST SUITE
# ========================================
# 
# Running: LinkedList Tests ... PASSED
# Running: PriorityQueue Tests ... PASSED
# Running: HashTable Tests ... PASSED
# Running: Vehicle Tests ... PASSED
# Running: Reservation Tests ... PASSED
# Running: IntersectionScheduler Tests ... PASSED
# 
# ========================================
# TEST RESULTS
# ========================================
# Passed: 6
# Failed: 0
# Total:  6
# ========================================
```

## Known Limitations

1. **Simple Conflict Detection:** Uses linear search through reservations (can be optimized with interval tree)
2. **Fixed Retry Window:** Only searches 10 seconds ahead for alternative slots
3. **No Priority Levels:** All vehicles treated equally (no emergency vehicle support yet)
4. **Static Intersection:** Zone configuration is hardcoded for 4-way intersection
5. **JSON Parser:** Simple custom parser, limited error handling

## Design Decisions

### Why Pointer-Based Structures?

- **Requirement:** Project mandates no array-based implementations
- **Flexibility:** Dynamic memory allocation for variable-size data
- **Practice:** Demonstrates manual memory management skills

### Why Not STL Containers?

- **Educational Purpose:** Project requirement to implement from scratch
- **Learning:** Deep understanding of data structure internals
- **Allowed:** Only `std::string`, I/O streams, and smart pointers

### Scheduling Strategy

- **First-Come-First-Served (FCFS):** Simple, fair, deterministic
- **Alternative Considered:** Batch scheduling for parallel non-conflicting paths
- **Trade-off:** FCFS is easier to verify correctness, but may have lower throughput

## Future Enhancements

- [ ] Interval tree for faster conflict detection O(log n + k)
- [ ] Priority-based scheduling for emergency vehicles
- [ ] Parallel path exploitation (right turns + straight through)
- [ ] Adaptive zone granularity based on traffic
- [ ] Web-based visualization frontend
- [ ] Real-time simulation with animated display

## Documentation

- **Code Documentation:** Doxygen format with `@brief`, `@param`, `@return`, `@pre`, `@post`
- **UML Diagrams:** Located in `docs/uml/`
- **API Reference:** Generate with `make docs` (requires Doxygen)

## References

- CSE211 Data Structures Course Materials
- Project Specification Document (PROJ-12)
- "Introduction to Algorithms" (CLRS) - Heap and Hash Table implementations
- Autonomous Intersection Management research papers