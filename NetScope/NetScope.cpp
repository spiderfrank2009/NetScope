
#define WIN32_LEAN_AND_MEAN

#include <winsock2.h>

#include "network.h"
#include "scanner.h"
#include "services.h"
#include "terminal.h"

#include <iostream>
#include <chrono>
#include <thread>
#include <algorithm>
#include <cstdint>

int main() {
    WSADATA wsa{};

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        std::cerr << "Failed to initialize Winsock.\n";
        return 1;
    }

    enableTerminalColors();
    printBanner();

    auto interfaces = getInterfaces();

    if (interfaces.empty()) {
        std::cout << "No private IPv4 networks found.\n";
        WSACleanup();
        return 1;
    }

    printNetworks(interfaces);

    std::cout << "\nSelect network (1-" << interfaces.size() << "): ";

    size_t selection = 0;

    if (!(std::cin >> selection) ||
        selection < 1 ||
        selection > interfaces.size()) {
        std::cout << "Invalid selection.\n";
        WSACleanup();
        return 1;
    }

    const auto& network = interfaces[selection - 1];

    if (network.prefix >= 31) {
        std::cout << "Network is too small to scan.\n";
        WSACleanup();
        return 1;
    }

    uint32_t networkAddress = network.ip & network.mask;
    uint32_t broadcast = networkAddress | ~network.mask;

    uint64_t totalHosts =
        static_cast<uint64_t>(broadcast) - networkAddress - 1;

    if (totalHosts > 4094) {
        std::cout << "Network is too large for automatic scanning.\n";
        std::cout << "Maximum supported subnet size is /20.\n";
        WSACleanup();
        return 1;
    }

    std::cout << "\nNetwork: "
        << ipToString(networkAddress)
        << "/" << network.prefix << "\n";

    std::cout << "Scanner: "
        << ipToString(network.ip) << "\n";

    std::cout << "Target range: "
        << ipToString(networkAddress + 1)
        << " - "
        << ipToString(broadcast - 1) << "\n\n";

    auto ports = getPorts();

    unsigned workers = (std::min)(
        64u,
        (std::max)(1u, std::thread::hardware_concurrency())
        );

    std::cout << "Workers: " << workers << "\n";
    std::cout << "Ports per host: " << ports.size() << "\n";
    std::cout << "Targets: " << totalHosts << "\n\n";

    std::cout << "Scanning local network...\n\n";

    auto start = std::chrono::steady_clock::now();

    auto devices = scanNetwork(
        network,
        ports,
        workers,
        180
    );

    auto end = std::chrono::steady_clock::now();

    auto duration =
        std::chrono::duration_cast<std::chrono::seconds>(
            end - start
        ).count();

    printScanResults(
        devices,
        duration,
        static_cast<unsigned>(totalHosts)
    );

    WSACleanup();

    return 0;
}
