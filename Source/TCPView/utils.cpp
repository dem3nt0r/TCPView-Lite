#define WIN32_LEAN_AND_MEAN

#include <windows.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#include <string>

#pragma comment(lib, "ws2_32.lib")

std::string IpToString(DWORD ip)
{
    IN_ADDR addr;
    addr.S_un.S_addr = ip;

    char buf[INET_ADDRSTRLEN] = { 0 };

    const char* result = inet_ntop(AF_INET, &addr, buf, INET_ADDRSTRLEN);

    if (result == nullptr)
    {
        return "0.0.0.0";
    }

    return std::string(result);
}