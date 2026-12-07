
#include "../include/DeviceStorage.h"

#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>

bool DeviceStorage::saveDevices(
    const std::vector<NetworkDevice>& devices
) const {

    std::ofstream file("data/devices.txt");

    if (!file.is_open()) {
        std::cerr << "Error: Unable to save device data.\n";
        return false;
    }

    for (const NetworkDevice& device : devices) {

        file << device.getDeviceID() << "|"
             << device.getDeviceName() << "|"
             << device.getIPAddress() << "|"
             << device.getDeviceType() << "|"
             << device.getStatusText() << "\n";
    }

    if (!file.good()) {
        std::cerr << "Error: Failed while writing device data.\n";
        return false;
    }

    return true;
}

std::vector<NetworkDevice> DeviceStorage::loadDevices() const {

    std::vector<NetworkDevice> devices;

    std::ifstream file("data/devices.txt");

    if (!file.is_open()) {
        // No saved file yet; start with an empty device list.
        return devices;
    }

    std::string line;

    while (std::getline(file, line)) {

        std::stringstream stream(line);

        std::string idText;
        std::string name;
        std::string ip;
        std::string type;
        std::string statusText;

        if (!std::getline(stream, idText, '|') ||
            !std::getline(stream, name, '|') ||
            !std::getline(stream, ip, '|') ||
            !std::getline(stream, type, '|') ||
            !std::getline(stream, statusText)) {

            std::cerr << "Warning: Skipping invalid device record.\n";
            continue;
        }

        try {
            int id = std::stoi(idText);

            if (id <= 0 || name.empty() || ip.empty() || type.empty()) {
                continue;
            }

            DeviceStatus status;

            if (statusText == "Online") {
                status = DeviceStatus::Online;
            }
            else if (statusText == "Offline") {
                status = DeviceStatus::Offline;
            }
            else {
                continue;
            }

            bool duplicate = false;

            for (const NetworkDevice& existing : devices) {
                if (existing.getDeviceID() == id) {
                    duplicate = true;
                    break;
                }
            }

            if (!duplicate) {
                devices.emplace_back(id, name, ip, type, status);
            }
        }
        catch (const std::exception&) {
            std::cerr << "Warning: Invalid device ID found in file.\n";
        }
    }

    return devices;
}
