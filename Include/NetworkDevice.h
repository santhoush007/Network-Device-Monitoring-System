
#ifndef NETWORK_DEVICE_H
#define NETWORK_DEVICE_H

#include <string>

enum class DeviceStatus {
    Online,
    Offline
};

class NetworkDevice {
private:
    int deviceID;
    std::string deviceName;
    std::string ipAddress;
    std::string deviceType;
    DeviceStatus status;

public:
    // Constructor
    NetworkDevice(
        int id,
        const std::string& name,
        const std::string& ip,
        const std::string& type,
        DeviceStatus deviceStatus
    );

    // Getter methods
    int getDeviceID() const;
    std::string getDeviceName() const;
    std::string getIPAddress() const;
    std::string getDeviceType() const;
    DeviceStatus getStatus() const;

    // Setter method
    void setStatus(DeviceStatus newStatus);

    // Utility methods
    std::string getStatusText() const;
    void displayDevice() const;
};

#endif
