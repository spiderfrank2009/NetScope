#pragma once

#include "types.h"

#include <vector>

void enableTerminalColors();

void printBanner();

void printNetworks(
    const std::vector<NetworkInterface>& networks
);

void printScanResults(
    const std::vector<Device>& devices,
    long long duration,
    unsigned totalHosts
);
