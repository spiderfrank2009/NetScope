
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

#include <winsock2.h>
#include <ws2tcpip.h>
#include <iphlpapi.h>
#include <windows.h>

#include "network.h"

#include <vector>
#include <cstdint>
#include <string>

std::string ipToString(uint32_t ip) {
    IN_ADDR address{};
    address.S_un.S_addr = htonl(ip);

    char buffer[INET_ADDRSTRLEN]{};

    if (!InetNtopA(AF_INET, &address, buffer, sizeof(buffer))) {
        return "0.0.0.0";
    }

    return buffer;
}

bool isPrivate(uint32_t ip) {
    return (ip >> 24) == 10 ||
        (ip >> 20) == 0xAC1 ||
        (ip >> 16) == 0xC0A8;
}

static std::string wideToString(const wchar_t* value) {
    if (!value) {
        return "Unknown";
    }

    int size = WideCharToMultiByte(
        CP_UTF8,
        0,
        value,
        -1,
        nullptr,
        0,
        nullptr,
        nullptr
    );

    if (size <= 1) {
        return "Unknown";
    }

    std::string result(static_cast<size_t>(size), '\0');

    WideCharToMultiByte(
        CP_UTF8,
        0,
        value,
        -1,
        &result[0],
        size,
        nullptr,
        nullptr
    );

    result.pop_back();

    return result;
}

std::vector<NetworkInterface> getInterfaces() {
    std::vector<NetworkInterface> interfaces;

    ULONG size = 15000;
    std::vector<unsigned char> buffer(size);

    ULONG result = GetAdaptersAddresses(
        AF_INET,
        GAA_FLAG_SKIP_ANYCAST |
        GAA_FLAG_SKIP_MULTICAST |
        GAA_FLAG_SKIP_DNS_SERVER,
        nullptr,
        reinterpret_cast<IP_ADAPTER_ADDRESSES*>(buffer.data()),
        &size
    );

    if (result == ERROR_BUFFER_OVERFLOW) {
        buffer.resize(size);

        result = GetAdaptersAddresses(
            AF_INET,
            GAA_FLAG_SKIP_ANYCAST |
            GAA_FLAG_SKIP_MULTICAST |
            GAA_FLAG_SKIP_DNS_SERVER,
            nullptr,
            reinterpret_cast<IP_ADAPTER_ADDRESSES*>(buffer.data()),
            &size
        );
    }

    if (result != NO_ERROR) {
        return interfaces;
    }

    auto* adapter =
        reinterpret_cast<IP_ADAPTER_ADDRESSES*>(buffer.data());

    for (; adapter; adapter = adapter->Next) {
        if (adapter->OperStatus != IfOperStatusUp ||
            adapter->IfType == IF_TYPE_SOFTWARE_LOOPBACK) {
            continue;
        }

        for (auto* address = adapter->FirstUnicastAddress;
            address;
            address = address->Next) {

            if (!address->Address.lpSockaddr ||
                address->Address.lpSockaddr->sa_family != AF_INET) {
                continue;
            }

            auto* ipv4 = reinterpret_cast<sockaddr_in*>(
                address->Address.lpSockaddr
                );

            uint32_t ip = ntohl(ipv4->sin_addr.s_addr);
            unsigned prefix = address->OnLinkPrefixLength;

            if (!isPrivate(ip) || prefix > 32) {
                continue;
            }

            uint32_t mask = prefix == 0
                ? 0
                : (0xFFFFFFFFu << (32 - prefix));

            NetworkInterface network;

            network.name = wideToString(adapter->FriendlyName);
            network.ip = ip;
            network.mask = mask;
            network.prefix = prefix;

            interfaces.push_back(network);
        }
    }

    return interfaces;
}
