
#include "../include/EventLogger.h"

#include <iostream>
#include <fstream>
#include <ctime>
#include <iomanip>

void EventLogger::logEvent(const std::string& message) {

    std::ofstream logFile("data/events.txt", std::ios::app);

    if (!logFile.is_open()) {
        std::cerr << "Error: Unable to open event log file.\n";
        return;
    }

    std::time_t currentTime = std::time(nullptr);
    std::tm* localTime = std::localtime(&currentTime);

    if (localTime == nullptr) {
        std::cerr << "Error: Unable to get current time.\n";
        return;
    }

    logFile << "[" 
            << std::put_time(localTime, "%Y-%m-%d %H:%M:%S")
            << "] "
            << message
            << '\n';

    logFile.close();
}

void EventLogger::viewLogs() const {

    std::ifstream logFile("data/events.txt");

    if (!logFile.is_open()) {
        std::cout << "\nNo event log file found.\n";
        return;
    }

    std::string line;

    std::cout << "\n========== EVENT LOGS ==========\n";

    while (std::getline(logFile, line)) {
        std::cout << line << '\n';
    }

    std::cout << "================================\n";

    logFile.close();
}
