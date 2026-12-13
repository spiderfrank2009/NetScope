
# NetScope

A lightweight C++ network discovery and diagnostics tool for Windows.

NetScope scans local IPv4 networks to discover devices, identify accessible TCP ports, resolve hostnames, and provide basic network information.

## Features

- **Network Discovery** - Automatically detects available local IPv4 networks.
- **Device Scanning** - Scans devices across a selected local subnet.
- **IP Detection** - Identifies discovered devices and their IPv4 addresses.
- **Hostname Resolution** - Attempts reverse DNS lookups for discovered devices.
- **Port Scanning** - Checks commonly used TCP ports for accessible services.
- **Service Identification** - Identifies services associated with discovered open ports.
- **Multithreading** - Uses multiple worker threads to speed up scanning.
- **Response Timing** - Measures TCP connection response times.
- **Terminal Interface** - Displays results using colored terminal output.

## Preview

```text
NetScope
Network Discovery & Diagnostics

Available networks
  [1] Ethernet - 192.168.1.77/24

Select network (1-1): 1

Network: 192.168.1.0/24
Scanner: 192.168.1.77

Scanning local network...

[+] 192.168.1.1     router.local    Open ports: 80, 443
[+] 192.168.1.100   desktop.local   Open ports: 445, 3389

Scan Results
---------------------------------------------
Devices discovered: 2
Hosts scanned: 254
```

## Requirements

- Windows 10 or Windows 11
- Visual Studio 2022 or compatible MSVC compiler
- C++17 or newer
- Windows SDK
- Winsock 2

## Installation

### Clone the repository

```bash
git clone https://github.com/spiderfrank2009/NetScope.git
cd NetScope
```

### Build with Visual Studio

1. Open Visual Studio.
2. Create or open a C++ project.
3. Add `NetScope.cpp` to the project.
4. Set the language standard to C++17 or newer.
5. Build using the Release configuration.

### Build with CMake

```bash
cmake -S . -B build
cmake --build build --config Release
```

## Usage

Run the compiled executable:

```powershell
.\build\Release\netscope.exe
```

NetScope will automatically detect available local networks and let you select which network to scan.

## Ports Checked

| Port | Service |
|---:|---|
| 21 | FTP |
| 22 | SSH |
| 23 | Telnet |
| 25 | SMTP |
| 53 | DNS |
| 80 | HTTP |
| 110 | POP3 |
| 135 | MS RPC |
| 139 | NetBIOS |
| 143 | IMAP |
| 443 | HTTPS |
| 445 | SMB |
| 554 | RTSP |
| 631 | IPP |
| 993 | IMAPS |
| 995 | POP3S |
| 1433 | MSSQL |
| 1883 | MQTT |
| 3000 | HTTP Alternative |
| 3306 | MySQL |
| 3389 | Remote Desktop |
| 5000 | HTTP Alternative |
| 5432 | PostgreSQL |
| 5900 | VNC |
| 6379 | Redis |
| 8000 | HTTP Alternative |
| 8080 | HTTP Proxy |
| 8443 | HTTPS Alternative |
| 8888 | HTTP Alternative |
| 9000 | HTTP Alternative |
| 9100 | Printer |

## Roadmap

I plan to add more features to NetScope over time.

- [ ] ICMP device discovery
- [ ] ARP-based device discovery
- [ ] MAC address detection
- [ ] MAC vendor identification
- [ ] Custom port ranges
- [ ] JSON export
- [ ] CSV export
- [ ] Scanning progress indicator
- [ ] Improved device identification
- [ ] Configurable scan timeout
- [ ] Improved terminal interface

## Contributing

NetScope is open source under the MIT License. You're free to fork the repository, modify the source code, use it in your own projects, and redistribute your changes.

If you want to make improvements, feel free to create your own fork and continue development independently.

Please retain the original copyright notice and MIT License when redistributing the project.

## License

NetScope is licensed under the MIT License.

See [LICENSE](LICENSE) for more information.
