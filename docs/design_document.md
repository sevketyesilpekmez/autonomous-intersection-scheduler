# Design Document: Autonomous Intersection Scheduler

## 1. Architecture Overview

The system follows a simple modular design with clear separation between components:

```
Main Program (main.cpp)
    ↓
IntersectionScheduler (Core Logic)
    ↓
Custom Data Structures + Domain Objects
    ↓
Console Frontend (Visualization)
```

**Main Components:**
- **Main Program:** Loads JSON data and runs the scheduler
- **IntersectionScheduler:** Processes vehicle requests and manages reservations
- **Data Structures:** LinkedList, PriorityQueue, HashTable (all custom-built)
- **Domain Objects:** Vehicle and Reservation classes
- **Console Frontend:** Displays results and statistics

## 2. Module Descriptions

### Data Structures

**LinkedList<T>**
- Doubly linked list for storing collections
- Used for: reservations, vehicles, and path zones
- Operations: pushBack, pushFront, popBack, popFront, clear

**PriorityQueue<T>**
- Min-heap for priority-based processing
- Used for: scheduling vehicles by arrival time
- Operations: push, pop, top, isEmpty

**HashTable<K,V>**
- Hash table with chaining for collisions
- Used for: storing intersection paths (entry-exit → zones)
- Operations: insert, get, contains, remove

### Domain Classes

**Vehicle**
- Stores vehicle information: ID, arrival time, entry/exit lanes, crossing time
- Tracks reservation status (granted/denied) and start time

**Reservation**
- Represents a time slot reservation for a conflict zone
- Contains: vehicle ID, zone name, start time, end time
- Checks for conflicts with other reservations

**IntersectionScheduler**
- Main logic for processing vehicles
- Manages paths, reservations, and statistics
- Handles conflict detection and time slot allocation

## 3. Data Structure Choices and Rationale

### LinkedList
**Why we chose it:**
- Needed dynamic size for storing an unknown number of items
- Efficient insertion and deletion at the ends
- Simple pointer-based implementation

**Time Complexity:**
- Insert/Delete at ends: O(1)
- Search: O(n)

### PriorityQueue (Min-Heap)
**Why we chose it:**
- Vehicles need to be processed in order of arrival time
- Heap gives us O(log n) insert and extract operations
- Better than sorted list which would be O(n) for insertion

**Time Complexity:**
- Insert: O(log n)
- Extract Min: O(log n)
- Peek: O(1)

### HashTable
**Why we chose it:**
- Need fast lookup of intersection paths by entry-exit combination
- Hash table provides O(1) average case lookup
- Better than linked list (O(n)) or BST (O(log n))

**Time Complexity:**
- Insert/Get/Contains: O(1) average case
- Worst case: O(n) if many collisions

## 4. Algorithm Explanations with Complexity

### processVehicle() Algorithm

**Steps:**
1. Look up the path (entry → exit) in the hash table: **O(1)**
2. Get the list of conflict zones for that path: **O(1)**
3. For each zone in the path: **O(Z)** where Z = number of zones
   - Check all existing reservations for conflicts: **O(R)** where R = number of reservations
4. If conflict found, try finding a later time slot: **O(S)** where S = search attempts
5. If no conflict, create reservations for all zones: **O(Z)**

**Overall Complexity:**
- Best case (no conflicts): **O(Z × R)**
- Worst case (with retries): **O(S × Z × R)**
- For N vehicles total: **O(N² × Z)** because R grows with N

### Conflict Detection

**Steps:**
1. Compare two reservations
2. Check if they use the same zone
3. Check if their time intervals overlap

**Complexity:** **O(1)** per comparison

## 5. Design Decisions and Trade-offs

### Decision 1: First-Come-First-Served Scheduling
**What we did:** Process vehicles in order of arrival, find first available slot

**Why:**
- Simple to implement and understand
- Fair to all vehicles
- Easy to test for correctness

**Trade-off:**
- Not optimal for throughput (could handle more vehicles with smarter batching)
- Doesn't exploit parallelism (right turns and straight paths could go simultaneously)

### Decision 2: Pointer-Based Data Structures
**What we did:** Used Node* pointers for all custom data structures

**Why:**
- Project requirement (no array-based structures allowed)
- Shows understanding of manual memory management
- Dynamic sizing without reallocation

**Trade-off:**
- More memory overhead (pointers)
- No cache locality benefits
- More complex memory management

### Decision 3: Exhaustive Conflict Search
**What we did:** Check every existing reservation for conflicts

**Why:**
- Simple and correct
- Easy to debug and verify
- Good enough for our dataset size

**Trade-off:**
- O(n) search time per vehicle
- Could be optimized with interval trees or spatial indexing
- Doesn't scale well to thousands of vehicles

### Decision 4: Per-Zone Reservations
**What we did:** Create separate reservation for each zone a vehicle crosses

**Why:**
- Fine-grained conflict detection
- Clear tracking of which zone is occupied when
- Easier to debug conflicts

**Trade-off:**
- More reservation objects to manage
- More memory used
- Could batch entire path into one reservation

### Decision 5: Simple JSON Parser
**What we did:** Basic string parsing without external libraries

**Why:**
- Avoids external dependencies
- Sufficient for our data format
- Keeps project self-contained

**Trade-off:**
- Limited error handling
- Not robust to malformed JSON
- Could use nlohmann/json library for production

---

**End of Design Document**
