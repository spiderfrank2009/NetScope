#pragma once

#include <string>
#include <vector>
#include <cstdint>

struct NetworkInterface {
    std::string name;
    uint32_t ip = 0;
    uint32_t mask = 0;
    unsigned prefix = 0;
};

struct Device {
    std::string ip;
    std::string hostname;
    std::vector<int> ports;
    long responseTime = -1;
};
