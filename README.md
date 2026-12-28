# C++ Traffic Intersection Simulator

A terminal-based four-way traffic intersection simulation built in C++ for CSCI 222. Rendered on a 20×20 ASCII grid, it models multi-lane vehicle flow, polymorphic vehicle types, linked-list road segments, and configurable traffic light state cycling.

## Features

* **20×20 ASCII Grid Visualization:** Real-time terminal display showing directional roads, shared center intersection tiles, active vehicles, and traffic signal states.
* **Polymorphic Vehicle Hierarchy:** Uses a base `Vehicle` class with virtual destructors and four derived classes with unique lengths and properties:
  * **Car** (2 links, randomized color)
  * **Bus** (4 links, passenger count and route name)
  * **Motorcycle** (1 link, brand)
  * **Truck** (5 links, randomized color, cargo weight, and destination)
* **Linked Road Architecture:** Four directional `Road` objects backed by `std::list<Place*>` nodes that share pointers at the center intersection for collision-safe crossing.
* **FIFO Vehicle Queues:** Uses `std::queue<Vehicle*>` (`VehicleQueue`) to process vehicle movement from front to back and track total exited vehicles.
* **Traffic Signal State Machine:** Cycles through `GR`, `YR`, `RG`, and `RY` phases with a 6-tick yellow light duration and user-configured green light timings.
* **Memory-Safe Design:** Explicit destructors (`~Road()`, `~VehicleQueue()`, `virtual ~Vehicle()`) verified clean with AddressSanitizer and LeakSanitizer.

## Requirements and Setup

* **Compiler:** `g++` supporting C++17 or newer (tested on Linux / Raspberry Pi OS)
* **Project Files:** Ensure all `.cpp` and `.h` source files are in the same directory (update the compile command below if your main file has a specific name).

## Compiling and Running

1. Open a terminal and navigate to the project directory.
2. Compile the source files using `g++`:
   ```bash
   g++ main.cpp Road.cpp Vehicle.cpp -o main
   ```
3. Run the executable:
   ```bash
   ./main
   ```
4. Follow the interactive prompts to configure your simulation parameters:
   * **Green light durations** (ticks for North/South and East/West green phases)
   * **Vehicle arrival probability** (`1:n` spawn chance per tick)
   * **Total simulation ticks** (number of steps to run)

## Project Structure

* `Vehicle` (`Car`, `Bus`, `Motorcycle`, `Truck`) — Polymorphic vehicle models tracking link length, movement state, and vehicle-specific metadata.
* `Place` — Represents an individual grid cell on a road, encapsulating directional pointers and occupancy state.
* `Road` — Manages a linked sequence of `Place` nodes for a single direction and handles spawning/advancing vehicles.
* `VehicleQueue` — FIFO queue wrapper managing active vehicles on each road and recording exit statistics.
* `TrafficLight` — State machine controlling signal transitions (`GR` → `YR` → `RG` → `RY`) and tick countdowns.
