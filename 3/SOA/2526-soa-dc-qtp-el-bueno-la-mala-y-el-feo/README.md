# 2526-soa-dc-qtp-el-bueno-la-mala-y-el-feo

This project focuses on the implementation and performance analysis of various multithreading strategies to perform statistical operations (Mode, Standard Deviation, and Summation) on a vector of 100 values.   
The goal is to compare "Divide and Conquer" recursion versus "Thread Pool" management in a concurrent environment.


## Computational Strategies

This assignment covers two different approaches for parallelizing tasks:

* **Divide and Conquer (-d VALUE):** A recursive strategy where the workload is split into sub-lists. The `VALUE` parameter determines the depth of the recursion (e.g., 0 for single thread, 1 for two sub-lists, 2 for four sub-lists, etc.).
* **Thread Pool (-p VALUE):** Utilizes a pool of workers (via `QThreadPool` or alternatives) where each task is encapsulated in a `Runnable` object. `VALUE` defines the number of active threads in the pool.

The program also supports Real-Time scheduling policies:
* **-rr**: Round Robin scheduling.
* **-rf**: FIFO (First-In, First-Out) scheduling.

---

## Project Status
[x] Implement Divide and Conquer strategy  
[ ] Implement Thread Pool strategy  
[ ] Real-time scheduling integration  
[ ] Performance data collection  


## Build and Run
Follow these steps to build the program:  
Via command line:
```bash
mkdir build
cd build
cmake ..
make
./MiProyecto [OPTIONS]
```
Via QT (This project was developed in Qt 5):
1. Open project
2. Select CMakeLists.txt
3. Select a kit that uses Qt Version 5

## Authors

Alba Hidalgo Martín     (alu0101619217@ull.edu.es)  
Xuan Sun                (alu0101675411@ull.edu.es)  
Javier Bueno Calzadilla (alu0101627922@ull.edu.es)    
  
Last updated on April 21, 2026
