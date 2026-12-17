# MinibusStopSimulation

## Project Description

MinibusStopSimulation is a C++ console application that simulates passenger arrivals and minibus operations between two bus stops.

The simulation tracks passenger queues, minibus arrivals, boarding processes, and waiting times. At the end, it displays statistics for each bus stop and saves the results to a file.

## Main Features

- Simulation of two bus stops.
- Passenger arrival intervals.
- Configurable minibus arrival intervals.
- Adjustable minibus capacity.
- Passenger queue management using FIFO.
- Passenger boarding process.
- Travel time between stops.
- Waiting time calculation.
- Statistics for each bus stop:
  - Total passengers.
  - Boarded passengers.
  - Waiting passengers.
  - Served percentage.
  - Number of minibuses arrived.
  - Maximum queue length.
  - Total and average waiting time.
- Export of simulation statistics to a text file.
- Input validation and exception handling.

## Technologies

- C++
- Object-Oriented Programming (OOP)
- Standard Template Library (STL)
- `std::queue`
- File I/O (`std::ofstream`)
- Exception handling

## Configuration

Before starting the simulation, the user enters the following parameters:

| Parameter | Description |
|---|---|
| Passenger arrival interval | Average interval between passenger arrivals |
| Minibus arrival interval | Average interval between minibus arrivals |
| Simulation duration | Total simulation time |
| Minibus capacity | Maximum number of passengers |
| Travel time between stops | Time required to travel between the two stops |

## Example Output

```text
========== Stop 1 ==========
Total passengers: 3
Boarded passengers: 3
Waiting passengers: 0
Served percentage: 100%
Minibuses arrived: 1
Maximum queue length: 3
Total waiting time: 15 minutes
Average waiting time: 5 minutes

========== Stop 2 ==========
Total passengers: 5
Boarded passengers: 5
Waiting passengers: 0
Served percentage: 100%
Minibuses arrived: 1
Maximum queue length: 5
Total waiting time: 50 minutes
Average waiting time: 10 minutes
```
## Purpose

The purpose of this project is to practice object-oriented programming, STL containers, queue management, file handling, exception handling, and basic time-based simulation in C++.
