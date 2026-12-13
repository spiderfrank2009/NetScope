#pragma once

#include "types.h"

#include <string>
#include <vector>
#include <cstdint>

std::vector<NetworkInterface> getInterfaces();

std::string ipToString(uint32_t ip);

bool isPrivate(uint32_t ip);
