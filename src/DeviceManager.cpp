
#include "../include/DeviceManager.h"

#include <iostream>
#include <limits>
#include <sstream>
#include <cctype>

// Constructor: Load saved devices when application starts
DeviceManager::DeviceManager() {
    devices = storage.loadDevices();

    std::cout << "\nNetwork Device Monitoring System\n";
    std::cout << devices.size() << " device(s) loaded successfully.\n";
}

// Read and validate integer input
int DeviceManager::getInteger(const std::string& message) {
    int value;

    while (true) {
        std::cout << message;

        if (std::cin >> value) {
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            return value;
        }

        std::cout << "Invalid input! Please enter a number.\n";

        if (std::cin.eof()) {
            return -1;
        }

        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );
    }
}

// Validate IPv4 address
bool DeviceManager::isValidIP(const std::string& ip) const {

    if (ip.empty()) {
        return false;
    }

    std::stringstream stream(ip);
    std::string part;
    int count = 0;

    while (std::getline(stream, part, '.')) {
        if (part.empty() || part.size() > 3) {
            return false;
        }

        for (char ch : part) {
            if (!std::isdigit(static_cast<unsigned char>(ch))) {
                return false;
            }
        }

        int octet;

        try {
            octet = std::stoi(part);
        }
        catch (...) {
            return false;
        }

        if (octet < 0 || octet > 255) {
            return false;
        }

        count++;
    }

    return count == 4 && ip.back() != '.';
}

// Validate text fields
bool DeviceManager::isValidText(const std::string& value) const {
    return !value.empty()
        && value.find_first_not_of(" \t") != std::string::npos
        && value.find('|') == std::string::npos;
}

// Add a new network device
void DeviceManager::addDevice() {
    std::cout << "\n========== ADD DEVICE ==========\n";

    int id = getInteger("Enter Device ID: ");

    if (id <= 0) {
        std::cout << "Device ID must be positive.\n";
        return;
    }

    for (const NetworkDevice& device : devices) {
        if (device.getDeviceID() == id) {
            std::cout << "Device ID already exists!\n";
            return;
        }
    }

    std::string name, ip, type;

    std::cout << "Enter Device Name: ";
    std::getline(std::cin, name);

    if (!isValidText(name)) {
        std::cout << "Invalid device name.\n";
        return;
    }

    std::cout << "Enter IP Address: ";
    std::getline(std::cin, ip);

    if (!isValidIP(ip)) {
        std::cout << "Invalid IPv4 address!\n";
        return;
    }

    std::cout << "Enter Device Type (Router/Switch/Server/Firewall): ";
    std::getline(std::cin, type);

    if (!isValidText(type)) {
        std::cout << "Invalid device type.\n";
        return;
    }

    int choice = getInteger("Enter Status (1. Online  2. Offline): ");

    if (choice != 1 && choice != 2) {
        std::cout << "Invalid status choice.\n";
        return;
    }

    DeviceStatus status =
        (choice == 1) ? DeviceStatus::Online : DeviceStatus::Offline;

    devices.emplace_back(id, name, ip, type, status);

    if (!storage.saveDevices(devices)) {
        devices.pop_back();
        std::cout << "Device was not added because saving failed.\n";
        return;
    }

    logger.logEvent("Device " + std::to_string(id) + " added successfully.");

    std::cout << "\nDevice added successfully!\n";
}

// Display all devices
void DeviceManager::viewDevices() const {
    std::cout << "\n========== NETWORK DEVICES ==========\n";

    if (devices.empty()) {
        std::cout << "No devices available.\n";
        return;
    }

    for (const NetworkDevice& device : devices) {
        device.displayDevice();
    }
}

// Search for a device by ID
void DeviceManager::searchDevice() const {
    std::cout << "\n========== SEARCH DEVICE ==========\n";

    int id = const_cast<DeviceManager*>(this)->getInteger(
        "Enter Device ID to search: "
    );

    for (const NetworkDevice& device : devices) {
        if (device.getDeviceID() == id) {
            std::cout << "\nDevice found!\n";
            device.displayDevice();
            return;
        }
    }

    std::cout << "Device not found.\n";
}

// Update device status
void DeviceManager::updateDeviceStatus() {
    std::cout << "\n========== UPDATE DEVICE STATUS ==========\n";

    int id = getInteger("Enter Device ID: ");

    for (NetworkDevice& device : devices) {
        if (device.getDeviceID() == id) {

            std::cout << "Current Status: "
                      << device.getStatusText() << '\n';

            std::cout << "1. Online\n";
            std::cout << "2. Offline\n";

            int choice = getInteger("Select new status: ");

            if (choice != 1 && choice != 2) {
                std::cout << "Invalid choice.\n";
                return;
            }

            DeviceStatus newStatus =
                (choice == 1) ? DeviceStatus::Online : DeviceStatus::Offline;

            if (device.getStatus() == newStatus) {
                std::cout << "Device already has that status.\n";
                return;
            }

            device.setStatus(newStatus);

            if (!storage.saveDevices(devices)) {
                std::cout << "Could not save the status update.\n";
                return;
            }

            logger.logEvent(
                "Device " + std::to_string(id) +
                " status changed to " + device.getStatusText()
            );

            std::cout << "Device status updated successfully!\n";
            return;
        }
    }

    std::cout << "Device not found.\n";
}

// Remove a device
void DeviceManager::removeDevice() {
    std::cout << "\n========== REMOVE DEVICE ==========\n";

    int id = getInteger("Enter Device ID to remove: ");

    for (auto it = devices.begin(); it != devices.end(); ++it) {
        if (it->getDeviceID() == id) {

            NetworkDevice removedDevice = *it;
            devices.erase(it);

            if (!storage.saveDevices(devices)) {
                devices.push_back(removedDevice);
                std::cout << "Could not save removal. Device restored.\n";
                return;
            }

            logger.logEvent(
                "Device " + std::to_string(id) + " removed."
            );

            std::cout << "Device removed successfully!\n";
            return;
        }
    }

    std::cout << "Device not found.\n";
}

// Display network monitoring summary
void DeviceManager::showMonitoringSummary() const {
    int onlineCount = 0;
    int offlineCount = 0;

    for (const NetworkDevice& device : devices) {
        if (device.getStatus() == DeviceStatus::Online) {
            onlineCount++;
        }
        else {
            offlineCount++;
        }
    }

    int total = static_cast<int>(devices.size());

    double healthPercentage = 0.0;

    if (total > 0) {
        healthPercentage =
            (static_cast<double>(onlineCount) / total) * 100.0;
    }

    std::cout << "\n========== MONITORING SUMMARY ==========\n";
    std::cout << "Total Devices  : " << total << '\n';
    std::cout << "Online Devices : " << onlineCount << '\n';
    std::cout << "Offline Devices: " << offlineCount << '\n';
    std::cout << "Network Health : " << healthPercentage << "%\n";

    if (offlineCount > 0) {
        std::cout << "\nWARNING: Some devices are offline!\n";

        for (const NetworkDevice& device : devices) {
            if (device.getStatus() == DeviceStatus::Offline) {
                std::cout << "Alert: " << device.getDeviceName()
                          << " (ID: " << device.getDeviceID()
                          << ") is Offline.\n";
            }
        }
    }
    else if (total > 0) {
        std::cout << "\nAll devices are online.\n";
    }
}

// Main application menu
void DeviceManager::run() {
    int choice;

    do {
        std::cout << "\n========== NETWORK DEVICE MONITOR ==========\n";
        std::cout << "1. Add Device\n";
        std::cout << "2. View All Devices\n";
        std::cout << "3. Search Device\n";
        std::cout << "4. Update Device Status\n";
        std::cout << "5. Remove Device\n";
        std::cout << "6. Monitoring Summary\n";
        std::cout << "7. View Event Logs\n";
        std::cout << "8. Exit\n";

        choice = getInteger("Enter your choice: ");

        switch (choice) {
            case 1:
                addDevice();
                break;

            case 2:
                viewDevices();
                break;

            case 3:
                searchDevice();
                break;

            case 4:
                updateDeviceStatus();
                break;

            case 5:
                removeDevice();
                break;

            case 6:
                showMonitoringSummary();
                break;

            case 7:
                logger.viewLogs();
                break;

            case 8:
                std::cout << "\nExiting Network Device Monitor...\n";
                break;

            default:
                std::cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 8 && choice != -1);

    storage.saveDevices(devices);
}
