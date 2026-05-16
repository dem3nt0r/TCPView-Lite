#define WIN32_LEAN_AND_MEAN

#include <windows.h>
#include <winsock2.h>
#include <iphlpapi.h>
#include <map>
#include <tuple>

#include "monitor.h"
#include "ui.h"
#include "utils.h"

#pragma comment(lib, "iphlpapi.lib")

struct ConnKey
{
    DWORD laddr, raddr, lport, rport, pid;

    bool operator<(const ConnKey& o) const
    {
        return std::tie(laddr, lport, raddr, rport, pid) <
            std::tie(o.laddr, o.lport, o.raddr, o.rport, o.pid);
    }
};

std::map<ConnKey, bool> g_prev;

DWORD WINAPI MonitorThread(LPVOID)
{
    PMIB_TCPTABLE_OWNER_PID table;
    DWORD size = 0;

    while (1)
    {
        size = 0;

        GetExtendedTcpTable(NULL, &size, TRUE, AF_INET,
            TCP_TABLE_OWNER_PID_ALL, 0);

        if (size == 0)
        {
            Sleep(50);
            continue;
        }

        table = (PMIB_TCPTABLE_OWNER_PID)malloc(size);

        if (!table)
        {
            Sleep(50);
            continue;
        }

        if (GetExtendedTcpTable(table, &size, TRUE, AF_INET,
            TCP_TABLE_OWNER_PID_ALL, 0) != NO_ERROR)
        {
            free(table);
            Sleep(50);
            continue;
        }

        std::map<ConnKey, bool> curr;

        for (DWORD i = 0; i < table->dwNumEntries; i++)
        {
            MIB_TCPROW_OWNER_PID row = table->table[i];

            if (row.dwState != MIB_TCP_STATE_ESTAB)
                continue;

            ConnKey key;
            key.laddr = row.dwLocalAddr;
            key.raddr = row.dwRemoteAddr;
            key.lport = row.dwLocalPort;
            key.rport = row.dwRemotePort;
            key.pid = row.dwOwningPid;

            curr[key] = true;

            if (g_prev.find(key) == g_prev.end())
            {
                std::string local = IpToString(row.dwLocalAddr);
                std::string remote = IpToString(row.dwRemoteAddr);

                AddRow(local.c_str(), remote.c_str(), row.dwOwningPid);
            }
        }

        free(table);
        g_prev = curr;

        Sleep(50);
    }
}