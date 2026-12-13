#include "services.h"

std::vector<int> getPorts() {
    return {
        21, 22, 23, 25, 53, 80, 110, 135,
        139, 143, 443, 445, 554, 631, 993,
        995, 1433, 1883, 3000, 3306, 3389,
        5000, 5432, 5900, 6379, 8000, 8080,
        8443, 8888, 9000, 9100
    };
}

std::string getService(int port) {
    switch (port) {
    case 21: return "FTP";
    case 22: return "SSH";
    case 23: return "Telnet";
    case 25: return "SMTP";
    case 53: return "DNS";
    case 80: return "HTTP";
    case 110: return "POP3";
    case 135: return "MS RPC";
    case 139: return "NetBIOS";
    case 143: return "IMAP";
    case 443: return "HTTPS";
    case 445: return "SMB";
    case 554: return "RTSP";
    case 631: return "IPP";
    case 993: return "IMAPS";
    case 995: return "POP3S";
    case 1433: return "MSSQL";
    case 1883: return "MQTT";
    case 3000: return "HTTP Alt";
    case 3306: return "MySQL";
    case 3389: return "RDP";
    case 5000: return "HTTP Alt";
    case 5432: return "PostgreSQL";
    case 5900: return "VNC";
    case 6379: return "Redis";
    case 8000: return "HTTP Alt";
    case 8080: return "HTTP Proxy";
    case 8443: return "HTTPS Alt";
    case 8888: return "HTTP Alt";
    case 9000: return "HTTP Alt";
    case 9100: return "Printer";
    default: return "Unknown";
    }
}
