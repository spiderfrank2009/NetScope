#define WIN32_LEAN_AND_MEAN

#include <winsock2.h>
#include <ws2tcpip.h>

#include "scanner.h"
#include "network.h"

#include <thread>
#include <mutex>
#include <atomic>
#include <chrono>
#include <algorithm>

static bool checkPort(
    const std::string& ip,
    int port,
    int timeout,
    long& elapsed
) {
    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if (sock == INVALID_SOCKET) {
        return false;
    }

    u_long mode = 1;

    if (ioctlsocket(sock, FIONBIO, &mode) != 0) {
        closesocket(sock);
        return false;
    }

    sockaddr_in address{};

    address.sin_family = AF_INET;
    address.sin_port = htons(static_cast<u_short>(port));

    if (InetPtonA(AF_INET, ip.c_str(), &address.sin_addr) != 1) {
        closesocket(sock);
        return false;
    }

    auto start = std::chrono::steady_clock::now();

    int result = connect(
        sock,
        reinterpret_cast<sockaddr*>(&address),
        sizeof(address)
    );

    bool connected = result == 0;

    if (!connected) {
        int error = WSAGetLastError();

        if (error == WSAEWOULDBLOCK || error == WSAEINPROGRESS) {
            fd_set writeSet;

            FD_ZERO(&writeSet);
            FD_SET(sock, &writeSet);

            timeval tv{};

            tv.tv_sec = timeout / 1000;
            tv.tv_usec = (timeout % 1000) * 1000;

            int ready = select(
                0,
                nullptr,
                &writeSet,
                nullptr,
                &tv
            );

            if (ready > 0) {
                int socketError = 0;
                int length = sizeof(socketError);

                if (getsockopt(
                    sock,
                    SOL_SOCKET,
                    SO_ERROR,
                    reinterpret_cast<char*>(&socketError),
                    &length
                ) == 0 && socketError == 0) {
                    connected = true;
                }
            }
        }
    }

    auto end = std::chrono::steady_clock::now();

    elapsed = std::chrono::duration_cast<
        std::chrono::milliseconds
    >(end - start).count();

    closesocket(sock);

    return connected;
}

static std::string resolveHostname(const std::string& ip) {
    sockaddr_in address{};

    address.sin_family = AF_INET;

    if (InetPtonA(AF_INET, ip.c_str(), &address.sin_addr) != 1) {
        return "Unknown";
    }

    char hostname[NI_MAXHOST]{};

    if (getnameinfo(
        reinterpret_cast<sockaddr*>(&address),
        sizeof(address),
        hostname,
        sizeof(hostname),
        nullptr,
        0,
        NI_NAMEREQD
    ) == 0) {
        return hostname;
    }

    return "Unknown";
}

static Device scanHost(
    uint32_t ip,
    const std::vector<int>& ports,
    int timeout
) {
    Device device;

    device.ip = ipToString(ip);
    device.hostname = "Unknown";

    for (int port : ports) {
        long elapsed = 0;

        if (checkPort(device.ip, port, timeout, elapsed)) {
            device.ports.push_back(port);

            if (device.responseTime < 0 ||
                elapsed < device.responseTime) {
                device.responseTime = elapsed;
            }
        }
    }

    if (!device.ports.empty()) {
        device.hostname = resolveHostname(device.ip);
    }

    return device;
}

std::vector<Device> scanNetwork(
    const NetworkInterface& network,
    const std::vector<int>& ports,
    unsigned workers,
    int timeout
) {
    std::vector<Device> devices;

    uint32_t networkAddress = network.ip & network.mask;
    uint32_t broadcast = networkAddress | ~network.mask;

    std::atomic<uint32_t> nextIP(networkAddress + 1);
    std::mutex devicesMutex;

    uint32_t total = broadcast - networkAddress - 1;

    if (total == 0) {
        return devices;
    }

    workers = (std::max)(
        1u,
        (std::min)(workers, total)
        );

    std::vector<std::thread> threads;

    for (unsigned i = 0; i < workers; i++) {
        threads.emplace_back([&]() {
            while (true) {
                uint32_t ip = nextIP.fetch_add(1);

                if (ip >= broadcast) {
                    break;
                }

                Device device = scanHost(ip, ports, timeout);

                if (!device.ports.empty()) {
                    std::lock_guard<std::mutex> lock(devicesMutex);
                    devices.push_back(std::move(device));
                }
            }
            });
    }

    for (auto& thread : threads) {
        thread.join();
    }

    std::sort(
        devices.begin(),
        devices.end(),
        [](const Device& a, const Device& b) {
            return a.ip < b.ip;
        }
    );

    return devices;
}
