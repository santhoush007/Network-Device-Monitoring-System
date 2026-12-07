
#ifndef DEVICE_STORAGE_H
#define DEVICE_STORAGE_H

#include <vector>
#include <string>
#include "NetworkDevice.h"

class DeviceStorage {
public:
    // Save all devices into a file
    bool saveDevices(const std::vector<NetworkDevice>& devices) const;

    // Load saved devices from a file
    std::vector<NetworkDevice> loadDevices() const;
};

#endif
