
#ifndef DEVICE_MANAGER_H
#define DEVICE_MANAGER_H

#include <vector>
#include <string>

#include "NetworkDevice.h"
#include "DeviceStorage.h"
#include "EventLogger.h"

class DeviceManager {
private:
    std::vector<NetworkDevice> devices;

    DeviceStorage storage;
    EventLogger logger;

    // Input validation
    int getInteger(const std::string& message);
    bool isValidIP(const std::string& ip) const;
    bool isValidText(const std::string& value) const;

    // Device operations
    void addDevice();
    void viewDevices() const;
    void searchDevice() const;
    void updateDeviceStatus();
    void removeDevice();

    // Monitoring
    void showMonitoringSummary() const;

public:
    // Constructor
    DeviceManager();

    // Start the application
    void run();
};

#endif
