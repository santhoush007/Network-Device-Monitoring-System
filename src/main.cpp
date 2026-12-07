
#include "../include/DeviceManager.h"

#include <iostream>

int main() {

    try {
        DeviceManager manager;

        manager.run();
    }
    catch (const std::exception& error) {
        std::cerr << "\nApplication Error: "
                  << error.what() << '\n';

        return 1;
    }
    catch (...) {
        std::cerr << "\nAn unexpected error occurred.\n";

        return 1;
    }

    return 0;
}
