
#ifndef EVENT_LOGGER_H
#define EVENT_LOGGER_H

#include <string>

class EventLogger {
public:
    // Record an event in the log file
    void logEvent(const std::string& message);

    // Display previously recorded events
    void viewLogs() const;
};

#endif
