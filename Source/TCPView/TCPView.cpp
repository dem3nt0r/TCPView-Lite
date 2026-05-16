#include <winsock2.h>
#include <ws2tcpip.h>
#include <iphlpapi.h>
#include <iostream>
#include <map>
#include <thread>
#include <chrono>
#include <tuple>
#include <memory>

#pragma comment(lib, "iphlpapi.lib")
#pragma comment(lib, "ws2_32.lib")

struct ConnKey {
    DWORD localAddr;
    DWORD localPort;
    DWORD remoteAddr;
    DWORD remotePort;
    DWORD pid;

    bool operator<(const ConnKey& other) const {
        return std::tie(localAddr, localPort, remoteAddr, remotePort, pid) <
            std::tie(other.localAddr, other.localPort, other.remoteAddr, other.remotePort, other.pid);
    }
};

inline std::string dwordToIp(DWORD addr) {
    IN_ADDR inAddr;
    inAddr.S_un.S_addr = addr; // already network order
    char buf[INET_ADDRSTRLEN];
    return inet_ntop(AF_INET, &inAddr, buf, INET_ADDRSTRLEN);
}

void monitorTcpConnections() {
    std::map<ConnKey, bool> knownConnections;
    knownConnections.clear();

    DWORD size = 0;
    std::unique_ptr<BYTE[]> buffer;

    while (true) {
        // First call to get size
        DWORD result = GetExtendedTcpTable(nullptr, &size, TRUE, AF_INET,
            TCP_TABLE_OWNER_PID_ALL, 0);

        if (result != ERROR_INSUFFICIENT_BUFFER) {
            std::cerr << "Failed to get buffer size: " << result << "\n";
            std::this_thread::sleep_for(std::chrono::seconds(2));
            continue;
        }

        buffer = std::make_unique<BYTE[]>(size);

        PMIB_TCPTABLE_OWNER_PID tcpTable =
            reinterpret_cast<PMIB_TCPTABLE_OWNER_PID>(buffer.get());

        result = GetExtendedTcpTable(tcpTable, &size, TRUE, AF_INET,
            TCP_TABLE_OWNER_PID_ALL, 0);

        if (result != NO_ERROR) {
            std::cerr << "GetExtendedTcpTable failed: " << result << "\n";
            std::this_thread::sleep_for(std::chrono::seconds(2));
            continue;
        }

        for (DWORD i = 0; i < tcpTable->dwNumEntries; i++) {
            const MIB_TCPROW_OWNER_PID& row = tcpTable->table[i];

            if (row.dwState != MIB_TCP_STATE_ESTAB)
                continue;

            ConnKey key{
                row.dwLocalAddr,
                row.dwLocalPort,
                row.dwRemoteAddr,
                row.dwRemotePort,
                row.dwOwningPid
            };

            auto [it, inserted] = knownConnections.emplace(key, true);

            if (!inserted)
                continue;

            char localIp[INET_ADDRSTRLEN];
            char remoteIp[INET_ADDRSTRLEN];

            IN_ADDR l, r;
            l.S_un.S_addr = row.dwLocalAddr;
            r.S_un.S_addr = row.dwRemoteAddr;

            inet_ntop(AF_INET, &l, localIp, INET_ADDRSTRLEN);
            inet_ntop(AF_INET, &r, remoteIp, INET_ADDRSTRLEN);

            uint16_t localPort = ntohs((uint16_t)(row.dwLocalPort & 0xFFFF));
            uint16_t remotePort = ntohs((uint16_t)(row.dwRemotePort & 0xFFFF));

            std::cout << "NEW CONNECTION: "
                << localIp << ":" << localPort
                << " -> " << remoteIp << ":" << remotePort
                << " PID: " << row.dwOwningPid << "\n";
        }

        std::this_thread::sleep_for(std::chrono::seconds(2));
    }
}

int main() {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup failed.\n";
        return 1;
    }

    monitorTcpConnections();

    WSACleanup();
    return 0;
}