# Network Device Monitoring and Management Simulator

## Project Overview

A console-based C++17 application that simulates network device monitoring and management. It allows users to register, view, search, update, and remove network devices while maintaining device records and event logs.

## Features

- Add and manage network devices
- View all registered devices
- Search devices using Device ID
- Update Online/Offline status
- Remove registered devices
- Monitor network health percentage
- Display offline device alerts
- Save and load device records using file handling
- Maintain timestamped event logs
- Validate user input and IPv4 addresses

## Technologies Used

- C++17
- Object-Oriented Programming
- Standard Template Library (STL)
- Vector and Iterators
- File Handling
- Exception Handling
- Input Validation

## How to Compile

Make sure you have a C++17-compatible compiler installed.

From the project root directory, run:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp src/NetworkDevice.cpp src/DeviceManager.cpp src/DeviceStorage.cpp src/EventLogger.cpp -o NetworkDeviceMonitor
```

## How to Run

On Windows:

```bash
.\NetworkDeviceMonitor.exe
```

On Linux:

```bash
./NetworkDeviceMonitor
```

Run the program from the project root directory so that the `data` folder is found correctly.

## Concepts Demonstrated

- Classes and Objects
- Encapsulation
- Constructors and Methods
- Enumerations
- Vectors and Iterators
- Linear Search
- File Input and Output
- Exception Handling
- Input Validation
- Modular C++ Programming

## Project Limitation

This application is a network management simulator. Device status is entered and updated by the user. It does not currently establish connections to physical network devices or perform real-time network connectivity checks.