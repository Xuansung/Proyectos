# Cheddar simulation and database server
A Qt-based app to simulate a desired number of tasks, visualize the result and the schedulability and save results in a remote server.

## Features
- Supports **Rate Monotonic, Deadline Monotonic, Earliest Deadline First and Least Laxity First**
- Ability to show results of the simulation using a graphic powered by **QCustomPlot**, with the possibility to change the range of the view, change the color of the graphic and hide the desired task
- Algorithm resolution, showing also the schedulability and utilization factor
- **Server** integration with the possibility to save simulations results using **SQLite**, with security implementation to avoid *SQLInjection*
- Filters implementation for if any user wants to filter by date or by minimum of tasks
- Download and view simulation images from the server
- Errors' handling
- No memory leaks verified using **valgrind**
- Server console interface to change transmission port

## Installation
Prerequisites:
- Qt 5.15
- A C++ compiler
- CMake

**Build**
Server interface (in the server folder):
```bash
mkdir build
cd build
cmake ..
make
./SimulationServer
```

Client interface (in client folder):
```bash
mkdir build
cd build
cmake ..
make
./ClientCheddar
```

## How to use
1. If you want to connect to the simulations database, enter server's IP and port, then click connect
2. For adding tasks, input parameters (Period *T*, Capacity *C* and Deadline *D*)
3. Click add task for each task you want
4. Select the scheduling algorithm
5. Click the run button
6. If wanted, go to *Simulation History* tab
7. Use filters functions to select specified simulations and click Apply Filters
8. Select a simulation and click Download image to see the image

## Implementations
- **JSON** based protocol for transmission using requests
- **SQLite** for SQL management on the database, avoiding *SQLInjection*
- Binary **blobs** to store images in the database
- **Atomic** transactions with error's handling
- **Base64** encoding to image transmission through the network

## Files
```/client```: Client's interface files (.cpp, .h, main, icons filder, CMakeLists and customplot files)

```/server```: Server's interface files (.cpp, .h, main and CMakeLists)

```/resources```: Flow diagrams and valgrind memory leaks photos

```/core```: Database and algorithm scheduler files

```/ui```: Interface's ui

## Valgrind
Viewing the photo from the resources folder, memory analysis with Valgrind shows 0 bytes definitely lost in application logic. Minor "possibly lost" reports are associated with Qt's internal loading (SQLite drivers) and system font caching, which are standard behaviors in the Qt framework

## Contributors
- Alba Hidalgo Martín
- Xuan Sun
- Aroa González Quijada
- Juhi Kamal Chatani Mansukhani

Last updated 07 may 2026