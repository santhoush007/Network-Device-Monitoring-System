
#include "../include/NetworkDevice.h"

#include <iostream>

// Constructor
NetworkDevice::NetworkDevice(
    int id,
    const std::string& name,
    const std::string& ip,
    const std::string& type,
    DeviceStatus deviceStatus
) {
    deviceID = id;
    deviceName = name;
    ipAddress = ip;
    deviceType = type;
    status = deviceStatus;
}

// Getter methods
int NetworkDevice::getDeviceID() const {
    return deviceID;
}

std::string NetworkDevice::getDeviceName() const {
    return deviceName;
}

std::string NetworkDevice::getIPAddress() const {
    return ipAddress;
}

std::string NetworkDevice::getDeviceType() const {
    return deviceType;
}

DeviceStatus NetworkDevice::getStatus() const {
    return status;
}

// Setter method
void NetworkDevice::setStatus(DeviceStatus newStatus) {
    status = newStatus;
}

// Convert status into readable text
std::string NetworkDevice::getStatusText() const {
    if (status == DeviceStatus::Online) {
        return "Online";
    }

    return "Offline";
}

// Display device information
void NetworkDevice::displayDevice() const {
    std::cout << "\nDevice ID   : " << deviceID;
    std::cout << "\nDevice Name : " << deviceName;
    std::cout << "\nIP Address  : " << ipAddress;
    std::cout << "\nDevice Type : " << deviceType;
    std::cout << "\nStatus      : " << getStatusText();
    std::cout << "\n-----------------------------\n";
}
