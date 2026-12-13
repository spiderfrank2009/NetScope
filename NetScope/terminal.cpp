
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

#include <windows.h>

#include "terminal.h"
#include "network.h"
#include "services.h"

#include <iostream>
#include <iomanip>
#include <string>

namespace Color {
    const std::string reset = "\033[0m";
    const std::string green = "\033[32m";
    const std::string yellow = "\033[33m";
    const std::string cyan = "\033[36m";
    const std::string gray = "\033[90m";
    const std::string bold = "\033[1m";
}

void enableTerminalColors() {
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;

    if (GetConsoleMode(console, &mode)) {
        SetConsoleMode(
            console,
            mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING
        );
    }
}

void printBanner() {
    std::cout << Color::cyan << Color::bold;

    std::cout << R"(
 _   _      _   ____
| \ | | ___| |_|  _ \ ___  ___ ___  ___  _ __   ___
|  \| |/ _ \ __| |_) / _ \/ __/ __|/ _ \| '_ \ / _ \
| |\  |  __/ |_|  _ <  __/\__ \__ \ (_) | |_) |  __/
|_| \_|\___|\__|_| \_\___||___/___/\___/| .__/ \___|
                                         |_|
)";

    std::cout << Color::reset;
    std::cout << Color::gray
        << "Network Discovery & Diagnostics"
        << Color::reset << "\n\n";
}

void printNetworks(const std::vector<NetworkInterface>& networks) {
    std::cout << Color::bold << "Available networks\n"
        << Color::reset;

    for (size_t i = 0; i < networks.size(); i++) {
        std::cout << "  [" << i + 1 << "] "
            << networks[i].name << " - "
            << ipToString(networks[i].ip) << "/"
            << networks[i].prefix << "\n";
    }
}

void printScanResults(
    const std::vector<Device>& devices,
    long long duration,
    unsigned totalHosts
) {
    std::cout << "\n" << Color::bold
        << "Scan Results"
        << Color::reset << "\n";

    std::cout << Color::gray
        << "---------------------------------------------\n"
        << Color::reset;

    std::cout << "Devices discovered: "
        << Color::green << devices.size()
        << Color::reset << "\n";

    std::cout << "Scan duration: " << duration << " seconds\n";
    std::cout << "Hosts scanned: " << totalHosts << "\n\n";

    std::cout << Color::bold
        << "Discovered devices:\n"
        << Color::reset;

    if (devices.empty()) {
        std::cout << Color::yellow
            << "No devices with accessible scanned TCP ports found.\n"
            << Color::reset;
    }

    for (const auto& device : devices) {
        std::cout << "\n" << Color::cyan
            << device.ip << Color::reset
            << " - " << device.hostname << "\n";

        std::cout << "  Response: "
            << device.responseTime << " ms\n";

        for (int port : device.ports) {
            std::cout << "  "
                << Color::green << "[OPEN] "
                << Color::reset
                << std::setw(6) << port
                << " " << getService(port) << "\n";
        }
    }

    std::cout << "\n" << Color::gray
        << "NetScope - Network Discovery Tool"
        << Color::reset << "\n";
}
