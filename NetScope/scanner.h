#pragma once

#include "types.h"

#include <vector>

std::vector<Device> scanNetwork(
    const NetworkInterface& network,
    const std::vector<int>& ports,
    unsigned workers,
    int timeout = 180
);
